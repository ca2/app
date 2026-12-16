#include "platform.h"
#include "acme/_application_library.h"
#include "acme/platform/release_time.h"
#define APPLICATION_NAMESPACE app_just_apex_message_box
#include "acme/inline/application/main_application_library.inl"



__BEGIN_RELEASE_TIME(app_just_apex_message_box)
#if __has_include(<release_time.txt>)
#include <release_time.txt>
#else
#include "release_time.txt"
#endif
__END_RELEASE_TIME()



