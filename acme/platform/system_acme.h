//
// Created by camilo on 2024-10-24 18:17 <3ThomasBorregaardSorensen!!
//
#pragma once



// Offloading apex(TBS)::app_core from deep stack stuff into acme(CSTBS) ::system 2022-02-22 by camilo at 07:19 <3ThomasBorregaardSorensen!!
//#pragma once


#include "acme/platform/platform_platform.h"
//#include "acme.h"
#include "acme/platform/context.h"
//#include "system_factory.h"
#include "acme/platform/application_flags.h"
#include "acme/constant/gender.h"
#include "acme/parallelization/_types.h"
#include "acme/prototype/collection/map.h"
#include "acme/prototype/prototype/factory.h"
#include "acme/parallelization/critical_section.h"


namespace accessibility
{
   class accessibility;
} // namespace accessibility



namespace platform
{


   struct acme_system_layer_t
   {


// ::platform::system

      //static ::platform::system * s_p;

      //::APPLICATION_FLAGS                      m_applicationflags;
      //::platform::platform * m_pplatform;


      //::aqua::system* m_paquasystem;
      //::aura::system* m_paurasystem;
      //::axis::system* m_paxissystem;
      //::berg::system* m_pbasesystem;
      //::bred::system* m_pbredsystem;
      //::core::system* m_pcoresystem;

      //task_map                                           m_taskmap;
      //task_id_map                                        m_taskidmap;
      //::map_base < ::task_index, ::task_index >   m_mapTaskOn;

      ::map_base < ::task_index, ::thread_storage >  m_mapThreadStorage;

      ::critical_section                              m_criticalsectionThreadStorage;

      ::pointer < ::task_message_queue >              m_ptaskmessagequeue;

      ::platform::session_map                         m_sessionmap;
      ::pointer < ::platform::session >               m_psession;
      bool                                            m_bFinalizeIfNoSessionSetting;
      bool                                            m_bFinalizeIfNoSession;
      bool m_bBranchMainThread;       
      bool m_bSystemLoadedFromALibrary;
      ::pointer < ::mathematics::mathematics >        m_pmathematics;
      // FROM MAIN (Now APPLICATION_FLAGS : merged on other classes?)

      ::pointer<profile_logger>                       m_pprofilelogger;
      bool                                            m_bOperatingAmbientFactory;
      bool                                            m_bGraphicsFactory;
      bool                                            m_bWindowingFactory;
      class ::time                                    m_timeProcedureTimerMinimumResolution;     

      ::pointer < manual_reset_happening >                m_pmanualresethappeningPlatformSystemFinished;
      ::pointer < manual_reset_happening >                m_pmanualresethappeningMainThreadEnd;

      ::i32_sz *                                      m_pintstringLanguageResourceMap;
      ::i32                                             m_iMatterFromHttpCache;

      const_char_pointer m_pszMain;

      bool                                                  m_bAcmeSystemDarkMode;
      class ::time                                          m_timeDarkMode;
      ::color::color                                        m_colorBackground;
      ::f64                                                m_dLuminance;
      ::pointer < ::innate_ui::innate_ui >                  m_pinnateui;

      ::pointer < ::micro::user >                           m_pmicrouser;
      ::pointer < ::acme::windowing::windowing >            m_pacmewindowing;
      ::factory::factory_pointer                            m_pfactoryAcmeWindowing;

      // END FROM MAIN (Now APPLICATION_FLAGS)

      // FROM ::main (Now main2)

      ::file::path                                    m_pathCacheDirectory;
      //class ::time                                  m_timeStart;
      class ::time                                    m_timeAfterApplicationFirstRequest;

      //::i32                                           m_iExitCode = 0;
      enum_trace_level                                m_etracelevelMinimum;
      ::pointer < ::platform::system_factory >        m_psystemfactory;
      // END FROM ::main (Now main2)

      ::pointer < ::platform::subsystem >             m_psubsystem;
      //::pointer < ::subsystem::string_table > m_pstringtable;
      //::pointer < ::subsystem::resource_loader > m_presourceloader;
      //::pointer<::platform::application>     application();
      // ::pointer<::platform::application>     application();

