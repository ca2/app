//
// Created by camilo on 2026-12-28 21:49 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//


#include "ace/_.h"
#include "ace/ace.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

#if !defined(ACE_HAS_OS_BACKEND)
#   if defined(ACE_POSIX)
#      include <errno.h>
#      include <fcntl.h>
#      include <pwd.h>
#      include <sys/stat.h>
#      include <sys/utsname.h>
#      include <sys/wait.h>
#      include <unistd.h>
#   elif defined(ACE_WINDOWS)
#      define WIN32_LEAN_AND_MEAN
#      include <windows.h>
#      include <direct.h>
#   endif
#endif


namespace ace
{


   std::string join_path(const std::string & a, const std::string & b)
   {

      if (a.empty())
      {
         return b;
      }
      if (b.empty())
      {
         return a;
      }

#if defined(ACE_WINDOWS)
      const char sep = '\\';
      const bool a_has_sep = (a.back() == '/' || a.back() == '\\');
      const bool b_has_sep = (b.front() == '/' || b.front() == '\\');
#else
      const char sep = '/';
      const bool a_has_sep = (a.back() == '/');
      const bool b_has_sep = (b.front() == '/');
#endif

      if (a_has_sep && b_has_sep)
      {
         return a + b.substr(1);
      }
      if (!a_has_sep && !b_has_sep)
      {
         return a + sep + b;
      }
      return a + b;

   }


   std::string executable_name(const std::string & app_root, const std::string & app_name)
   {

      std::string name = "_" + app_root + "_" + app_name;
      for (char & c : name)
      {
         if (c == '/' || c == '-')
         {
            c = '_';
         }
      }
#if defined(ACE_WINDOWS)
      name += ".exe";
#endif
      return name;

   }


   std::string download_url(const std::string & app_root, const std::string & app_name)
   {

      const std::string os = os_id();
      const std::string arch = architecture();
      if (os.empty() || arch.empty() || app_root.empty() || app_name.empty())
      {
         return {};
      }
      return "https://" + os + ".ca2.site/" + arch + "/" + app_root + "/" + app_name + ".zip";

   }


   std::string timestamp_for_filename()
   {

      const std::time_t now = std::time(nullptr);
      std::tm local_tm {};
#if defined(ACE_WINDOWS)
      localtime_s(&local_tm, &now);
#else
      localtime_r(&now, &local_tm);
#endif
      char buf[32] {};
      std::snprintf(
         buf,
         sizeof(buf),
         "%04d-%02d-%02d_%02d-%02d-%02d",
         local_tm.tm_year + 1900,
         local_tm.tm_mon + 1,
         local_tm.tm_mday,
         local_tm.tm_hour,
         local_tm.tm_min,
         local_tm.tm_sec);
      return buf;

   }


   launch_options parse_launch_options(int argc, char ** argv)
   {

      launch_options opts;
      static constexpr const char kTracePrefix[] = "--trace-level=";
      const std::size_t trace_prefix_len = sizeof(kTracePrefix) - 1;

      for (int i = 1; i < argc; ++i)
      {
         if (!argv[i])
         {
            continue;
         }
         const std::string arg = argv[i];
         if (arg == "--install-only" || arg == "--only-install")
         {
            opts.install_only = true;
         }
         else if (arg.compare(0, trace_prefix_len, kTracePrefix) == 0)
         {
            opts.trace_level = arg.substr(trace_prefix_len);
         }
         else
         {
            opts.extra_args.push_back(arg);
         }
      }

      return opts;

   }


