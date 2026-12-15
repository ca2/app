#include "platform.h"
#include "system.h"
#include "application.h"
#include "session.h"
////#include "acme/exception/exception.h"
#include "acme/parallelization/pool.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/system_setup.h"
#include "aqua/constant/idpool.h"
#include "aqua/audio/audio.h"
#include "aqua/audio/audio_mixer.h"
#include "aqua/multimedia/multimedia.h"
#include "aqua/xml/xml.h"


namespace aqua
{


   system::system()
   {

      //m_paquasystem = this;
      //set_layer(LAYERED_AQUA, this);

      common_construct();

      factory()->add_factory_item < ::aqua::session, ::apex::session >();
      factory()->add_factory_item < ::xml::xml >();


   }


   system::~system()
   {


   }


   void system::common_construct()
   {

      //factory()->add_factory_item < ::aqua::application, ::apex::application >();
      //factory()->add_factory_item < ::aqua::idpool, ::acme::idpool >();
      //factory()->add_factory_item < ::aqua::multimedia >();

   }


   // void system::on_set_platform()
   // {
   //
   //    ::apex::system::on_set_platform();
   //
   //
   // }


   void system::on_initialize_particle()
   {

      //auto estatus = 
      
      ::apex::system::on_initialize_particle();


      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   void system::on_add_session(::platform::session* papexsession)
   {

      ::apex::system::on_add_session(papexsession);

      //if (papexsession->m_iEdge == 0)
      //{

      //   if (!m_papex)
      //   {

      //      m_paquasession = papexsession->m_paquasession;

      //   }

      //}

      //papexsession = this;

   }

   //void system::initialize_rich_text()
   //{

   //   if (!__rich_text_initialize())
   //   {

   //      return false;

   //   }

   //   return ::success;

   //}

   ::xml::xml * system::_xml()
   {

      if (m_pxml)
      {

         return m_pxml;

      }

      //auto estatus = 
      
      construct_newø(m_pxml);

      //if (!estatus)
      //{

      //   return m_pxml;

      //}

      //estatus =
      
      m_pxml->init1();

      //if (!estatus)
      //{

      //   return m_pxml;

      //}

      //estatus = 
      m_pxml->init();

      //if (!estatus)
      //{

      //   return m_pxml;

      //}

      return m_pxml;

   }


   void system::speak(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrLang, enum_gender egender)
   {

      try
      {

         if (application()->m_bAudio)
         {

            audio()->speak(scopedstrLang, scopedstr, e_synchronicity_synchronous);

            return;

         }

      }
      catch (...)
      {

      }

      ::apex::system::speak(scopedstr, scopedstrLang, egender);

   }


   void system::create_audio()
   {

      auto & pfactory = factory("audio");

      //if (!pfactory)
      //{

      //   return pfactory;

      //}

      //auto estatus = 
      pfactory->constructø(this, m_paudio);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      ///estatus = 
      m_paudio->init3();

      //if(!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   ::aqua::multimedia* system::defer_get_multimedia()
   {

      if (!m_pmultimedia)
      {

         defer_multimedia();

      }

      return m_pmultimedia;

   }


   ::aqua::audio_mixer * system::get_audio_mixer()
   {

      if (!m_paudiomixer)
      {

         defer_audio_mixer();

      }

      return m_paudiomixer;

   }


   void system::initialize_xml()
   {

      constructø(m_pxml);

      m_pxml->init();

      m_pxml->init1();

   }


   ::aqua::audio * system::audio()
   {

      if(!m_paudio)
      { 
      
         create_audio();
      
      }
    
      return m_paudio;
    
   }


   bool system::has_audio() const
{ return ::is_set(m_paudio); }
   void system::defer_multimedia()
   {

      if (m_pmultimedia)
      {

         return;

      }

//      critical_section_lock synchronouslock(&m_criticalsection);

      //try
      //{

//         auto psetup = ::system_setup::get_first(::system_setup::flag_multimedia);
//
//         if (psetup)
//         {
//
//            auto pelement = psetup->create_particle();

            //if (!pelement)
            //{

            //   throw ::exception()

            //   //return error_no_factory;

            //}

            //auto estatus = 
            
//            constructø(m_pmultimedia, pelement);
      constructø(m_pmultimedia);

            //if (!estatus)
            //{

            //   return estatus;

            //}

//         }
//
//      }
//      catch (...)
//      {
//
//         throw ::exception(error_exception);
//
//      }

      ///auto estatus = 
      
      m_pmultimedia->initialize_multimedia(this);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;
      

      //string strName;

      //auto pszName = ::multimedia_get_library_name();

      //if (::is_set(scopedstrName) && !strcmp(scopedstrName, "veriwell_multimedia"))
      //{

      //   strName = "veriwell_multimedia";

      //}
      //else
      //{

      //   strName = "multimedia";

      //}

      //auto plibrary = get_library(strName);

      //if (plibrary)
      //{

//         auto pgetnewmultimedia = plibrary->get<PFUNCTION_GET_NEW_MULTIMEDIA>("get_new_multimedia");

  //       constructø(m_pmultimedia, ::pointer_transfer(pgetnewmultimedia()));

//    m_pmultimedia->initialize_multimedia(this);

      //}
      //else
      //{

      //   constructø(m_pmultimedia);

      //}

   }

::aqua::multimedia * system::multimedia()
{ return m_pmultimedia; }

   void system::defer_audio_mixer()
   {

      if (m_paudiomixer)
      {

         return;

      }

      auto pfactory = audio_mixer_factory();

      if (pfactory)
      {

         pfactory->merge_to_global_factory();

         pfactory->constructø(this, m_paudiomixer);

         if (m_paudiomixer)
         {

            m_paudiomixer->init1();

         }

      }

   }


   ::factory::factory_pointer system::audio_mixer_factory()
   {

      ::factory::factory_pointer pfactory;

#ifdef WINDOWS_DESKTOP

      pfactory = factory("audio_mixer", "mmsystem");

#elif defined(WINDOWS_DESKTOP)

      pfactory = factory("audio_mixer", "macos");

#elif defined(LINUX)

      pfactory = factory("audio_mixer", "alsa");

#endif

      return pfactory;

   }


   void system::defer_audio()
   {

      // Try to make gradually ca2 more "on demand",
      // and less dependent of preparation or pre-knowledge from the
      // application developer that something need to be prepared
      // or initialized even when it maybe be not used later, just 
      // because it may be used later.
      // This sort of pre initialization can be done with
      // a different approach, where the application developer can
      // improve the user experience by preparing or initializing
      // something, but not required to do so, because the platform
      // is able to do it automatically.

      //if(application()->m_bAudio.is_set_true())
      //{

      //   if (!m_paudio)
      //   {

      //      //auto estatus =
      //      
      //      create_audio();

      //      //if (!estatus)
      //      //{

      //      //   return estatus;

      //      //}

      //      application()->m_bAudio = ::is_set(m_paudio);

      //      //return estatus;

      //   }

      //}

      //return ::success_none;

   }


   bool system::has_audio()
   {

      return application()->m_bAudio.is_set_true();

   }



} // namespace aqua



