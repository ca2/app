#include "platform.h"
#include "store_cache.h"
#include "acme/filesystem/file/file.h"
#include "apex/networking/http/context.h"
#include "apex/platform/system.h"
#include "acme/crypto/crypto.h"
#include "acme/crypto/hasher.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/listing.h"
#include "acme/filesystem/watcher/action.h"
#include "acme/filesystem/watcher/watcher.h"
#include "acme/parallelization/manual_reset_happening.h"
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <memory>
#include <mutex>
#include <sys/stat.h>
#include <thread>
#include <unordered_map>
#include <vector>
#ifdef _WIN32
#include <share.h>
#include <sys/utime.h>
#else
#include <utime.h>
#endif

namespace secure_store
{
   namespace
   {
      // The HTTP file sink hashes the response incrementally, even for large packages.
      class digest_file : public ::file::file
      {
      public:
         ::pointer<::crypto::hasher> m_hasher;

         ::memsize defer_write(const void * data, ::memsize size) override
         {
            m_hasher->update({data, size});
            return size;
         }
      };

      string elapsed_ms(const class ::time & start)
      {
         return " elapsed_ms=" + ::as_string(start.elapsed().integral_millisecond());
      }

      bool stat_file_meta(const ::file::path & path, long long & sizeOut, long long & mtimeOut)
      {
#ifdef _WIN32
         ::wstring wpath(path.c_str());
         struct _stat64 st{};
         if (_wstat64(wpath.c_str(), &st) != 0) return false;
#else
         struct stat st{};
         if (::stat(path.c_str(), &st) != 0) return false;
#endif
         sizeOut = (long long)st.st_size;
         mtimeOut = (long long)st.st_mtime;
         return true;
      }

      void set_file_mtime(const ::file::path & path, long long mtime)
      {
#ifdef _WIN32
         ::wstring wpath(path.c_str());
         struct __utimbuf64 ut{};
         ut.actime = mtime;
         ut.modtime = mtime;
         _wutime64(wpath.c_str(), &ut);
#else
         struct utimbuf ut{};
         ut.actime = (time_t)mtime;
         ut.modtime = (time_t)mtime;
         ::utime(path.c_str(), &ut);
#endif
      }

      void remove_file_path(const ::file::path & path)
      {
#ifdef _WIN32
         ::wstring wpath(path.c_str());
         _wremove(wpath.c_str());
#else
         std::remove(path.c_str());
#endif
      }

      struct CachedHash
      {
         long long size = 0;
         long long mtime = 0;
         string digest;
      };

      std::mutex g_hashCacheMutex;
      std::unordered_map<std::string, CachedHash> g_hashCache;

      ::collection::count compute_worker_count(::collection::count itemCount)
      {
         unsigned int cores = std::thread::hardware_concurrency();
         if (cores == 0) cores = 1;
         ::collection::count workerCount = (::collection::count)((cores * 4 + 2) / 5);
         if (workerCount < 1) workerCount = 1;
         if (workerCount > itemCount) workerCount = itemCount;
         return workerCount;
      }

      // Normalize UTC fractions before comparing markers, including old PowerShell checkpoints.
      string timestamp(string value)
      {
         value.trim();
         if (!value.ends_eat("Z") && !value.ends_eat("+00:00")) return {};
         auto length = value.length();
         if (length < 19 || length == 20 || length > 29) return {};
         constexpr auto pattern = "0000-00-00T00:00:00.000000000";
         for (::character_count i = 0; i < length; ++i)
         {
            if (pattern[i] == '0' ? (value[i] < '0' || value[i] > '9') : value[i] != pattern[i])
               return {};
         }
         if (length == 19) value += ".";
         while (value.length() < 29) value += "0";
         auto number = [&](int offset) { return (value[offset] - '0') * 10 + value[offset + 1] - '0'; };
         int year = number(0) * 100 + number(2);
         int month = number(5), day = number(8);
         if (year < 1 || month < 1 || month > 12 || day < 1 ||
             number(11) > 23 || number(14) > 59 || number(17) > 59) return {};
         constexpr int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
         bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
         if (day > days[month - 1] + (month == 2 && leap)) return {};
         return value + "Z";
      }
   }

   // Resolve only the origin request to the supplied IP. Keep the original TLS name and Host.
   bool store_cache::request(const string & path, bool direct, string & output, ::i32 & httpStatus)
   {
      auto sink = allocateø digest_file();
      sink->m_hasher = system()->crypto()->create_hasher(e_hash_sha256);
      if (!sink->m_hasher || !task_get_run()) return false;

      ::property_set options;
      options["raw_http"] = true;
      options["verify_tls_peer"] = true;
      options["no_proxy_config"] = true;
      options["redirect_location"] = "";
      options["try"] = 1;
      options["maximum_connection_retry_count"] = 0;
      options["timeout"] = 5_min;
      options["headers"]["accept-encoding"] = "identity";
      options["file"] = sink;
      if (direct) options["connect_host"] = m_origin;
      http()->_get(m_packageUrl + path, options);
      httpStatus = options["http_status_code"].as_i32();
      if (httpStatus != 200) return false;
      output = ::hex::upper_case_from(sink->m_hasher->get_hash_and_reset());
      return true;
   }

