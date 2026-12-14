//
// crypto_initializer.h
//
// Created by camilo 2021-05-24 05:39 BRT <3ThomasBS_!!
// Refactored to crypto_openssl by camilo 2021-11-19 14:19 BRT <3ThomasBS_!!
//
#include "platform.h"
#include "initializer.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/_operating_system.h"
#include "acme/platform/node.h"
#include "acme/prototype/mathematics/mathematics.h"
#include <openssl/ssl.h>
#include <openssl/crypto.h>
#include <openssl/rand.h>
//#include <openssl/engine.h>
#include <openssl/conf.h>


#include <openssl/conf.h>

#undef boolean


#if OPENSSL_VERSION_NUMBER < 0x10100000L

RAND_METHOD rand_meth;
extern "C" void crypto_initializer_locking_function(::i32 mode, ::i32 n, const_char_pointer file, ::i32 line);
extern "C" ulong crypto_initializer_id_function();

extern "C" ::i32 crypto_initializer_rand_seed(const void* buf, ::i32 num);
extern "C" ::i32 crypto_initializer_rand_bytes(::u8 * buf, ::i32 num);
extern "C" void crypto_initializer_rand_cleanup();
extern "C" ::i32 crypto_initializer_rand_add(const void* buf, ::i32 num, ::f64 entropy);
extern "C" ::i32 crypto_initializer_rand_pseudorand(::u8 * buf, ::i32 num);
extern "C" ::i32 crypto_initializer_rand_status();

#endif

namespace crypto_openssl
{


#if OPENSSL_VERSION_NUMBER < 0x10100000L


   map_base < ::i32, ::pointer < ::parallelization::mutex > > * g_pmapMutex = nullptr;


   ::pointer < ::parallelization::mutex > g_pmutexMap = nullptr;


#endif
   

   initializer::initializer()
   {

#if OPENSSL_VERSION_NUMBER < 0x10100000L

      m_rand_size = 1024;

      g_pmapMutex = system()->create_newø< ::map < ::i32, ::pointer < ::parallelization::mutex > > >();

      g_pmutexMap = system()->create_newø<::parallelization::mutex>();;

      OpenSSL_add_all_digests();

      CRYPTO_set_locking_callback(crypto_initializer_locking_function);
      CRYPTO_set_id_callback(crypto_initializer_id_function);


#endif


//#if OPENSSL_API_COMPAT < 0x10100000L
//
//      rand_meth.add = &crypto_initializer_rand_add;
//      rand_meth.bytes = &crypto_initializer_rand_bytes;
//      rand_meth.cleanup = &crypto_initializer_rand_cleanup;
//      rand_meth.pseudorand = &crypto_initializer_rand_pseudorand;
//      rand_meth.seed = &crypto_initializer_rand_seed;
//      rand_meth.status = &crypto_initializer_rand_status;
//
//      RAND_set_rand_method(&rand_meth);
//
//#endif

      //if (!initialized)
      {
         RAND_poll();
         // initialized = 1;
      }



   }


   initializer::~initializer()
   {

#if OPENSSL_VERSION_NUMBER < 0x10100000L

      DeleteRandFile();

      if (g_pmapMutex != nullptr)
      {
          
         delete g_pmapMutex;

         g_pmapMutex = nullptr;
         
      }

      if (g_pmutexMap != nullptr)
      {
         
         g_pmutexMap.release();
         
      }

#endif

   }


#if OPENSSL_VERSION_NUMBER < 0x10100000L


   void initializer::DeleteRandFile()
   {

      if (m_rand_file.has_character())
      {

         file()->erase(m_rand_file);

      }

   }


#endif


} // namespace crypto


#if OPENSSL_VERSION_NUMBER < 0x10100000L


extern "C" void crypto_initializer_locking_function(::i32 mode, ::i32 n, const_char_pointer file, ::i32 line)
{

   __UNREFERENCED_PARAMETER(file);

   __UNREFERENCED_PARAMETER(line);

   synchronous_lock synchronouslock(::crypto_openssl::g_pmutexMap);

   ::pointer < ::parallelization::mutex > pmutex;

   if (::crypto_openssl::g_pmapMutex != nullptr && !::crypto_openssl::g_pmapMutex->find(n, pmutex))
   {

      ::crypto_openssl::g_pmapMutex->operator [](n) = ::system()->create_newø<::parallelization::mutex>();;

      if (!::crypto_openssl::g_pmapMutex->find(n, pmutex))
      {

         return;

      }

   }

   if (pmutex == nullptr)
   {

      return;

   }

   synchronouslock.unlock();

   if (mode & CRYPTO_LOCK)
   {

      pmutex->lock();

   }
   else
   {

      pmutex->unlock();

   }

}

extern "C" ulong crypto_initializer_id_function()
{

   //#ifdef WIN32

   return (ulong) ::current_itask();

   //#else
   //
   //   ulong ul = (ulong)(iptr) ::pthread_self();
   //
   //   return ul;
   //
   //#endif
   //
}


extern "C" ::i32 crypto_initializer_rand_seed(const void* buf, ::i32 num)
{
   __UNREFERENCED_PARAMETER(buf);
   __UNREFERENCED_PARAMETER(num);
   return 1;
}


extern "C" ::i32 crypto_initializer_rand_bytes(::u8 * buf, ::i32 num)
{

   system()->mathematics()->random({buf, num});

   return 1;

}


extern "C" void crypto_initializer_rand_cleanup()
{

}


extern "C" ::i32 crypto_initializer_rand_add(const void* buf, ::i32 num, ::f64 entropy)
{
   __UNREFERENCED_PARAMETER(buf);
   __UNREFERENCED_PARAMETER(num);
   __UNREFERENCED_PARAMETER(entropy);
   return 1;
}


extern "C" ::i32 crypto_initializer_rand_pseudorand(::u8 * buf, ::i32 num)
{

   system()->mathematics()->random({buf, num});

   return num;

}


extern "C" ::i32 crypto_initializer_rand_status()
{

   return 1024;

}


#endif



