#pragma once

#include <string>
#include <vector>

namespace desktop_portal
{
   struct file_filter
   {
      std::string name;
      std::vector<std::string> patterns;
   };

   struct file_request
   {
      bool save = false;
      bool multiple = false;
      bool directory = false;
      std::string start_directory;
      std::vector<file_filter> filters;
   };

   struct file_response
   {
      std::vector<std::string> paths;
      int selected_filter = -1;
      std::string error;
   };

   // Run on a worker thread. The portal owns and displays the native dialog.
   file_response choose_files(const file_request & request);
}