      ::pointer<::accessibility::accessibility> m_paccessibility;

      //::pointer<main_hold_base>                                             m_pmainholdbase;
      //::pointer<system_impl> *                                              m_psystemimpl;
#if defined(WINDOWS)
      hinstance m_hinstanceMain = nullptr;
#endif 


#if !defined(WINDOWS)
      ::pointer<::exception_translator>                                       m_pexceptiontranslator;
      
#endif
      ::pointer<::factory::factory>                                           m_pfactoryFolder;

      //      bool                                                                    m_bPostedInitialRequest;


      ::pointer<::apex::system>                                               m_psystemParent;

      ::pointer < ::prototype::prototype >                                    m_pprototype;
      //::pointer < ::parallelization::mutex >                                                 m_pmutexFactory;
      //string_map_base < ::pointer<::factory::factory >>                          m_mapFactory;
      //string_map_base < ::pointer<::factory::factory >>                          m_mapFactory;


      pointer< ::map_particle < string_map_base < ::pointer<::regular_expression::context >> >>       m_pmapRegularExpressionContext;

#ifdef __APPLE__
      void *                                                                  m_pmmos;
#endif

      //::pointer < ::draw2d::draw2d  >                                       m_pdraw2d;




      ::pointer < ::datetime::datetime >                                      m_pdatetime;

      ::pointer<::particle>                                                   m_pmutexUiDestroyed;

      ::pointer <::nano::nano >                                               m_pnano;


      ::pointer <::crypto::crypto >                                           m_pcrypto;

      string                                                                  m_strOsUserTheme;

      class ::time                                                            m_timeFileListingCache;
      //critical_section                                                      m_csEnumText;
      //string_map_base < i64_map < string > >                                     m_mapEnumToText;
      //string_map_base < string_map_base < ::i64 > >                                     m_mapTextToEnum;
      bool                                                                    m_bAttemptedToInitializeMatter;

      ::string_map_base < ::pointer < ::component > >                         m_mapComponent;
      ::pointer<::internet::internet>                                         m_pinternet;
      ::pointer<::url::url_context>                                           m_purlcontext;

      ::pointer<class ::base64>                                               m_pbase64;

      ::pointer<class ::xml::xml>                                             m_pxml;

      ::pointer<class ::platform::node>                                       m_pnode;
      ::pointer<geometry::geometry>                                           m_pgeometry;


      ::pointer<::text::table>                                                m_ptexttable;


      //enum_trace_level                                                      m_etracelevel;
      class ::time                                                            m_timeMainStart;
      //class ::time                                                          m_timeAfterApplicationFirstRequest;
      bool                                                                    m_bIsReadyForUserInteraction;


      ::pointer<class ::directory_system>                                     m_pdirectorysystem;
      ::pointer<class ::file_system>                                          m_pfilesystem;
      ::pointer<class ::path_system>                                          m_ppathsystem;
      ::critical_section                                                      m_mutexFileSystemComponents;
      bool                                                                    m_bFileSystemComponentsInitializing = false;
      bool                                                                    m_bFileSystemComponentsInitialized = false;
      bool                                                                    m_bDirectorySystemInitialized = false;

      //::pointer<::directory_system>                                         m_pdirectorysystem;
      //::pointer<::file_system>                                              m_pfilesystem;


      ::pointer < ::parallelization::mutex >                                                   m_pmutexMatter;

         //::pointer < ::windowing::windowing_base > m_pwindowingbase;
//#if defined(WITH_X11) || defined(WITH_XCB)
  //    ::particle_pointer                                 m_pmutexXlib;
//#endif
      ::pointer < ::factory::factory_item_interface >      m_pfactoryitemCompressZlib;
      ::pointer < ::factory::factory_item_interface >      m_pfactoryitemUncompressZlib;
      ::pointer < ::compress >                             m_pcompressZlibCrc32;


   };


      class CLASS_DECL_ACME acme_system_layer
   {
   public:


      virtual ::particle * matter_mutex();

      virtual class ::time * file_listing_cache_time();

      //void on_set_platform() override;

      virtual ::task_message_queue * task_message_queue();