   string store_cache::marker()
   {
      return timestamp(file()->as_string(m_root / "latest_change.txt"));
   }

   enum_purge_decision store_cache::decide_cluster_purge(const string & targetKey, const string & stamp)
   {
      return enum_purge_decision::e_purge_run;
   }

   void store_cache::on_cluster_purge_completed(const string & targetKey, const string & stamp)
   {
   }

   string_array_base store_cache::metadata_inventory(const ::file::path & targetRoot)
   {
      string_array_base entries;
      if (!directory()->is(targetRoot)) return entries;
      ::file::listing_base listing;
      listing.set_file_listing(targetRoot, e_depth_recursively);
      directory()->enumerate(listing);
      for (auto & path : listing)
      {
         if (path.case_insensitive_ends(".tmp")) continue;
         long long sz = 0, mt = 0;
         if (!stat_file_meta(path, sz, mt)) return {};
         string relative = path.substr(targetRoot.length() + 1);
         relative.find_replace("\\", "/");
         entries.add(relative + "|" + ::as_string(sz) + "|" + ::as_string(mt));
      }
      entries.predicate_sort([](const string & a, const string & b) { return a < b; });
      return entries;
   }

   bool store_cache::sync_to_public(const ::file::path & sourceRoot, const ::file::path & publicRoot)
   {
      auto started = ::time::now();
      string context = " source=" + string(sourceRoot) + " dest=" + string(publicRoot);
      log_event("store_cache sync_started" + context);
      directory()->create(publicRoot);

      struct SyncItem
      {
         ::file::path src;
         ::file::path dst;
         string relative;
         long long size = 0;
         long long mtime = 0;
      };

      ::file::listing_base srcListing;
      srcListing.set_file_listing(sourceRoot, e_depth_recursively);
      if (!directory()->enumerate(srcListing)) return false;

      ::file::listing_base dstListing;
      dstListing.set_file_listing(publicRoot, e_depth_recursively);
      if (!directory()->enumerate(dstListing)) return false;

      ::string_map<::pair<long long, long long>> dstMeta;
      ::string_map<::file::path> dstPaths;
      for (auto & path : dstListing)
      {
         if (path.case_insensitive_ends(".tmp"))
         {
            remove_file_path(path);
            continue;
         }
         string rel = path.substr(publicRoot.length() + 1);
         rel.find_replace("\\", "/");
         long long sz = 0, mt = 0;
         if (stat_file_meta(path, sz, mt))
         {
            dstMeta[rel] = {sz, mt};
         }
         dstPaths[rel] = path;
      }

      ::string_map<bool> srcPresent;
      ::array<SyncItem> toCopy;
      ::collection::count skipped = 0;
      for (auto & path : srcListing)
      {
         if (path.case_insensitive_ends(".tmp")) continue;
         string rel = path.substr(sourceRoot.length() + 1);
         rel.find_replace("\\", "/");
         srcPresent[rel] = true;
         long long sz = 0, mt = 0;
         if (!stat_file_meta(path, sz, mt))
         {
            log_event("store_cache sync_failed" + context + " path=" + rel + " reason=stat_failed" + elapsed_ms(started));
            return false;
         }
         auto existing = dstMeta.find(rel);
         // Reproducible builds can change bytes without changing size or mtime.
         // Confirm both files against the declared digest before skipping the copy.
         bool same = existing && existing->element2().element1() == sz && std::llabs(existing->element2().element2() - mt) <= 2;
         if (same && (rel.case_insensitive_ends(".sha256") || file()->exists(path + ".sha256")))
         {
            auto destination = publicRoot / rel;
            if (rel.case_insensitive_ends(".sha256"))
               same = file()->as_string(path) == file()->as_string(destination);
            else
            {
               string expected = file()->as_string(path + ".sha256");
               expected.trim();
               if (expected.length() != 64 || !expected.case_insensitive_equals(file()->get_hash(path, e_hash_sha256)))
                  return false;
               same = expected.case_insensitive_equals(file()->get_hash(destination, e_hash_sha256));
            }
         }
         if (same)
         {
            ++skipped;
            continue;
         }
         SyncItem item;
         item.src = path;
         item.dst = publicRoot / rel;
         item.relative = rel;
         item.size = sz;
         item.mtime = mt;
         toCopy.add(item);
      }

      ::collection::count deleted = 0;
      for (auto & pair : dstPaths)
      {
         if (!srcPresent.find(pair.element1()))
         {
            remove_file_path(pair.element2());
            ++deleted;
         }
      }

      if (toCopy.is_empty())
      {
         log_event("store_cache sync_completed" + context + " copied=0 skipped=" + ::as_string(skipped)
            + " deleted=" + ::as_string(deleted) + " workers=0" + elapsed_ms(started));
         return true;
      }

      for (auto & item : toCopy)
      {
         directory()->create(item.dst.folder());
      }

      const ::collection::count copyCount = toCopy.get_count();
      const ::collection::count workerCount = compute_worker_count(copyCount);
      std::atomic<::collection::count> nextIndex{0};
      std::atomic<bool> stopRequested{false};
      std::atomic<bool> failed{false};
      std::atomic<::collection::count> activeWorkers{workerCount};
      std::mutex logMutex;
      std::mutex doneMutex;
      std::condition_variable doneCv;

      auto logSafe = [&](const string & msg)
      {
         std::lock_guard<std::mutex> lock(logMutex);
         log_event(msg);
      };

      auto copyOne = [&](const SyncItem & item) -> bool
      {
         ::file::path tempPath = item.dst + ".sync.tmp";
#ifdef _WIN32
         ::wstring wsrc(item.src.c_str());
         ::wstring wtmp(tempPath.c_str());
         FILE * fsrc = _wfsopen(wsrc.c_str(), L"rb", _SH_DENYNO);
         if (!fsrc) return false;
         FILE * fdst = _wfsopen(wtmp.c_str(), L"wb", _SH_DENYWR);
         if (!fdst) { std::fclose(fsrc); return false; }
#else
         FILE * fsrc = std::fopen(item.src.c_str(), "rb");
         if (!fsrc) return false;
         FILE * fdst = std::fopen(tempPath.c_str(), "wb");
         if (!fdst) { std::fclose(fsrc); return false; }
#endif
         std::vector<unsigned char> buffer(1024 * 1024);
         bool ok = true;
         for (;;)
         {
            if (stopRequested.load(std::memory_order_relaxed) || failed.load(std::memory_order_relaxed))
            {
               ok = false;
               break;
            }
            size_t n = std::fread(buffer.data(), 1, buffer.size(), fsrc);
            if (n > 0)
            {
               if (std::fwrite(buffer.data(), 1, n, fdst) != n)
               {
                  ok = false;
                  break;
               }
            }
            if (n < buffer.size())
            {
               if (std::ferror(fsrc)) ok = false;
               break;
            }
         }
         if (std::fflush(fdst) != 0) ok = false;
         std::fclose(fdst);
         std::fclose(fsrc);
         if (!ok)
         {
            remove_file_path(tempPath);
            return false;
         }
         set_file_mtime(tempPath, item.mtime);
         if (!m_store->replace(item.dst, tempPath))
         {
            remove_file_path(tempPath);
            return false;
         }
         return true;
      };

      auto workerFn = [&]()
      {
         for (;;)
         {
            if (stopRequested.load(std::memory_order_relaxed) || failed.load(std::memory_order_relaxed))
               break;
            ::collection::count idx = nextIndex.fetch_add(1, std::memory_order_relaxed);
            if (idx >= copyCount) break;
            const auto & item = toCopy[idx];
            if (!copyOne(item))
            {
               if (!stopRequested.load(std::memory_order_relaxed))
               {
                  logSafe("store_cache sync_failed" + context + " path=" + item.relative + " reason=copy_failed");
               }
               failed.store(true, std::memory_order_relaxed);
               break;
            }
         }
         if (activeWorkers.fetch_sub(1, std::memory_order_acq_rel) == 1)
         {
            std::lock_guard<std::mutex> lock(doneMutex);
            doneCv.notify_all();
         }
      };

      std::vector<std::thread> workers;
      workers.reserve((size_t)workerCount);
      for (::collection::count w = 0; w < workerCount; ++w)
      {
         workers.emplace_back(workerFn);
      }

      {
         std::unique_lock<std::mutex> lock(doneMutex);
         while (activeWorkers.load(std::memory_order_acquire) > 0)
         {
            if (!task_get_run())
            {
               stopRequested.store(true, std::memory_order_relaxed);
            }
            doneCv.wait_for(lock, std::chrono::milliseconds(50));
         }
      }

      for (auto & t : workers)
      {
         if (t.joinable()) t.join();
      }

      if (stopRequested.load(std::memory_order_relaxed) || !task_get_run() || failed.load(std::memory_order_relaxed))
      {
         log_event("store_cache sync_incomplete" + context + elapsed_ms(started));
         return false;
      }

      log_event("store_cache sync_completed" + context + " copied=" + ::as_string(copyCount)
         + " skipped=" + ::as_string(skipped) + " deleted=" + ::as_string(deleted)
         + " workers=" + ::as_string(workerCount) + elapsed_ms(started));
      return true;
   }

