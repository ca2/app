//
// OpenBSD backend for ace (static_ace)
// Created by camilo on 2026-12-28 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

#include "ace/_.h"
#include "ace/ace.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>


namespace ace
{


   namespace
   {


      bool prompt_yes_default(const char * prompt)
      {

         std::printf("%s", prompt);
         std::fflush(stdout);

         char line[64] {};
         if (!std::fgets(line, sizeof(line), stdin))
         {
            return false;
         }

         for (const char * p = line; *p; ++p)
         {
            if (*p == ' ' || *p == '\t')
            {
               continue;
            }
            if (*p == '\n' || *p == '\r' || *p == 'y' || *p == 'Y')
            {
               return true;
            }
            return false;
         }
         return true;

      }


      bool try_download_with_curl_or_wget(const std::string & url, const std::string & temp_path)
      {

         if (command_exists("curl"))
         {
            const int rc = run_command({
               "curl",
               "-fSL",
               "--connect-timeout", "15",
               "--progress-bar",
               "-o", temp_path,
               url
            });
            return rc == 0 && file_exists(temp_path) && file_size(temp_path) > 0;
         }

         if (command_exists("wget"))
         {
            const int rc = run_command({
               "wget",
               "--timeout=15",
               "-O", temp_path,
               url
            });
            return rc == 0 && file_exists(temp_path) && file_size(temp_path) > 0;
         }

         return false;

      }


   } // namespace


   std::string os_id()
   {

      return "openbsd";

   }


   std::string architecture()
   {

      struct utsname info {};
      if (::uname(&info) == 0)
      {
         const std::string machine = info.machine;
         if (machine == "amd64" || machine == "x86_64")
         {
            return "x64";
         }
         if (machine == "arm64" || machine == "aarch64")
         {
            return "arm64";
         }
         if (machine == "i386" || machine == "i686")
         {
            return "x86";
         }
         return machine;
      }

#if defined(__aarch64__)
      return "arm64";
#elif defined(__x86_64__)
      return "x64";
#else
      return {};
#endif

   }


   std::string home_directory()
   {

      if (const char * home = std::getenv("HOME"); home && *home)
      {
         return home;
      }
      if (struct passwd * pw = ::getpwuid(::getuid()); pw && pw->pw_dir)
      {
         return pw->pw_dir;
      }
      return {};

   }


   bool create_directories(const std::string & path)
   {

      if (path.empty())
      {
         return false;
      }

      std::string current;
      std::size_t pos = 0;

      while (pos < path.size())
      {
         const std::size_t next = path.find('/', pos);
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

         if (current.empty())
         {
            continue;
         }

         if (::mkdir(current.c_str(), 0755) != 0 && errno != EEXIST)
         {
            return false;
         }
      }

      return true;

   }


