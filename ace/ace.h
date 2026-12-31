//
// Created by camilo on 2026-12-28 21:55 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#pragma once


#include "ace/_.h"
#include <cstdint>
#include <string>
#include <utility>
#include <vector>


namespace ace
{


   struct launch_options
   {

      bool install_only = false;
      std::string trace_level;
      std::vector<std::string> extra_args;

   };


   // -------------------------------------------------------------------------
   // Platform / OS abstraction (implemented per-OS, e.g. openbsd.cpp)
   // -------------------------------------------------------------------------

   // Lowercase OS identifier used in download hosts (e.g. "openbsd", "freebsd", "linux").
   std::string os_id();

   // Normalized target architecture ("x64", "arm64", "x86", or raw machine name).
   std::string architecture();

   // Current user's home directory.
   std::string home_directory();

   // Filesystem helpers (no exceptions).
   bool create_directories(const std::string & path);
   bool file_exists(const std::string & path);
   std::uint64_t file_size(const std::string & path);
   bool set_executable(const std::string & path);

   // Process & tool helpers.
   bool command_exists(const std::string & command);
   int run_command(const std::vector<std::string> & argv);

   // Checks whether `command` is installed; if not, guides the user inline and
   // offers to install `package_name` using the OS package manager.
   bool ensure_package(
      const std::string & command,
      const std::string & package_name,
      const std::string & purpose);

   // Downloads `url` to `destination_path`, prompting to install a downloader if needed.
   bool download_file(const std::string & url, const std::string & destination_path);

   // Extracts `zip_path` into `destination_dir`, prompting to install unzip if needed.
   bool extract_zip(const std::string & zip_path, const std::string & destination_dir);

   // Starts `executable_path` detached, redirecting output to `log_path`.
   bool launch_detached(
      const std::string & executable_path,
      const std::vector<std::string> & args,
      const std::string & log_path);


   // -------------------------------------------------------------------------
   // Portable bootstrap helpers (implemented in ace.cpp)
   // -------------------------------------------------------------------------

   std::string join_path(const std::string & a, const std::string & b);
   std::string executable_name(const std::string & app_root, const std::string & app_name);
   std::string download_url(const std::string & app_root, const std::string & app_name);
   std::string timestamp_for_filename();

   launch_options parse_launch_options(int argc, char ** argv);

   int launch_app(
      const std::string & app_root,
      const std::string & app_name,
      const launch_options & options = {});

   int launch_app(
      const std::string & app_root,
      const std::string & app_name,
      int argc,
      char ** argv);


   // Lightweight value wrapper for readable one-line launchers:
   //   return ::ace::app("app-core", "store").launch(argc, argv);
   class app
   {
   public:

      std::string root;
      std::string name;

      app(std::string app_root, std::string app_name)
         : root(std::move(app_root))
         , name(std::move(app_name))
      {
      }

      std::string url() const { return download_url(root, name); }
      std::string binary_name() const { return executable_name(root, name); }

      int launch(const launch_options & options = {}) const
      {
         return launch_app(root, name, options);
      }

      int launch(int argc, char ** argv) const
      {
         return launch_app(root, name, argc, argv);
      }

   };


} // namespace ace


// Syntax sugar for minimal single-app bootstrap executables.
// Example:
//   #include "ace/ace.h"
//   ACE_LAUNCH_APP("app-core", "store")
#define ACE_LAUNCH_APP(APP_ROOT, APP_NAME)                   \
   int main(int argc, char ** argv)                          \
   {                                                         \
      return ::ace::app(APP_ROOT, APP_NAME).launch(argc, argv); \
   }
