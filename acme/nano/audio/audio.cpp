// Created by camilo on 2026-12-14 12:10 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
#include "platform.h"
#include "audio.h"
// #include "id.h"
#include "acme/exception/interface_only.h"
#include "acme/parallelization/synchronous_lock.h"


namespace nano
{


   namespace audio
   {


      audio::audio()
      {


      }


      audio::~audio()
      {


      }


      void audio::on_initialize_particle()
      {

         ::platform::department::on_initialize_particle();

         defer_create_synchronization();

      }


      void audio::play_audio(const ::payload& payload)
      {



      }


      //::pointer<::nano::account::user> account::get_user(const ::pointer < ::nano::account::id > & pid)
      //{

      //   _synchronous_lock lock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //   auto &puser = m_usermap[pid->as_string()];

      //   if (!puser)
      //   {

      //      puser = _get_user(pid);

      //   }

      //   return puser;

      //}


      //::pointer<::nano::account::user> account::_get_user(const ::pointer < ::nano::account::id > & pid)
      //{

      //   throw ::interface_only();

      //   return nullptr;

      //}


      //::pointer<::nano::account::id> account::username_id(const ::scoped_string & scopedstrUsername)
      //{

      //   throw ::interface_only();

      //   return nullptr;

      //}


      //::pointer<::nano::account::id> account::current_user_id()
      //{

      //   throw ::interface_only();

      //   return nullptr;

      //}


   } // namespace audio


} // namespace nano