   // The marker carries no file list. Compare the complete, ordered publish inventory.
   bool store_cache::inventory(string_array_base & entries, const ::scoped_string & phase, const ::file::path & targetRoot)
   {
      auto activeRoot = targetRoot.has_character() ? targetRoot : m_root;
      auto started = ::time::now();
      string context = " phase=" + string(phase) + " root=" + string(activeRoot);
      log_event("store_cache inventory_started" + context);
      ::file::listing_base listing;
      listing.set_file_listing(activeRoot, e_depth_recursively);
      if (!directory()->enumerate(listing)) return false;
      ::file::path_array_base packages;
      const bool isMacOSStore = m_packageUrl == "https://macos.ca2.site/";
      const bool isWindowsStore = m_packageUrl == "https://windows.ca2.site/";
      for (auto & path : listing)
      {
         if (path.case_insensitive_ends(".tmp")) continue;
         string relative = path.substr(activeRoot.length() + 1);
         relative.find_replace("\\", "/");
         const bool isWindowsTool = isWindowsStore &&
            (relative.begins("x64/console_build_tools/") || relative.begins("aarch64/console_build_tools/")) &&
            (relative.ends("/_application_build_helper") || relative.ends("/_speaker"));
         const bool isMacOSTool = isMacOSStore &&
            (relative == "application_build_helper" ||
             relative == "ui_application_build_helper" ||
             relative == "coding_setup");
         if (path.case_insensitive_ends(".zip") || isMacOSTool || isWindowsTool)
            packages.add(path);
      }

      entries.erase_all();
      const ::collection::count packageCount = packages.get_count();
      auto total = ::as_string(packageCount);
      ::collection::count workerCount = compute_worker_count(packageCount);
      log_event("store_cache inventory_listed" + context + " files=" + total + " workers=" + ::as_string(workerCount) + elapsed_ms(started));
      if (packageCount == 0)
      {
         log_event("store_cache inventory_completed" + context + " files=" + total + elapsed_ms(started));
         return true;
      }

      auto pcrypto = system()->crypto();
      entries.set_size(packageCount);

      std::atomic<::collection::count> nextIndex{0};
      std::atomic<::collection::count> startedCount{0};
      std::atomic<::collection::count> completedCount{0};
      std::atomic<bool> stopRequested{false};
      std::atomic<bool> failed{false};
      std::atomic<::collection::count> activeWorkers{workerCount};
      std::mutex logMutex;
      std::mutex exceptionMutex;
      std::mutex doneMutex;
      std::condition_variable doneCv;
      std::exception_ptr firstException;

      auto logSafe = [&](const string & msg)
      {
         std::lock_guard<std::mutex> lock(logMutex);
         log_event(msg);
      };

      auto hashFile = [&](const ::file::path & path, string & digestOut) -> bool
      {
         auto phasher = pcrypto->create_hasher(e_hash_sha256);
         if (!phasher) return false;
#ifdef _WIN32
         ::wstring wpath(path.c_str());
         FILE * fp = _wfsopen(wpath.c_str(), L"rb", _SH_DENYNO);
#else
         FILE * fp = std::fopen(path.c_str(), "rb");
#endif
         if (!fp) return false;
         std::vector<unsigned char> buffer(256 * 1024);
         bool ok = true;
         for (;;)
         {
            if (stopRequested.load(std::memory_order_relaxed) || failed.load(std::memory_order_relaxed))
            {
               ok = false;
               break;
            }
            size_t n = std::fread(buffer.data(), 1, buffer.size(), fp);
            if (n > 0)
            {
               phasher->update({buffer.data(), (::memsize)n});
            }
            if (n < buffer.size())
            {
               if (std::ferror(fp)) ok = false;
               break;
            }
         }
         std::fclose(fp);
         if (!ok) return false;
         digestOut = ::hex::upper_case_from(phasher->get_hash_and_reset());
         return digestOut.length() == 64;
      };

      auto workerFn = [&]()
      {
         for (;;)
         {
            if (stopRequested.load(std::memory_order_relaxed) || failed.load(std::memory_order_relaxed))
               break;
            ::collection::count idx = nextIndex.fetch_add(1, std::memory_order_relaxed);
            if (idx >= packageCount) break;

            const auto & path = packages[idx];
            string relative = path.substr(activeRoot.length() + 1);
            ::collection::count startedNum = startedCount.fetch_add(1, std::memory_order_relaxed) + 1;
            auto startProgress = context + " file=" + ::as_string(startedNum) + "/" + total + " path=" + relative;
            logSafe("store_cache hash_started" + startProgress);
            auto hashStart = ::time::now();
            string digest;
            bool hashed = false;
            bool cacheHit = false;
            try
            {
               long long fileSz = 0, fileMt = 0;
               if (stat_file_meta(path, fileSz, fileMt))
               {
                  // The publisher writes a SHA-256 beside the binary with matching mtime.
                  // A mismatched timestamp or digest can be a sync in progress. Never publish it.
                  auto sidecar = path + ".sha256";
                  bool hasSidecar = file()->exists(sidecar);
                  string expected;
                  bool sidecarOk = true;
                  if (hasSidecar)
                  {
                     long long sidecarSz = 0, sidecarMt = 0;
                     if (!stat_file_meta(sidecar, sidecarSz, sidecarMt) || std::llabs(fileMt - sidecarMt) > 2)
                        sidecarOk = false;
                     else
                     {
                        expected = file()->as_string(sidecar);
                        expected.trim();
                        if (expected.length() != 64) sidecarOk = false;
                     }
                  }
                  if (sidecarOk)
                  {
                     std::string key(path.c_str());
                     {
                        std::lock_guard<std::mutex> lock(g_hashCacheMutex);
                        auto it = g_hashCache.find(key);
                        if (it != g_hashCache.end() &&
                            it->second.size == fileSz &&
                            it->second.mtime == fileMt &&
                            (!hasSidecar || expected.case_insensitive_equals(it->second.digest)))
                        {
                           digest = it->second.digest;
                           hashed = true;
                           cacheHit = true;
                        }
                     }
                     if (!hashed)
                     {
                        hashed = hashFile(path, digest);
                        if (hashed && hasSidecar)
                           hashed = expected.case_insensitive_equals(digest);
                        if (hashed)
                        {
                           std::lock_guard<std::mutex> lock(g_hashCacheMutex);
                           g_hashCache[key] = {fileSz, fileMt, digest};
                        }
                     }
                  }
               }
            }
            catch (...)
            {
               logSafe("store_cache hash_failed" + startProgress + " reason=exception" + elapsed_ms(hashStart));
               {
                  std::lock_guard<std::mutex> lock(exceptionMutex);
                  if (!firstException) firstException = std::current_exception();
               }
               failed.store(true, std::memory_order_relaxed);
               break;
            }
            if (stopRequested.load(std::memory_order_relaxed)) break;
            if (!hashed)
            {
               logSafe("store_cache hash_failed" + startProgress + " reason=invalid_digest" + elapsed_ms(hashStart));
               failed.store(true, std::memory_order_relaxed);
               break;
            }
            ::collection::count doneNum = completedCount.fetch_add(1, std::memory_order_relaxed) + 1;
            auto doneProgress = context + " file=" + ::as_string(doneNum) + "/" + total + " path=" + relative;
            logSafe("store_cache hash_completed" + doneProgress + (cacheHit ? " cached=1" : "") + elapsed_ms(hashStart));
            string url;
            constexpr auto hex = "0123456789ABCDEF";
            for (auto ch : relative)
            {
               auto byte = (unsigned char)ch;
               if (byte == '\\') url += '/';
               else if ((byte >= 'a' && byte <= 'z') || (byte >= 'A' && byte <= 'Z') ||
                        (byte >= '0' && byte <= '9') || strchr("/-._~", byte)) url += ch;
               else
               {
                  url += '%';
                  url += hex[byte >> 4];
                  url += hex[byte & 15];
               }
            }
            entries[idx] = digest + url;
         }
         if (activeWorkers.fetch_sub(1, std::memory_order_acq_rel) == 1)
         {
            std::lock_guard<std::mutex> lock(doneMutex);
            doneCv.notify_all();
         }
      };

      std::vector<std::thread> workers;
      workers.reserve((size_t)workerCount);
      for (::collection::count w = 0; w < workerCount; ++w)
      {
         workers.emplace_back(workerFn);
      }

      {
         std::unique_lock<std::mutex> lock(doneMutex);
         while (activeWorkers.load(std::memory_order_acquire) > 0)
         {
            if (!task_get_run())
            {
               stopRequested.store(true, std::memory_order_relaxed);
            }
            doneCv.wait_for(lock, std::chrono::milliseconds(50));
         }
      }

      for (auto & t : workers)
      {
         if (t.joinable()) t.join();
      }

      if (firstException)
      {
         std::rethrow_exception(firstException);
      }
      if (stopRequested.load(std::memory_order_relaxed) || !task_get_run())
      {
         log_event("store_cache inventory_stopped" + context + elapsed_ms(started));
         return false;
      }
      if (failed.load(std::memory_order_relaxed))
      {
         return false;
      }
      entries.predicate_sort([](const string & a, const string & b) { return a < b; });
      log_event("store_cache inventory_completed" + context + " files=" + total + elapsed_ms(started));
      return true;
   }

