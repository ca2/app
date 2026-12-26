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

   // The marker carries no file list. Compare the complete, ordered publish inventory.
   string_array_base store_cache::inventory(const ::scoped_string & phase)
   {
      auto started = ::time::now();
      string context = " phase=" + string(phase) + " root=" + string(m_root);
      log_event("store_cache inventory_started" + context);
      ::file::listing_base listing;
      listing.set_file_listing(m_root, e_depth_recursively);
      directory()->enumerate(listing);
      ::file::path_array_base packages;
      const bool isMacOSStore = m_packageUrl == "https://macos.ca2.site/";
      for (auto & path : listing)
      {
         string relative = path.substr(m_root.length() + 1);
         const bool isMacOSTool = isMacOSStore &&
            (relative == "application_build_helper" ||
             relative == "ui_application_build_helper" ||
             relative == "coding_setup");
         if (path.case_insensitive_ends(".zip") || isMacOSTool)
            packages.add(path);
      }

      string_array_base entries;
      auto total = ::as_string(packages.get_count());
      log_event("store_cache inventory_listed" + context + " files=" + total + elapsed_ms(started));
      for (auto & path : packages)
      {
         if (!task_get_run())
         {
            log_event("store_cache inventory_stopped" + context + elapsed_ms(started));
            return {};
         }
         string relative = path.substr(m_root.length() + 1);
         auto progress = context + " file=" + ::as_string(entries.get_count() + 1) + "/" + total + " path=" + relative;
         log_event("store_cache hash_started" + progress);
         auto hashStart = ::time::now();
         string digest;
         try
         {
            digest = file()->get_hash(path, e_hash_sha256);
         }
         catch (...)
         {
            log_event("store_cache hash_failed" + progress + " reason=exception" + elapsed_ms(hashStart));
            throw;
         }
         if (digest.length() != 64)
         {
            log_event("store_cache hash_failed" + progress + " reason=invalid_digest" + elapsed_ms(hashStart));
            return {};
         }
         log_event("store_cache hash_completed" + progress + elapsed_ms(hashStart));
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
         entries.add(digest + url);
      }
      entries.predicate_sort([](const string & a, const string & b) { return a < b; });
      log_event("store_cache inventory_completed" + context + " files=" + total + elapsed_ms(started));
      return entries;
   }

   void store_cache::log_event(const ::scoped_string & scopedstrMessage)
   {
      information() << scopedstrMessage;
   }

   bool store_cache::verify(const string_array_base & entries, bool direct)
   {
      auto started = ::time::now();
      string stage = direct ? "origin_verify" : "public_verify";
      auto total = ::as_string(entries.get_count());
      log_event(stage + "_started url=" + m_packageUrl + " files=" + total);
      ::collection::count index = 0;
      for (auto & entry : entries)
      {
         string path = entry.substr(64);
         auto progress = " url=" + m_packageUrl + " file=" + ::as_string(++index) + "/" + total + " path=" + path;
         log_event(stage + "_file_started" + progress);
         auto requestStart = ::time::now();
         string hash;
         ::i32 httpStatus = 0;
         bool received;
         try
         {
            received = request(path, direct, hash, httpStatus);
         }
         catch (...)
         {
            log_event(stage + "_failed" + progress + " reason=exception" + elapsed_ms(requestStart));
            throw;
         }
         auto result = progress + " http_status=" + ::as_string(httpStatus) + elapsed_ms(requestStart);
         if (!received || hash != entry.left(64))
         {
            warning() << (direct ? "Origin" : "Public") << " verification failed: " << path;
            log_event(stage + "_failed" + result + (received ? " reason=hash_mismatch" : " reason=request_failed"));
            return false;
         }
         log_event(stage + "_file_verified" + result);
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

      auto entries = inventory("initial");
      if (entries.is_empty())
      {
         log_event("latest_change.txt empty_inventory root=" + string(m_root) + " stamp=" + stamp);
         return false;
      }
      auto snapshot = entries.implode("|");
      auto stable = [&](const ::scoped_string & phase)
      {
         auto context = " phase=" + string(phase) + " root=" + string(m_root) + " stamp=" + stamp;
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
         auto currentEntries = inventory(phase);
         if (currentEntries.is_empty())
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
      log_event("store_cache stability_wait_started root=" + string(m_root) + " stamp=" + stamp + " seconds=60");
      if (!task_sleep(60_s) || !stable("after_wait"))
      {
         log_event("latest_change.txt unstable_or_stopped root=" + string(m_root) + " stamp=" + stamp);
         return false;
      }
      if (!verify(entries, true) || !stable("after_origin"))
      {
         return false;
      }
      log_event("latest_change.txt origin_verified root=" + string(m_root) + " stamp=" + stamp
         + " files=" + ::as_string(entries.get_count()));

      // A stale edge response must not cause a second full-zone purge on retry.
      auto receipt = m_state / "purged.txt";
      auto key = m_cacheKey + "|" + stamp + "|" + snapshot;
      if (!file()->exists(receipt) || file()->as_string(receipt) != key)
      {
         log_event("cloudflare cache_purge_started root=" + string(m_root) + " stamp=" + stamp
            + " url=" + m_packageUrl + " zone_id=" + m_cacheKey);
         if (!purge())
         {
            log_event("cloudflare cache_purge_failed root=" + string(m_root) + " stamp=" + stamp
               + " url=" + m_packageUrl + " zone_id=" + m_cacheKey);
            return false;
         }
         if (!commit(receipt, key))
         {
            log_event("cloudflare cache_purge_receipt_commit_failed root=" + string(m_root) + " stamp=" + stamp);
            return false;
         }
         log_event("cloudflare cache_purge_succeeded root=" + string(m_root) + " stamp=" + stamp
            + " url=" + m_packageUrl + " zone_id=" + m_cacheKey);
      }
      else
      {
         log_event("cloudflare cache_purge_skipped_already_purged root=" + string(m_root) + " stamp=" + stamp
            + " url=" + m_packageUrl);
      }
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

   bool store_cache::publish_target(const ::file::path & root, const ::file::path & state, const string & packageUrl)
   {
      auto savedRoot = m_root;
      auto savedState = m_state;
      auto savedUrl = m_packageUrl;
      m_root = root;
      m_state = state;
      m_packageUrl = packageUrl;
      directory()->create(m_state);
      bool ok = publish();
      m_root = savedRoot;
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
                  if (!publish_target(osFolder, stateBase / "netnode/store-cache" / osName, "https://" + osName + ".ca2.site/"))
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