   int launch_app(
      const std::string & app_root,
      const std::string & app_name,
      const launch_options & options)
   {

      const std::string app_id = app_root + "/" + app_name;
      std::printf("Starting installer for \"%s\"...\n", app_id.c_str());

      const std::string url = download_url(app_root, app_name);
      if (url.empty())
      {
         std::fprintf(stderr, "Error: could not determine download URL for \"%s\".\n", app_id.c_str());
         return 1;
      }

      const std::string home = home_directory();
      if (home.empty())
      {
         std::fprintf(stderr, "Error: could not determine user home directory.\n");
         return 1;
      }

      const std::string app_dir = join_path(join_path(join_path(home, "application"), app_root), app_name);
      const std::string binary_dir = join_path(app_dir, "binary");
      const std::string log_dir = join_path(app_dir, "log");

      if (!create_directories(binary_dir) || !create_directories(log_dir))
      {
         std::fprintf(stderr, "Error: failed to create installation directories under \"%s\".\n", app_dir.c_str());
         return 1;
      }

      const std::string exe_name = executable_name(app_root, app_name);
      const std::string exe_path = join_path(binary_dir, exe_name);
      const std::string zip_path = join_path(binary_dir, "_" + exe_name + ".zip");

      std::printf("Downloading %s...\n", url.c_str());
      if (!download_file(url, zip_path))
      {
         std::fprintf(stderr, "Error: failed to download \"%s\".\n", url.c_str());
         return 1;
      }

      const std::uint64_t bytes = file_size(zip_path);
      std::printf("Downloaded %.2f MiB.\n", static_cast<double>(bytes) / 1048576.0);

      std::printf("Extracting to %s...\n", binary_dir.c_str());
      if (!extract_zip(zip_path, binary_dir))
      {
         std::fprintf(stderr, "Error: failed to extract \"%s\" into \"%s\".\n", zip_path.c_str(), binary_dir.c_str());
         return 1;
      }

      if (!file_exists(exe_path))
      {
         std::fprintf(stderr, "Error: expected executable not found after extraction: \"%s\".\n", exe_path.c_str());
         return 1;
      }

      if (!set_executable(exe_path))
      {
         std::fprintf(stderr, "Warning: could not set execute permission on \"%s\".\n", exe_path.c_str());
      }

      if (options.install_only)
      {
         std::printf("Installed \"%s\" at %s.\n", app_id.c_str(), exe_path.c_str());
         return 0;
      }

      std::vector<std::string> args = options.extra_args;
      if (!options.trace_level.empty())
      {
         args.push_back("--trace-level=" + options.trace_level);
      }

      const std::string log_path = join_path(log_dir, timestamp_for_filename() + ".txt");
      std::printf("Launching %s...\n", exe_path.c_str());
      if (!launch_detached(exe_path, args, log_path))
      {
         std::fprintf(stderr, "Error: failed to launch \"%s\".\n", exe_path.c_str());
         return 1;
      }

      std::printf("Launched \"%s\" (log: %s).\n", app_id.c_str(), log_path.c_str());
      return 0;

   }


   int launch_app(
      const std::string & app_root,
      const std::string & app_name,
      int argc,
      char ** argv)
   {

      return launch_app(app_root, app_name, parse_launch_options(argc, argv));

   }


#if !defined(ACE_HAS_OS_BACKEND)

   // Generic fallback backend for platforms without a dedicated <os>.cpp yet.

   std::string os_id()
   {
#if defined(ACE_LINUX)
      return "linux";
#elif defined(ACE_FREEBSD)
      return "freebsd";
#elif defined(ACE_NETBSD)
      return "netbsd";
#elif defined(ACE_OPENBSD)
      return "openbsd";
#elif defined(ACE_MACOS)
      return "macos";
#elif defined(ACE_WINDOWS)
      return "windows";
#else
      return {};
#endif
   }

   std::string architecture()
   {
#if defined(ACE_POSIX)
      struct utsname info {};
      if (::uname(&info) == 0)
      {
         const std::string m = info.machine;
         if (m == "x86_64" || m == "amd64") return "x64";
         if (m == "aarch64" || m == "arm64")
         {
#if defined(ACE_LINUX)
            return "aarch64";
#else
            return "arm64";
#endif
         }
         if (m == "i386" || m == "i486" || m == "i586" || m == "i686") return "x86";
         return m;
      }
      return {};
#elif defined(ACE_WINDOWS)
#   if defined(_M_ARM64) || defined(__aarch64__)
      return "arm64";
#   elif defined(_M_X64) || defined(__x86_64__)
      return "x64";
#   else
      return "Win32";
#   endif
#else
      return {};
#endif
   }

   std::string home_directory()
   {
#if defined(ACE_WINDOWS)
      const char * profile = std::getenv("USERPROFILE");
      return profile ? std::string(profile) : std::string();
#else
      if (const char * home = std::getenv("HOME"); home && *home)
      {
         return home;
      }
      if (struct passwd * pw = ::getpwuid(::getuid()); pw && pw->pw_dir)
      {
         return pw->pw_dir;
      }
      return {};
#endif
   }

   bool create_directories(const std::string & path)
   {
      if (path.empty()) return false;
      std::string current;
      std::size_t pos = 0;
      while (pos < path.size())
      {
         const std::size_t next = path.find_first_of("/\\", pos);
         if (next == std::string::npos)
         {
            current = path;
            pos = path.size();
         }
         else
         {
            current = path.substr(0, next);
            pos = next + 1;
         }
         if (current.empty()) continue;
#if defined(ACE_WINDOWS)
         if (current.size() == 2 && current[1] == ':') continue;
         _mkdir(current.c_str());
#else
         if (::mkdir(current.c_str(), 0755) != 0 && errno != EEXIST)
         {
            return false;
         }
#endif
      }
      return true;
   }