      virtual ::thread_storage * thread_storage(const ::task_index & taskindex);
      virtual ::thread_storage * _thread_storage_unlocked(const ::task_index & taskindex);


      //void on_initialize_particle() override;


      virtual void process_machine_event_data(machine_event_data * pdata);



      virtual void do_operating_ambient_factory();

      virtual void do_graphics_factory();

      virtual void do_windowing_factory();


      void initialize_layer();

      virtual enum_trace_level get_trace_level();
      //void os_construct();

      virtual void defer_initialize_matter();
      virtual void initialize_matter();

//
// #ifdef _DEBUG
//
//
//       ::i64 increment_reference_count() override;
//
//
//       ::i64 decrement_reference_count() override;
//
//
// #endif

      virtual ::mathematics::mathematics * mathematics();

      virtual ::image::imaging * imaging();

      // #if defined(WITH_X11) || defined(WITH_XCB)
      //       virtual ::particle * x11_synchronization();
      // #endif

      virtual ::networking::networking * networking();

      virtual ::platform::node * node();

      virtual class ::base64 * base64();

      virtual ::xml::xml * xml();

      virtual ::file_system * file_system();

      virtual ::directory_system * directory_system();

      virtual ::path_system * path_system();

      virtual ::platform::system_factory * system_factory();

      virtual ::xml::xml * _xml();

      virtual geometry::geometry * geometry();

      virtual ::datetime::datetime * datetime();

      virtual ::text::table * texttable();

      virtual ::internet::internet * internet();
      virtual ::url::url_context * url();

      virtual::particle * ui_destroyed_synchronization();

      virtual ::nano::nano * nano();

      virtual ::micro::user * micro_user();
      virtual ::acme::windowing::windowing * acme_windowing();
      virtual ::windowing::windowing * windowing();

      virtual ::platform::subsystem * MainSubsystem();
//         virtual ::subsystem::resource_loader* resource_loader();
      virtual ::platform::profile_logger * profile_logger();

      virtual ::component * component(const ::scoped_string & scopedstrComponent);
      virtual ::string component_path(const ::scoped_string & scopedstrComponent);

      virtual void defer_innate_ui();

      virtual ::innate_ui::innate_ui * innate_ui();

      //virtual nano::nano * nano()

      virtual class ::manager_room * manager_room();

      virtual ::crypto::crypto * crypto();

     //virtual ::acme::acme * acme() const ;

     virtual::prototype::prototype * prototype();

      virtual ::draw2d::draw2d * draw2d();
      virtual ::write_text::write_text * write_text();
         virtual ::accessibility::accessibility * accessibility();


      //virtual ::windowing::windowing_base * windowing_base();

      virtual string get_system_platform();
      virtual string get_system_configuration();





      virtual void defer_audio();

      virtual bool has_audio();

      virtual void init1();

      virtual void init2();

      //void set_current_handles() override;

      virtual void on_system_termination();


      virtual void erase_from_any_hook(::matter * pmatter);


      virtual void create_os_node(::platform::application * papplication);

      virtual string os_get_user_theme();


      // template < typename BASE_TYPE >
      // ::pointer<BASE_TYPE> create(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
      // {
      //
      //    auto & pfactory = this->factory(strComponent, strImplementation);
      //
      //    if (!pfactory)
      //    {
      //
      //       throw ::exception(error_resource);
      //
      //    }
      //
      //    auto p = pfactory->__call__create< BASE_TYPE >(this);
      //
      //    if (!p)
      //    {
      //
      //       return p;
      //
      //    }
      //
      //    return p;
      //
      // }


      virtual ::u32 crc32(::u32 uCrc, const ::block & block);

      //virtual void prepare_application();

      virtual void create_session(::collection::index iEdge = 0);

      virtual ::pointer<::platform::session>on_create_session(::collection::index iEdge);

      virtual ::platform::session * session(::collection::index iEdge = 0);


      virtual void add_session(::collection::index iEdge, ::platform::session * psession);
      virtual void on_add_session(::platform::session * psession);
      virtual void erase_session(::collection::index iEdge);


      //void on_request(::request * prequest) override;


