// Created by camilo on 2026-12-14 12:10 <3ThomasBorregaardSorensen!! Mummi!! bilbo!!
#pragma once


#include "acme/platform/department.h"


namespace nano
{


   namespace audio
   {


      class CLASS_DECL_ACME audio :
              virtual public ::platform::department
      {
      public:


         inline static const_char_pointer represented_component_name()
         {

            return "nano_audio";

         }


         //string_map_base<::pointer<::nano::audio::user>> m_usermap;

         audio();
         ~audio() override;


         void on_initialize_particle() override;


         virtual void play_audio(const ::payload& payload);


         //virtual ::pointer<::nano::account::user> get_user(const ::pointer < ::nano::account::id > & pid);

         //virtual ::pointer<::nano::account::user> _get_user(const ::pointer < ::nano::account::id > & pid);

         //virtual ::pointer < ::nano::account::id > username_id(const ::scoped_string & scopedstrUsername);

         //virtual ::pointer < ::nano::account::id > current_user_id();

      };


   } // dynamic_library


} // nano