   void store_cache::log_event(const ::scoped_string & scopedstrMessage)
   {
      information() << scopedstrMessage;
   }

   bool store_cache::verify(const string_array_base & entries, bool direct)
   {
      auto started = ::time::now();
      string stage = direct ? "origin_verify" : "public_verify";
      const ::collection::count entryCount = entries.get_count();
      auto total = ::as_string(entryCount);
      ::collection::count workerCount = compute_worker_count(entryCount);
      if (workerCount > 6) workerCount = 6;
      log_event(stage + "_started url=" + m_packageUrl + " files=" + total + " workers=" + ::as_string(workerCount));
      if (entryCount == 0)
      {
         log_event(stage + "_completed url=" + m_packageUrl + " files=" + total + elapsed_ms(started));
         return true;
      }

      system()->crypto();
      http();

      struct VerifyState
      {
         std::atomic<::collection::count> nextIndex{0};
         std::atomic<::collection::count> startedCount{0};
         std::atomic<::collection::count> completedCount{0};
         std::atomic<bool> stopRequested{false};
         std::atomic<bool> failed{false};
         std::atomic<::collection::count> activeWorkers{0};
         std::mutex logMutex;
         std::mutex exceptionMutex;
         std::mutex doneMutex;
         std::condition_variable doneCv;
         std::exception_ptr firstException;
      };

      auto state = std::make_shared<VerifyState>();
      state->activeWorkers.store(workerCount, std::memory_order_release);

      for (::collection::count w = 0; w < workerCount; ++w)
      {
         fork([this, state, &entries, entryCount, direct, stage, total]()
         {
            auto logSafe = [&](const string & msg)
            {
               std::lock_guard<std::mutex> lock(state->logMutex);
               log_event(msg);
            };

            for (;;)
            {
               if (state->stopRequested.load(std::memory_order_relaxed) ||
                   state->failed.load(std::memory_order_relaxed) ||
                   !::task_get_run())
               {
                  break;
               }
               ::collection::count idx = state->nextIndex.fetch_add(1, std::memory_order_relaxed);
               if (idx >= entryCount) break;

               const auto & entry = entries[idx];
               string path = entry.substr(64);
               string expectedHash = entry.left(64);
               ::collection::count startedNum = state->startedCount.fetch_add(1, std::memory_order_relaxed) + 1;
               auto startProgress = " url=" + m_packageUrl + " file=" + ::as_string(startedNum) + "/" + total + " path=" + path;
               logSafe(stage + "_file_started" + startProgress);
               auto requestStart = ::time::now();
               string hash;
               ::i32 httpStatus = 0;
               bool received = false;
               try
               {
                  received = request(path, direct, hash, httpStatus);
               }
               catch (...)
               {
                  logSafe(stage + "_failed" + startProgress + " reason=exception" + elapsed_ms(requestStart));
                  {
                     std::lock_guard<std::mutex> lock(state->exceptionMutex);
                     if (!state->firstException) state->firstException = std::current_exception();
                  }
                  state->failed.store(true, std::memory_order_relaxed);
                  break;
               }
               if (state->stopRequested.load(std::memory_order_relaxed)) break;
               if (!received || hash != expectedHash)
               {
                  auto failResult = startProgress + " http_status=" + ::as_string(httpStatus) + elapsed_ms(requestStart);
                  {
                     std::lock_guard<std::mutex> lock(state->logMutex);
                     warning() << (direct ? "Origin" : "Public") << " verification failed: " << path;
                     log_event(stage + "_failed" + failResult + (received ? " reason=hash_mismatch" : " reason=request_failed"));
                  }
                  state->failed.store(true, std::memory_order_relaxed);
                  break;
               }
               ::collection::count doneNum = state->completedCount.fetch_add(1, std::memory_order_relaxed) + 1;
               auto doneResult = " url=" + m_packageUrl + " file=" + ::as_string(doneNum) + "/" + total
                  + " path=" + path + " http_status=" + ::as_string(httpStatus) + elapsed_ms(requestStart);
               logSafe(stage + "_file_verified" + doneResult);
            }

            if (state->activeWorkers.fetch_sub(1, std::memory_order_acq_rel) == 1)
            {
               std::lock_guard<std::mutex> lock(state->doneMutex);
               state->doneCv.notify_all();
            }
         });
      }

      {
         std::unique_lock<std::mutex> lock(state->doneMutex);
         while (state->activeWorkers.load(std::memory_order_acquire) > 0)
         {
            if (!task_get_run())
            {
               state->stopRequested.store(true, std::memory_order_relaxed);
            }
            state->doneCv.wait_for(lock, std::chrono::milliseconds(50));
         }
      }

      if (state->firstException)
      {
         std::rethrow_exception(state->firstException);
      }
      if (state->stopRequested.load(std::memory_order_relaxed) || !task_get_run() || state->failed.load(std::memory_order_relaxed))
      {
         return false;
      }

      log_event(stage + "_completed url=" + m_packageUrl + " files=" + total + elapsed_ms(started));
      return true;
   }