      void process_exit_status(::particle * pparticle, const ::e_status & estatus);


      virtual ::platform::application * get_main_app();


      virtual ::factory::factory * folder_factory();


      //using main::system_construct;


      virtual void system_construct(::platform::application * pacmeapplicationStartup);

#ifdef WINDOWS_DESKTOP

      void system_construct(hinstance hinstanceThis, hinstance hPrevInstance, char_pointer pCmdLine, ::i32 nCmdShow);

#elif defined(UNIVERSAL_WINDOWS)

      void system_construct(const ::string_array_base & stra);

      //#else

         //void system_construct(const ::scoped_string & scopedstrCommandLine, const ::e_display& edisplay = ::e_display_none);

#endif

      virtual void speak(const ::scoped_string & scopedstr, const ::scoped_string & scopedstrLang = "en-us", enum_gender egender = e_gender_none);


      virtual ::factory::factory * node_factory();


      virtual void inline_init();
      virtual void inline_term();


      virtual void process_init();


      //virtual void call_init_system();


      virtual void init_system();

      //virtual void on_system_termination();


      virtual void on_start_system();


      //virtual ::request * application_start_file_open_request();


      //virtual void defer_start_system();


      //virtual void post_application_start();
      //virtual void defer_post_application_start_file_open_request();
      //virtual void post_application_started();


      virtual void canonical_system_main();

      virtual void system_main();


      //void on_pre_run_task() override;


      virtual void on_branch_system_from_main_thread_startup(::task_handler * ptaskhandler);


      //void main() override;


      virtual ::pointer<::platform::application> new_app(const ::scoped_string & scopedstrAppId);


      //virtual void end();


      virtual void on_system_end();


      virtual void report_system_instance();

      //using ::manager::on_subject;
      //virtual void on_subject(::topic * ptopic) override;

      virtual class ::time get_update_poll_time(const ::atom & atom);


      virtual ::acme::library * on_get_library(const ::scoped_string & scopedstrLibrary);




      //virtual ::pointer<::acme::library> & library(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation);


      virtual void open_internet_link_in_browser(const ::scoped_string & strUrl, const ::scoped_string & scopedstrBrowser, const ::scoped_string & scopedstrProfile = {}, const ::scoped_string & scopedstrTarget = {});
      virtual void open_internet_link(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrProfile = {}, const ::scoped_string & scopedstrTarget = {});
      //virtual void open_url(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrProfile, const ::scoped_string & scopedstrTarget);


      //void __tracea(enum_trace_level elevel, const ::scoped_string & scopedstrFunction, const ::scoped_string & scopedstrFile, ::i32 iLine, const ::scoped_string & scopedstr) const override;


      //virtual void main_user_async(const ::procedure & procedure, ::enum_priority epriority = e_priority_normal);

      //virtual void main_user_sync(const ::procedure & procedure, const class time & time = one_minute(), enum_priority epriority = e_priority_normal);




      //void init_task() override;
      //void term_task() override;


      virtual string __get_text(const ::scoped_string & scopedstr);

#ifdef LINUX

      //!!!      virtual void deferx_initializex_x11();

#endif


   //pointer< ::extended::sequence < ::conversation > > message_box(::user::interaction * puserinteraction, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok) override;


