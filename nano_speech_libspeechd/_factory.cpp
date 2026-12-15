#include "platform.h"
#include "speech.h"

IMPLEMENT_FACTORY(nano_speech_libspeechd)
{

   pfactory->add_factory_item < ::libspeechd::nano::speech::speech, ::nano::speech::speech >();

}

#if 0 // Original SAPI source for reference.
#include "platform.h"
#include "speech.h"


IMPLEMENT_FACTORY(nano_speech_sapi)
{

   pfactory->add_factory_item < ::sapi::nano::speech::speech, ::nano::speech::speech >();

}
#endif