   bool file_exists(const std::string & path)
   {
#if defined(ACE_WINDOWS)
      const DWORD attrs = ::GetFileAttributesA(path.c_str());
      return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
#else
      struct stat st {};
      return ::stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);
#endif
   }

   std::uint64_t file_size(const std::string & path)
   {
#if defined(ACE_WINDOWS)
      WIN32_FILE_ATTRIBUTE_DATA data {};
      if (!::GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &data)) return 0;
      return (static_cast<std::uint64_t>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
#else
      struct stat st {};
      if (::stat(path.c_str(), &st) != 0) return 0;
      return static_cast<std::uint64_t>(st.st_size);
#endif
   }

   bool set_executable(const std::string & path)
   {
#if defined(ACE_WINDOWS)
      (void)path;
      return true;
#else
      struct stat st {};
      if (::stat(path.c_str(), &st) != 0) return false;
      mode_t mode = st.st_mode | S_IXUSR;
      if (st.st_mode & S_IRGRP) mode |= S_IXGRP;
      if (st.st_mode & S_IROTH) mode |= S_IXOTH;
      return ::chmod(path.c_str(), mode) == 0;
#endif
   }

   bool command_exists(const std::string & command)
   {
#if defined(ACE_POSIX)
      if (command.empty()) return false;
      if (command.find('/') != std::string::npos)
      {
         return ::access(command.c_str(), X_OK) == 0;
      }
      const char * path_env = std::getenv("PATH");
      if (!path_env) return false;
      const std::string paths = path_env;
      std::size_t start = 0;
      while (start <= paths.size())
      {
         const std::size_t colon = paths.find(':', start);
         const std::string dir = (colon == std::string::npos)
            ? paths.substr(start)
            : paths.substr(start, colon - start);
         if (!dir.empty())
         {
            const std::string candidate = join_path(dir, command);
            if (::access(candidate.c_str(), X_OK) == 0) return true;
         }
         if (colon == std::string::npos) break;
         start = colon + 1;
      }
      return false;
#else
      (void)command;
      return false;
#endif
   }

   int run_command(const std::vector<std::string> & argv)
   {
#if defined(ACE_POSIX)
      if (argv.empty()) return -1;
      std::vector<char *> c_argv;
      c_argv.reserve(argv.size() + 1);
      for (const auto & s : argv) c_argv.push_back(const_cast<char *>(s.c_str()));
      c_argv.push_back(nullptr);

      const pid_t pid = ::fork();
      if (pid < 0) return -1;
      if (pid == 0)
      {
         ::execvp(c_argv[0], c_argv.data());
         ::_exit(127);
      }
      int status = 0;
      pid_t waited = -1;
      do { waited = ::waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
      if (waited != pid) return -1;
      if (WIFEXITED(status)) return WEXITSTATUS(status);
      return -1;
#else
      (void)argv;
      return -1;
#endif
   }

   bool ensure_package(
      const std::string & command,
      const std::string & package_name,
      const std::string & purpose)
   {
      if (command_exists(command)) return true;
      std::fprintf(
         stderr,
         "Required tool '%s' (package '%s') is not installed (needed for %s). Please install it and retry.\n",
         command.c_str(),
         package_name.c_str(),
         purpose.c_str());
      return false;
   }

   bool download_file(const std::string & url, const std::string & destination_path)
   {
      const std::string temp_path = destination_path + ".part";
      std::remove(temp_path.c_str());
      int rc = -1;
      if (command_exists("curl"))
      {
         rc = run_command({"curl", "-fSL", "--connect-timeout", "15", "-o", temp_path, url});
      }
      else if (command_exists("wget"))
      {
         rc = run_command({"wget", "--timeout=15", "-O", temp_path, url});
      }
      if (rc == 0 && file_exists(temp_path) && file_size(temp_path) > 0)
      {
         std::remove(destination_path.c_str());
         if (std::rename(temp_path.c_str(), destination_path.c_str()) == 0) return true;
      }
      std::remove(temp_path.c_str());
      return false;
   }

   bool extract_zip(const std::string & zip_path, const std::string & destination_dir)
   {
      if (!ensure_package("unzip", "unzip", "extracting packages")) return false;
      return run_command({"unzip", "-o", zip_path, "-d", destination_dir}) == 0;
   }

   bool launch_detached(
      const std::string & executable_path,
      const std::vector<std::string> & args,
      const std::string & log_path)
   {
#if defined(ACE_POSIX)
      const pid_t pid = ::fork();
      if (pid < 0) return false;
      if (pid > 0) return true;

      ::setsid();
      const int devnull = ::open("/dev/null", O_RDONLY);
      if (devnull >= 0)
      {
         ::dup2(devnull, STDIN_FILENO);
         if (devnull > STDERR_FILENO) ::close(devnull);
      }
      const int logfd = ::open(log_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
      if (logfd >= 0)
      {
         ::dup2(logfd, STDOUT_FILENO);
         ::dup2(logfd, STDERR_FILENO);
         if (logfd > STDERR_FILENO) ::close(logfd);
      }

      std::vector<char *> c_argv;
      c_argv.reserve(args.size() + 2);
      c_argv.push_back(const_cast<char *>(executable_path.c_str()));
      for (const auto & a : args) c_argv.push_back(const_cast<char *>(a.c_str()));
      c_argv.push_back(nullptr);

      ::execv(executable_path.c_str(), c_argv.data());
      ::_exit(127);
#else
      (void)executable_path;
      (void)args;
      (void)log_path;
      return false;
#endif
   }

#endif // !defined(ACE_HAS_OS_BACKEND)


} // namespace ace