   //virtual void on_initialize_window_object();
   //virtual void _on_initialize_window_object();

//
//   template < typename ENUM >
//   inline void set_enum_text(ENUM e, const ::scoped_string & scopedstr)
//   {
//
//      critical_section_lock synchronouslock(&m_csEnumText);
//
//      m_mapEnumToText[::type<e>().name()][(::i64)e] = psz;
//
//      m_mapTextToEnum[::type<e>().name()][psz] = (::i64)e;
//
//   }

//
//   template < typename ENUM >
//   inline string enum_text(ENUM e)
//   {
//
//      critical_section_lock synchronouslock(&m_csEnumText);
//
//      return m_mapEnumToText[::type<e>().name()][(::i64)e];
//
//   }

//
//   template < class ENUM >
//   inline ENUM text_enum(ENUM& e, const ::scoped_string & scopedstr, ENUM eDefault = (ENUM)0)
//   {
//
//      critical_section_lock lock(&m_csEnumText);
//
//      ::i64 iValue;
//
//      if (m_mapTextToEnum[::type<e>().name()].find(scopedstr, iValue))
//      {
//
//         e = (ENUM)iValue;
//
//      }
//      else
//      {
//
//         e = eDefault;
//
//      }
//
//      return e;
//
//   }
//
//
//   template < class ENUM, ENUM edefault = 0>
//   inline base_enum < ENUM, edefault >& text_enum(base_enum < ENUM, edefault >& b, const ::scoped_string & scopedstr, ENUM eDefault = edefault)
//   {
//
//      return b = text_enum(b.m_evalue, psz, eDefault);
//
//   }

//
//   template < class ENUM, ENUM edefault = 0>
//   inline string enum_text(const base_enum < ENUM, edefault >& b)
//   {
//
//      return enum_text(b.m_evalue, (::i64)(ENUM)b);
//
//   }


      ::task_group * task_group(::enum_priority epriority = ::e_priority_none);

      ::task_tool * task_tool(::enum_task_tool etool);



      static inline ::atom atom(const ::std::type_info & info);
      static inline ::atom atom(const ::scoped_string & scopedstr);
      static inline ::atom atom(const ::string & str);
      static inline ::atom atom(::i64 i);
      //static inline ::atom_space & atom();
      inline ::atom atom(const ::payload & payload);
      inline ::atom atom(const property & prop);

      virtual void check_exit();

      virtual ::regular_expression_pointer create_regular_expression(const ::scoped_string & scopedstrStyle, const ::scoped_string & scopedstr);
      //virtual ::pointer<::regular_expression::context> create_regular_expression_context(const ::scoped_string & scopedstrStyle, ::i32 iCount);
      virtual ::pointer<::regular_expression::context> get_regular_expression_context(const ::scoped_string & scopedstrStyle);

      virtual ::regular_expression_pointer compile_pcre(const ::scoped_string & scopedstr);
      virtual ::pointer<::regular_expression::context> get_pcre_context();
      //virtual ::i32 system::pcre_add_tokens(string_array_base& stra, const ::scoped_string & scopedstrTopic, const ::scoped_string & scopedstrRegexp, ::i32 nCount)

      virtual void get_public_internet_domain_extension_list(string_array_base & stra);
      virtual ::string fetch_public_internet_domain_extension_list_text();

      virtual ::lresult system_id_topic(::i32 iId, ::i64 llWparam, ::i64 llLparam);

      //void handle(::topic * ptopic, ::handler_context * phandlercontext) override;

      //virtual void add_handler(::particle * pmatter);

      // virtual void signal_add_handler(::matter * pmatter, const ::atom & atomSignal);
      //
      // virtual void add_signal_handler(const ::signal_handler & signalhandler, const ::atom & atomSignal);
      //
      // virtual void signal_erase_handler(::matter * pmatter);
      //
      // virtual void erase_signal_handler(::signal_handler::base * pbase);

      //virtual void erase_signal_handlers(::particle * ppparticle);

      virtual void node_will_finish_launching();
      
      virtual void node_did_finish_launching();

      virtual void on_open_untitled_file();

      virtual void on_open_file(const ::scoped_string & scopedstrFile);

      //template < typename BASE_TYPE >
      //::pointer<BASE_TYPE> create(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
      //{

      //   auto plibrary = ([a-z0-9_]+)_factory(scopedstrComponent, pszImplementation);

      //   if (!plibrary)
      //   {

      //      return error_not_found;

      //   }

      //   auto p = plibrary->create<BASE_TYPE>();

      //   if (!p)
      //   {

      //      return error_not_found;

      //   }

      //   return p;

      //}


      ::pointer < ::compress>    _new_compress(const ::scoped_string & scopedstrImplementation);
      ::pointer < ::uncompress>  _new_uncompress(const ::scoped_string & scopedstrImplementation);

      ::pointer < ::compress>    new_zlib_compress();
      ::pointer < ::uncompress>  new_zlib_uncompress();