   bool store_cache::commit(const ::file::path & path, const string & value)
   {
      ::file::path temporary = path + ".tmp";
      file()->put_text(temporary, value);
      return file()->as_string(temporary) == value &&
         m_store->replace(path, temporary);
   }

   bool store_cache::changed_urls(string_array_base & urls, const string_array_base & entries, const string & receipt)
   {
      ::string_map<string> previous;
      string trimmedReceipt = receipt;
      trimmedReceipt.trim();
      if (trimmedReceipt.has_character())
      {
         string_array_base fields;
         fields.add_tokens(trimmedReceipt, "|", true);
         if (fields.get_count() < 3 || timestamp(fields[1]).is_empty())
            return false;
         if (fields[0] == m_cacheKey)
         {
            for (::collection::index i = 2; i < fields.get_count(); ++i)
            {
               const auto & entry = fields[i];
               if (entry.is_empty() && fields.get_count() == 3) break;
               if (entry.length() <= 64) return false;
               auto path = entry.substr(64);
               if (path.begins("/") || path == ".." || path.begins("../") || path.contains("/../") || path.ends("/..") || path.contains("?") || path.contains("#"))
                  return false;
               previous[path] = entry.left(64);
            }
         }
      }

      // Entries are sorted by digest, so match by path, not by array index.
      for (const auto & entry : entries)
      {
         auto path = entry.substr(64);
         auto old = previous.find(path);
         if (!old || old->element2() != entry.left(64))
            urls.add(m_packageUrl + path);
         if (old) previous.erase(path);
      }

      // Removed files can still be cached at the edge.
      for (auto & item : previous)
         urls.add(m_packageUrl + item.element1());
      return true;
   }


