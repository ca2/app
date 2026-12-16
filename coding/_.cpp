#include "platform.h"
#include "acme/_library.h"
#include "acme/platform/release_time.h"


__BEGIN_RELEASE_TIME(coding)
#if __has_include(<release_time.txt>)
#include <release_time.txt>
#else
#include "release_time.txt"
#endif
__END_RELEASE_TIME()



