
#include "platform.h"
#include "application.h"
#include "install.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/platform/node.h"


namespace coding
{
#if INSTALL_GIT_ServiceControlManager
   bool application::__is_git_scm_installed()
   {
      return node()->has_posix_shell_command("git");
   }
#endif
} // namespace coding