   bool store_cache::publish()
   {
      auto markerPath = m_root / "latest_change.txt";
      auto stamp = marker();
      if (stamp.is_empty())
      {
         if (file()->exists(markerPath))
         {
            log_event("latest_change.txt invalid_marker path=" + string(markerPath));
         }
         return false;
      }
      auto processed = m_state / "processed.txt";
      string previous;
      if (file()->exists(processed))
      {
         previous = timestamp(file()->as_string(processed));
         if (previous.is_empty())
         {
            log_event("latest_change.txt invalid_processed_marker path=" + string(processed));
            return false;
         }
         if (stamp <= previous) return true;
      }

      log_event("latest_change.txt detected path=" + string(markerPath) + " stamp=" + stamp
         + " previous=" + (previous.has_character() ? previous : string("-")) + " url=" + m_packageUrl);

      const bool useLocalMirror = m_publicRoot.has_character();
      const ::file::path hashRoot = useLocalMirror ? m_publicRoot : m_root;

      if (useLocalMirror)
      {
         auto sourceMeta = metadata_inventory(m_root);
         if (sourceMeta.is_empty())
         {
            log_event("latest_change.txt empty_inventory root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
         auto sourceSnapshot = sourceMeta.implode("|");
         log_event("store_cache stability_wait_started root=" + string(m_root) + " stamp=" + stamp + " seconds=60");
         if (!task_sleep(60_s))
         {
            log_event("latest_change.txt unstable_or_stopped root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
         if (marker() != stamp || metadata_inventory(m_root).implode("|") != sourceSnapshot)
         {
            log_event("latest_change.txt unstable_or_stopped root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
         if (!sync_to_public(m_root, m_publicRoot))
         {
            return false;
         }
         if (marker() != stamp || metadata_inventory(m_root).implode("|") != sourceSnapshot)
         {
            log_event("latest_change.txt unstable_or_stopped root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
      }

      string_array_base entries;
      if (!inventory(entries, "initial", hashRoot))
      {
         log_event("latest_change.txt inventory_unavailable root=" + string(hashRoot) + " stamp=" + stamp);
         return false;
      }
      auto snapshot = entries.implode("|");
      auto stable = [&](const ::scoped_string & phase)
      {
         auto context = " phase=" + string(phase) + " root=" + string(hashRoot) + " stamp=" + stamp;
         if (!task_get_run())
         {
            log_event("store_cache verification_stopped" + context);
            return false;
         }
         auto checkStart = ::time::now();
         log_event("store_cache stability_check_started" + context);
         auto current = marker();
         if (current != stamp)
         {
            log_event("store_cache marker_changed" + context + " current=" + current);
            return false;
         }
         string_array_base currentEntries;
         if (!inventory(currentEntries, phase, hashRoot))
         {
            log_event("store_cache inventory_unavailable" + context + elapsed_ms(checkStart));
            return false;
         }
         if (currentEntries.implode("|") != snapshot)
         {
            log_event("store_cache inventory_changed" + context + elapsed_ms(checkStart));
            return false;
         }
         log_event("store_cache stability_check_passed" + context + elapsed_ms(checkStart));
         return true;
      };
      if (useLocalMirror)
      {
         if (!stable("after_wait"))
         {
            log_event("latest_change.txt unstable_or_stopped root=" + string(hashRoot) + " stamp=" + stamp);
            return false;
         }
      }
      else
      {
         log_event("store_cache stability_wait_started root=" + string(m_root) + " stamp=" + stamp + " seconds=60");
         if (!task_sleep(60_s) || !stable("after_wait"))
         {
            log_event("latest_change.txt unstable_or_stopped root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
      }
      if (!verify(entries, true) || !stable("after_origin"))
      {
         return false;
      }
      log_event("latest_change.txt origin_verified root=" + string(m_root) + " stamp=" + stamp
         + " files=" + ::as_string(entries.get_count()));

      // Keep the existing zone|timestamp|SHA256+escapedPath|... receipt format.
      // The timestamp wakes the publisher; only a content change invalidates a URL.
      auto receipt = m_state / "purged.txt";
      auto key = m_cacheKey + "|" + stamp + "|" + snapshot;
      auto last = file()->exists(receipt) ? file()->as_string(receipt) : string();
      last.trim();

      string targetKey = m_packageUrl;
      targetKey.case_insensitive_begins_eat("https://");
      targetKey.case_insensitive_begins_eat("http://");
      targetKey.find_replace(".ca2.site/", "_");
      targetKey.find_replace(".ca2.site", "");
      targetKey.find_replace("/", "_");
      targetKey.trim("_");
      if (targetKey.is_empty()) targetKey = m_state.name();

      auto decision = decide_cluster_purge(targetKey, stamp);
      if (decision == enum_purge_decision::e_purge_wait)
      {
         return false;
      }
      if (decision == enum_purge_decision::e_purge_already_done)
      {
         commit(receipt, key);
         bool ok = commit(processed, stamp);
         if (ok)
         {
            log_event("latest_change.txt published root=" + string(m_root) + " stamp=" + stamp + " url=" + m_packageUrl);
         }
         return ok;
      }

      struct purge_lock_guard
      {
         store_cache * self;
         string targetKey;
         string stamp;
         ~purge_lock_guard()
         {
            self->on_cluster_purge_completed(targetKey, stamp);
         }
      } purgeGuard{this, targetKey, stamp};

      if (last != key)
      {
         string_array_base urls;
         if (!changed_urls(urls, entries, last))
         {
            log_event("cloudflare invalid_purge_receipt path=" + string(receipt));
            return false;
         }
         if (urls.has_elements())
         {
            auto context = " url=" + m_packageUrl + " stamp=" + stamp + " changed=" + ::as_string(urls.get_count());
            log_event("cloudflare cache_purge_started" + context);
            if (!purge(urls))
            {
               log_event("cloudflare cache_purge_failed" + context);
               return false;
            }
            log_event("cloudflare cache_purge_succeeded" + context);
         }
         else
            log_event("cloudflare cache_purge_skipped_unchanged url=" + m_packageUrl + " stamp=" + stamp);

         // Record successful invalidation before checking the edge. A stale edge
         // response must not trigger the same purge again on retry.
         if (!commit(receipt, key))
         {
            log_event("cloudflare cache_purge_receipt_commit_failed root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
      }
      else
         log_event("cloudflare cache_purge_skipped_already_purged url=" + m_packageUrl + " stamp=" + stamp);

      bool ok = verify(entries, false) && stable("after_public") && commit(processed, stamp);
      if (ok)
      {
         log_event("latest_change.txt published root=" + string(m_root) + " stamp=" + stamp + " url=" + m_packageUrl);
      }
      else
      {
         log_event("latest_change.txt publish_incomplete root=" + string(m_root) + " stamp=" + stamp + " url=" + m_packageUrl);
      }
      return ok;
   }

   bool store_cache::publish_target(const ::file::path & root, const ::file::path & state, const string & packageUrl, const ::file::path & publicRoot)
   {
      auto savedRoot = m_root;
      auto savedPublicRoot = m_publicRoot;
      auto savedState = m_state;
      auto savedUrl = m_packageUrl;
      m_root = root;
      m_publicRoot = publicRoot;
      m_state = state;
      m_packageUrl = packageUrl;
      directory()->create(m_state);
      bool ok = publish();
      m_root = savedRoot;
      m_publicRoot = savedPublicRoot;
      m_state = savedState;
      m_packageUrl = savedUrl;
      return ok;
   }

   void store_cache::run()
   {
      m_store = open_store(this);
      auto stateBase = m_store->local_folder();
      m_state = stateBase / m_state;
      directory()->create(m_state);
      auto lock = file()->get_file(m_state / "watch.lock", ::file::e_open_write | ::file::e_open_create |
         ::file::e_open_no_truncate | ::file::e_open_share_exclusive | ::file::e_open_no_exception_on_open);
      if (!lock || !lock->is_opened())
      {
         warning() << "Cannot lock store cache watcher. Check for another instance.";
         log_event("store_cache lock_failed: Cannot lock store cache watcher. Check for another instance.");
         return;
      }
      auto changed = allocateø ::manual_reset_happening();
      ::file::watch * watch = nullptr;
      ::file::watch * storeWatch = nullptr;
      while (task_get_run())
      {
         try
         {
            if (!authorize()) break;
            if (!watch && directory()->is(m_root))
            {
               watch = file_watcher()->add_watch_listener(m_root, [this, changed](::file::action * action)
               {
                  if (action->m_pathFile.name().case_insensitive_equals("latest_change.txt"))
                  {
                     log_event("latest_change.txt file_changed path=" + string(action->m_pathFile));
                     changed->set_happening();
                  }
               }, false);
               log_event("latest_change.txt watch_started root=" + string(m_root));
            }
            if (!storeWatch && m_storeRoot.has_character() && directory()->is(m_storeRoot))
            {
               storeWatch = file_watcher()->add_watch_listener(m_storeRoot, [this, changed](::file::action * action)
               {
                  if (action->m_pathFile.name().case_insensitive_equals("latest_change.txt"))
                  {
                     log_event("latest_change.txt file_changed path=" + string(action->m_pathFile));
                     changed->set_happening();
                  }
               }, true);
               log_event("latest_change.txt watch_started store_root=" + string(m_storeRoot));
            }
            changed->reset_happening();
            bool ok = publish();
            if (m_storeRoot.has_character() && directory()->is(m_storeRoot))
            {
               ::file::listing_base osListing;
               osListing.set_folder_listing(m_storeRoot, e_depth_none);
               directory()->enumerate(osListing);
               for (auto & osFolder : osListing)
               {
                  if (!task_get_run()) break;
                  if (!file()->exists(osFolder / "latest_change.txt")) continue;
                  string osName = osFolder.name();
                  if (osName.is_empty()) continue;
                  ::file::path publicTarget;
                  if (m_publicStoreRoot.has_character())
                  {
                     publicTarget = m_publicStoreRoot / osName;
                  }
                  if (!publish_target(osFolder, stateBase / "netnode/store-cache" / osName, "https://" + osName + ".ca2.site/", publicTarget))
                     ok = false;
               }
            }
            if (!ok)
            {
               warning() << "Store cache publication pending, retrying in 60 seconds.";
               log_event("store_cache publish_pending: retrying in 60 seconds.");
               task_sleep(60_s);
               continue;
            }
            // Poll as a fallback for missed events or a replaced Dropbox directory.
            for (int i = 0; i < 60 && task_get_run(); ++i)
               if (changed->wait(1_s).succeeded()) break;
         }
         catch (...)
         {
            warning() << "Store cache check failed, retrying in 60 seconds.";
            log_event("store_cache check_failed: retrying in 60 seconds.");
            task_sleep(60_s);
         }
      }
      if (watch) file_watcher()->erase_watch(watch);
      if (storeWatch) file_watcher()->erase_watch(storeWatch);
   }
}