   bool file_exists(const std::string & path)
   {

      struct stat st {};
      return ::stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);

   }


   std::uint64_t file_size(const std::string & path)
   {

      struct stat st {};
      if (::stat(path.c_str(), &st) != 0)
      {
         return 0;
      }
      return static_cast<std::uint64_t>(st.st_size);

   }


   bool set_executable(const std::string & path)
   {

      struct stat st {};
      if (::stat(path.c_str(), &st) != 0)
      {
         return false;
      }

      mode_t mode = st.st_mode | S_IXUSR;
      if (st.st_mode & S_IRGRP)
      {
         mode |= S_IXGRP;
      }
      if (st.st_mode & S_IROTH)
      {
         mode |= S_IXOTH;
      }

      return ::chmod(path.c_str(), mode) == 0;

   }


   bool command_exists(const std::string & command)
   {

      if (command.empty())
      {
         return false;
      }

      if (command.find('/') != std::string::npos)
      {
         return ::access(command.c_str(), X_OK) == 0;
      }

      const char * path_env = std::getenv("PATH");
      if (path_env && *path_env)
      {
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
               if (::access(candidate.c_str(), X_OK) == 0)
               {
                  return true;
               }
            }
            if (colon == std::string::npos)
            {
               break;
            }
            start = colon + 1;
         }
      }

      static constexpr const char * kFallbackDirs[] = {"/usr/local/bin", "/usr/bin", "/bin", "/usr/sbin"};
      for (const char * dir : kFallbackDirs)
      {
         const std::string candidate = join_path(dir, command);
         if (::access(candidate.c_str(), X_OK) == 0)
         {
            return true;
         }
      }

      return false;

   }


   int run_command(const std::vector<std::string> & argv)
   {

      if (argv.empty())
      {
         return -1;
      }

      std::vector<char *> c_argv;
      c_argv.reserve(argv.size() + 1);
      for (const auto & arg : argv)
      {
         c_argv.push_back(const_cast<char *>(arg.c_str()));
      }
      c_argv.push_back(nullptr);

      const pid_t pid = ::fork();
      if (pid < 0)
      {
         return -1;
      }

      if (pid == 0)
      {
         ::execvp(c_argv[0], c_argv.data());
         ::_exit(127);
      }

      int status = 0;
      pid_t waited = -1;
      do
      {
         waited = ::waitpid(pid, &status, 0);
      }
      while (waited < 0 && errno == EINTR);

      if (waited != pid)
      {
         return -1;
      }

      if (WIFEXITED(status))
      {
         return WEXITSTATUS(status);
      }

      return -1;

   }


   bool ensure_package(
      const std::string & command,
      const std::string & package_name,
      const std::string & purpose)
   {

      if (command_exists(command))
      {
         return true;
      }

      std::vector<std::string> install_cmd;
      std::string display_cmd;

      if (::geteuid() == 0)
      {
         install_cmd = {"pkg_add", package_name};
         display_cmd = "pkg_add " + package_name;
      }
      else if (command_exists("doas"))
      {
         install_cmd = {"doas", "pkg_add", package_name};
         display_cmd = "doas pkg_add " + package_name;
      }
      else
      {
         install_cmd = {"su", "root", "-c", "pkg_add " + package_name};
         display_cmd = "su root -c \"pkg_add " + package_name + "\"";
      }

      std::printf(
         "\n'%s' is not installed (needed for %s).\n"
         "OpenBSD install command: %s\n",
         command.c_str(),
         purpose.c_str(),
         display_cmd.c_str());

      if (!::isatty(STDIN_FILENO))
      {
         std::fprintf(
            stderr,
            "Non-interactive session: please run '%s' and re-run this installer.\n",
            display_cmd.c_str());
         return false;
      }

      const std::string prompt = "Install '" + package_name + "' now and continue? [Y/n]: ";
      if (!prompt_yes_default(prompt.c_str()))
      {
         return false;
      }

      std::printf("Running: %s\n", display_cmd.c_str());
      const int rc = run_command(install_cmd);
      if (rc != 0)
      {
         std::fprintf(
            stderr,
            "Installation command exited with code %d. You can install manually with: %s\n",
            rc,
            display_cmd.c_str());
         return false;
      }

      return command_exists(command);

   }


   bool download_file(const std::string & url, const std::string & destination_path)
   {

      const std::string temp_path = destination_path + ".part";
      std::remove(temp_path.c_str());

      if (!command_exists("curl") && !command_exists("wget"))
      {
         ensure_package("curl", "curl", "downloading packages");
      }

      bool ok = try_download_with_curl_or_wget(url, temp_path);

      if (!ok && !command_exists("curl") && !command_exists("wget") && ::access("/usr/bin/ftp", X_OK) == 0)
      {
         std::printf("Falling back to OpenBSD base /usr/bin/ftp...\n");
         const int rc = run_command({"/usr/bin/ftp", "-V", "-o", temp_path, url});
         ok = (rc == 0 && file_exists(temp_path) && file_size(temp_path) > 0);
      }

      if (ok)
      {
         std::remove(destination_path.c_str());
         if (std::rename(temp_path.c_str(), destination_path.c_str()) == 0)
         {
            return true;
         }
      }

      std::remove(temp_path.c_str());
      return false;

   }


   bool extract_zip(const std::string & zip_path, const std::string & destination_dir)
   {

      if (!ensure_package("unzip", "unzip", "extracting packages"))
      {
         return false;
      }

      return run_command({"unzip", "-o", zip_path, "-d", destination_dir}) == 0;

   }


   bool launch_detached(
      const std::string & executable_path,
      const std::vector<std::string> & args,
      const std::string & log_path)
   {

      const pid_t pid = ::fork();
      if (pid < 0)
      {
         return false;
      }
      if (pid > 0)
      {
         return true;
      }

      ::setsid();

      const int devnull = ::open("/dev/null", O_RDONLY);
      if (devnull >= 0)
      {
         ::dup2(devnull, STDIN_FILENO);
         if (devnull > STDERR_FILENO)
         {
            ::close(devnull);
         }
      }

      const int logfd = ::open(log_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
      if (logfd >= 0)
      {
         ::dup2(logfd, STDOUT_FILENO);
         ::dup2(logfd, STDERR_FILENO);
         if (logfd > STDERR_FILENO)
         {
            ::close(logfd);
         }
      }

      const std::size_t slash = executable_path.find_last_of('/');
      if (slash != std::string::npos && slash > 0)
      {
         const std::string workdir = executable_path.substr(0, slash);
         (void)::chdir(workdir.c_str());
      }

      std::vector<char *> c_argv;
      c_argv.reserve(args.size() + 2);
      c_argv.push_back(const_cast<char *>(executable_path.c_str()));
      for (const auto & arg : args)
      {
         c_argv.push_back(const_cast<char *>(arg.c_str()));
      }
      c_argv.push_back(nullptr);

      ::execv(executable_path.c_str(), c_argv.data());
      ::_exit(127);

   }


} // namespace ace