      virtual void _compress(const ::payload & payloadTarget, const ::payload & payloadSource, const ::scoped_string & scopedstrImplementation);
      virtual void _uncompress(const ::payload & payloadTarget, const ::payload & payloadSource, const ::scoped_string & scopedstrImplementation, transfer_progress_function transferprogressfunction = {});

      virtual void zlib_compress(const ::payload & payloadTarget, const ::payload & payloadSource);
      virtual void zlib_uncompress(const ::payload & payloadTarget, const ::payload & payloadSource, transfer_progress_function transferprogressfunction = {});

      virtual bool fast_is_decompressable_folder(const ::file::path & path);

      //virtual void windowing_send(const ::procedure & procedure);
      //virtual void windowing_post(const ::procedure & procedure);


      //bool _handle_call(::payload & payload, const ::scoped_string & scopedstrObject, const ::scoped_string & scopedstrMember, ::property_set & propertyset) override;



      virtual string get_latest_deployment_number(const ::scoped_string & scopedstrBranch);


      //void destroy() override;





      //CLASS_DECL_ACME ::acme::library * lib(const ::scoped_string & scopedstr);



      //::file::path library_file_name(const ::scoped_string & scopedstr);


      //template < typename ENTRY >
      //ENTRY* library_call(const ::scoped_string & scopedstrLibrary, const ::scoped_string & scopedstrEntry)
      //{

      //   return lib(scopedstrLibrary)->get<decltype(&ENTRY)>(scopedstrEntry));

      //}

//#define LIBCALL(library, entry)  (system()->lib(#library)->get<decltype(&entry)>(#entry))


      virtual ::string implementation_name(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation);
      virtual ::string library_name(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation);


      //class ::crypto::crypto * crypto();


      virtual ::file::path local_get_matter_cache_path();
      virtual ::file::path local_get_matter_cache_path(const ::scoped_string & scopedstrMatter);
      virtual ::file::path local_get_matter_path();
      virtual ::file::path local_get_matter_path(const ::scoped_string & scopedstrMatter);

      virtual void install_progress_add_up(::i32 iAddUp = 1);


      virtual ::string get_application_server_name();


      virtual ::color::color background_color() const;

      virtual ::f64 luminance() const;

      virtual void set_background_color(const ::color::color & color);


      virtual bool dark_mode() const;
      virtual class ::time dark_mode_time() const;
      virtual void set_dark_mode_time(const class ::time & time);
      virtual void on_application_dark_mode_change();

      //      virtual ::i32 get_simple_ui_darkness();

      //      virtual void set_simple_ui_darkness(::i32 iWeatherDarkness);

      virtual void set_dark_mode(bool bDark);

      virtual ::color::color get_simple_ui_color(const ::e_element & eelement, const ::user::e_state & estate = ::user::e_state_none);

      virtual ::color::color get_default_color(::color::color color);


      // #if defined(WITH_X11)
      //       virtual void x11_sync(const ::procedure & procedure);
      //       virtual void x11_async(const ::procedure & procedure);
      // #endif

      virtual bool defer_component_factory(const ::scoped_string & scopedstrComponent);
      virtual bool _defer_component_factory(const ::scoped_string & scopedstrComponent);

      //::pointer < ::message_box_payload > & realize(::pointer < ::message_box_payload > & pmessagebox);

      //::pointer < ::message_box_payload > message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, const ::scoped_string & scopedstrDetails = nullptr, ::nano::graphics::icon * picon = nullptr);

      //::pointer < ::message_box_payload > exception_message_box(const ::exception & exception, const ::scoped_string & scopedstrMessage = nullptr, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, const ::scoped_string & scopedstrDetails = nullptr, ::nano::graphics::icon * picon = nullptr);

      //::pointer < ::message_box_payload > message_console(const ::scoped_string & scopedstrMessage = nullptr, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, const ::scoped_string & scopedstrDetails = nullptr, ::nano::graphics::icon * picon = nullptr);

      //::pointer < ::message_box_payload > exception_message_console(const ::exception & exception, const ::scoped_string & scopedstrMessage = nullptr, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, const ::scoped_string & scopedstrDetails = nullptr, ::nano::graphics::icon * picon = nullptr);


   };



} // namespace platform



