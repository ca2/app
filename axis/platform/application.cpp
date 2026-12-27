#include "platform.h"
#include "application.h"
#include "geo.h"
#include "session.h"
#include "system.h"
////#include "acme/exception/exception.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "apex/user/user/language_map.h"
#include "apex/networking/application/application.h"
#include "axis/database/simpledb/server.h"
#include "axis/user/user/combo_box.h"
#include "aura/user/user/button.h"
#include "aura/user/user/still.h"
#include "aura/user/user/check_box.h"


namespace axis
{


   //void initialize()
   //{

   //   factory()->add_factory_item< ::axis::system, ::platform::system>();

   //}


   application::application()
   {


      //::axis::initialize();

      ///m_paxisapplication = this;
      m_bInitializeDataCentral = true;

   }


   application::~application()
   {

   }


   void application::on_set_platform()
   {

      ::aura::application::on_set_platform();

      factory()->add_factory_item< ::axis::system, ::platform::system>();



   }


   void application::initialize(::particle * pparticle)
   {
      information() << "startup: axis::application::initialize: enter";


      information() << "startup: axis::application::initialize: before ::aura::application::initialize(pparticle)";
      ::aura::application::initialize(pparticle);
      information() << "startup: axis::application::initialize: after ::aura::application::initialize(pparticle)";

      information() << "startup: axis::application::initialize: leave";

   }


   ::pointer < ::geo::geo > application::create_geo()
   {

      return create_newø < ::geo::geo >();;

   }


//   void application::assert_ok() const
//   {
//
//      thread::assert_ok();
//
//   }
//
//
//   void application::dump(dump_context & dumpcontext) const
//   {
//
//      thread::dump(dumpcontext);
//
////#ifdef WINDOWS
////
////      dumpcontext << "m_hinstance = " << (void *)m_hinstance;
////
////#endif
//
//      ////dumpcontext << "\nm_strCmdLine = " << m_strCmdLine;
//      ////dumpcontext << "\nm_nCmdShow = " << m_nCmdShow;
//      //dumpcontext << "\nm_bHelpMode = " << m_strAppName;
//
//      //dumpcontext << "\n";
//
//   }


   string application::__get_text(const ::scoped_string & scopedstr)
   {

      if (!m_puserlanguagemap)
      {

         return scopedstr;

      }

      return m_puserlanguagemap->__get_text(scopedstr);

   }


   //::user::style* application::get_user_style() const
   //{

   //   if (m_psession)
   //   {

   //      return m_psession->user()->get_user_style();

   //   }

   //   return nullptr;

   //}


   //string application::dialog_box(const ::scoped_string & scopedstrMatter, ::property_set & propertyset)
   //{

   //   throw_todo();

   //   return "";

   //}


   //bool application::app_data_set(const ::atom & atom, stream & os)
   //{

   //   return false;

   //}


   //bool application::app_data_get(const ::atom & atom, stream & is)
   //{

   //   return false;

   //}


   bool application::app_data_set(const ::atom & atom, ::object & obj)
   {

      return false;

   }


   bool application::app_data_get(const ::atom & atom, ::object & obj)
   {

      return false;

   }


//#ifdef WINDOWS_DESKTOP
//
//
//   class open_browser_enum
//   {
//   public:
//
//      string                           m_strWindowEnd;
//      string                           m_strTopic;
//      string                           m_strCounterTopic;
//      oswindow                         m_hwnd;
//      comparable_array < oswindow >    m_hwndaTopic;
//      comparable_array < oswindow >    m_hwndaCounterTopic;
//
//   };
//
//
//   ::i32_bool CALLBACK enum_proc(HWND hwnd, LPARAM lparam)
//   {
//
//      open_browser_enum * penum = (open_browser_enum *)lparam;
//
//      string str = ::str::get_window_text_timeout(hwnd, 1000);
//
//      if (case_insensitive_string_ends(str, penum->m_strWindowEnd))
//      {
//
//         penum->m_hwnd = hwnd;
//
//         return false;
//
//      }
//
//      return true;
//
//   }
//
//
//   ::i32_bool CALLBACK enum_proc_ff_topic(oswindow hwnd, lparam lparam)
//   {
//
//      open_browser_enum * penum = (open_browser_enum *)lparam;
//
//      string str = ::str::get_window_text_timeout(hwnd);
//
//      if (case_insensitive_string_ends(str, penum->m_strTopic))
//      {
//
//         penum->m_hwndaTopic.add(hwnd);
//
//      }
//
//      return true;
//
//   }
//
//   ::i32_bool CALLBACK enum_proc_ff_counter_topic(oswindow hwnd, lparam lparam)
//
//   {
//
//      open_browser_enum * penum = (open_browser_enum *)lparam;
//
//
//      string str = ::str::get_window_text_timeout(hwnd, 1000);
//
//      if (case_insensitive_string_ends(str, penum->m_strCounterTopic))
//      {
//
//         penum->m_hwndaCounterTopic.add(hwnd);
//
//      }
//
//      return true;
//
//   }
//
//#endif
//










   //void application::DoWaitCursor(::i32 nCode) // 0 => restore, 1=> begin, -1=> end
   //{

   //   __UNREFERENCED_PARAMETER(nCode);

   //}


//   void application::show_wait_cursor(bool bShow)
//   {
//
//      if (m_pappimpl.is_null())
//         return;
//
//      m_pappimpl->show_wait_cursor(bShow);
//
//
//   }
//
//

//   string CLASS_DECL_AXIS application::get_cred(const ::scoped_string & scopedstrRequestUrl, const ::i32_rectangle & rectangle, string & strUsername, string & strPassword, const ::scoped_string & scopedstrToken, const ::scoped_string & scopedstrTitle, bool bInteractive)
// {

//  throw ::not_implemented();

//}






//   void     application::main()
//   {
//
//      information() << "aura::application::main";
//
//      try
//      {
//
//         m_bReady = true;
//
//         m_estatus = on_run();
//
////         if(m_iErrorCode != 0)
////         {
////
////            dappy(::platform::type(this).name() + " : on_run failure : " + as_string(m_iErrorCode));
////
////            informationf("application::main on_run termination failure\n");
////
////         }
//
//      }
//      catch (const ::exception & e)
//      {
//
//         if (!handle_exception(e))
//         {
//
//
//         }
//
//      }
//      catch (...)
//      {
//
//         //dappy(::platform::type(this).name() + " : on_run general exception");
//
//      }
//
//      return m_estatus;
//
//   }
//

   void application::init_instance()
   {

      //auto estatus =
      ::aura::application::init_instance();

      //if (!estatus)
      //{

      //   return estatus;

      //}



         //string str;
         //// if system locale has changed (compared to last recorded one by aura)
         //// use the system locale
         //if (datastream()->get({ "system_locale", true }, str))
         //{

         //   if (str.has_character())
         //   {

         //      if (str != get_locale())
         //      {

         //         try
         //         {

         //            datastream()->set({ "system_locale", true }, get_locale());

         //            datastream()->set({ "locale", true }, get_locale());

         //         }
         //         catch (...)
         //         {

         //         }

         //      }

         //   }

         //}
         //else
         //{

         //   datastream()->set({ "system_locale", true }, get_locale());

         //}

         //if (payload("locale").get_count() > 0)
         //{

         //   str = payload("locale").stra()[0];

         //   datastream()->set({ "system_locale", true }, str);

         //   datastream()->set({ "locale", true }, str);

         //   set_locale(str, ::e_source_database);

         //}
         //else if (payload("lang").get_count() > 0)
         //{

         //   str = payload("lang").stra()[0];

         //   datastream()->set({ "system_locale", true }, str);

         //   datastream()->set({ "locale", true }, str);

         //   set_locale(str, ::e_source_database);

         //}
         //else if (datastream()->get({ "locale", true }, str))
         //{

         //   if (str.has_character())
         //   {

         //      set_locale(str, ::e_source_database);

         //   }

         //}
         //// if system schema has changed (compared to last recorded one by aura)
         //// use the system schema
         //if (datastream()->get({ "system_schema", true }, str))
         //{

         //   if (str.has_character())
         //   {

         //      if (str != get_schema())
         //      {

         //         try
         //         {

         //            datastream()->set({ "system_schema", true }, get_schema());

         //            datastream()->set({ "schema", true }, get_schema());

         //         }
         //         catch (...)
         //         {

         //         }

         //      }

         //   }

         //}
         //else
         //{

         //   datastream()->set({ "system_schema", true }, get_schema());

         //}

         //if (payload("schema").get_count() > 0)
         //{

         //   str = payload("schema").stra()[0];

         //   datastream()->set({ "system_schema", true }, str);

         //   datastream()->set({ "schema", true }, str);

         //   set_schema(str, ::e_source_database);

         //}
         //else if (datastream()->get({ "schema", true }, str))
         //{

         //   if (str.has_character())
         //   {

         //      set_schema(str, ::e_source_database);

         //   }

         //}

         ////data_pulse_change({ "ca2.savings", true }, nullptr);

         //auto psystem = system();

         //psystem->appa_load_string_table();

         ////// if system locale has changed (compared to last recorded one by aura)
         ////// use the system locale
         ////if (datastream()->get({ "system_locale", true }, str))
         ////{

         ////   if (str.has_character())
         ////   {

         ////      if (str != get_locale())
         ////      {

         ////         try
         ////         {

         ////            datastream()->set({ "system_locale", true }, get_locale());

         ////            datastream()->set({ "locale", true }, get_locale());

         ////         }
         ////         catch (...)
         ////         {

         ////         }

         ////      }

         ////   }

         ////}
         ////else
         ////{

         ////   datastream()->set({ "system_locale", true }, get_locale());

         ////}

         ////if (payload("locale").get_count() > 0)
         ////{

         ////   str = payload("locale").stra()[0];

         ////   datastream()->set({ "system_locale", true }, str);

         ////   datastream()->set({ "locale", true }, str);

         ////   set_locale(str, ::e_source_database);

         ////}
         ////else if (payload("lang").get_count() > 0)
         ////{

         ////   str = payload("lang").stra()[0];

         ////   datastream()->set({ "system_locale", true }, str);

         ////   datastream()->set({ "locale", true }, str);

         ////   set_locale(str, ::e_source_database);

         ////}
         ////else if (datastream()->get({ "locale", true }, str))
         ////{

         ////   if (str.has_character())
         ////   {

         ////      set_locale(str, ::e_source_database);

         ////   }

         ////}
         ////// if system schema has changed (compared to last recorded one by aura)
         ////// use the system schema
         ////if (datastream()->get({ "system_schema", true }, str))
         ////{

         ////   if (str.has_character())
         ////   {

         ////      if (str != get_schema())
         ////      {

         ////         try
         ////         {

         ////            datastream()->set({ "system_schema", true }, get_schema());

         ////            datastream()->set({ "schema", true }, get_schema());

         ////         }
         ////         catch (...)
         ////         {

         ////         }

         ////      }

         ////   }

         ////}
         ////else
         ////{

         ////   datastream()->set({ "system_schema", true }, get_schema());

         ////}

         ////if (payload("schema").get_count() > 0)
         ////{

         ////   str = payload("schema").stra()[0];

         ////   datastream()->set({ "system_schema", true }, str);

         ////   datastream()->set({ "schema", true }, str);

         ////   set_schema(str, ::e_source_database);

         ////}
         ////else if (datastream()->get({ "schema", true }, str))
         ////{

         ////   if (str.has_character())
         ////   {

         ////      set_schema(str, ::e_source_database);

         ////   }

         ////}

         ////// data_pulse_change({ "ca2.savings", true }, nullptr);

         ////psystem->appa_load_string_table();

      //return true;

   }


   //void application::application_pre_run()
   //{

   //   //auto estatus = 
   //   
   //   ::aura::application::application_pre_run();

   //   //if (!estatus)
   //   //{

   //   //   return estatus;

   //   //}

   //   //return estatus;

   //}


   //bool application::InitApplication()
   //{

   //   auto bOk = ::aura::application::InitApplication();

   //   if (!bOk)
   //   {

   //      return false;

   //   }

   //   return true;

   //}



   //void application::os_native_bergedge_start()
   //{

   //   return ::aura::application::os_native_bergedge_start();

   //}


   void     application::run()
   {

      return ::aura::application::run();

   }














   void application::process_init()
   {
      information() << "startup: axis::application::process_init: enter";


      information() << "startup: axis::application::process_init: before ::aura::application::process_init()";
      ::aura::application::process_init();
      information() << "startup: axis::application::process_init: after ::aura::application::process_init()";

      information() << "axis::application::process_init";

      information() << "startup: axis::application::process_init: before factory()->add_factory_item < ::database::field_array >()";
      factory()->add_factory_item < ::database::field_array >();
      information() << "startup: axis::application::process_init: after factory()->add_factory_item < ::database::field_array >()";
      information() << "startup: axis::application::process_init: before factory()->add_factory_item < ::database::row >()";
      factory()->add_factory_item < ::database::row >();
      information() << "startup: axis::application::process_init: after factory()->add_factory_item < ::database::row >()";
      information() << "startup: axis::application::process_init: before factory()->add_factory_item < ::database::row_array >()";
      factory()->add_factory_item < ::database::row_array >();
      information() << "startup: axis::application::process_init: after factory()->add_factory_item < ::database::row_array >()";

      information() << "axis::application::process_init";

      if (m_psimpledb.is_null())
      {

         information() << "startup: axis::application::process_init: before construct_newø(m_psimpledb)";
         construct_newø(m_psimpledb);
         information() << "startup: axis::application::process_init: after construct_newø(m_psimpledb)";

      }

      //information() << "success";

      information() << "startup: axis::application::process_init: leave";

   }


   void application::process_term()
   {

      m_psimpledb.defer_destroy_and_release();

      ::aura::application::process_term();

      try
      {

         release_exclusive();

      }
      catch(...)
      {

      }

      try
      {

         if (!is_session() && !is_system())
         {

            auto psystem = system();

            if (psystem != nullptr)
            {

               psystem->check_exit();

            }

         }

      }
      catch(...)
      {

      }

      try
      {

         m_stringtable.erase_all();

         m_stringtableStd.erase_all();

      }
      catch(...)
      {

      }

      /// commented out the code below
      /// reasoning: better leave to the session the responsability
      /// to do those checks/actions.
//      if (!is_session() && !is_system())
//      {
//
//         try
//         {
//
//            if (psession->appptra().get_count() <= 1)
//            {
//
//               if (psystem->thread::get_os_data() != nullptr)
//               {
//
//                  ::parallelization::finish(System);
//
//               }
//
//            }
//
//         }
//         catch (...)
//         {
//
//         }
//
//      }

   }


//   void application::init_application()
//   {
//
//      //if (m_bAuraInitializeInstance)
//      //{
//
//      //   return m_bAuraInitializeInstanceResult;
//
//      //}
//
//      information() << "aura::application::init_application";
//
//      //m_bAuraInitializeInstance = true;
//
//      //m_bAuraInitializeInstanceResult = false;
//
//      m_timeHeartBeat.Now();
//
//      if (!init1())
//      {
//
//         //dappy(::platform::type(this).name() + " : init1 failure : " + as_string(m_iErrorCode));
//
//         return false;
//
//      }
//
//      psystem->install_progress_add_up(); // 2
//
//      //xxdebug_box("init1 ok", "init1 ok", ::user::e_message_box_icon_information);
//
//      m_timeHeartBeat.Now();
//
//      if (!init2())
//      {
//
//         //dappy(::platform::type(this).name() + " : init2 failure : " + as_string(m_iErrorCode));
//
//         return false;
//
//      }
//
//      psystem->install_progress_add_up(); // 3
//
//      //xxdebug_box("init2 ok", "init2 ok", ::user::e_message_box_icon_information);
//
//      m_timeHeartBeat.Now();
//
//      if (!init3())
//      {
//
//         //dappy(::platform::type(this).name() + " : init3 failure : " + as_string(m_iErrorCode));
//
//         return false;
//
//      }
//
//      psystem->install_progress_add_up(); // 4
//
//      //xxdebug_box("init3 ok", "init3 ok", ::user::e_message_box_icon_information);
//
//      m_timeHeartBeat.Now();
//
//      //dappy(::platform::type(this).name() + " : init3 ok : " + as_string(m_iErrorCode));
//
//      try
//      {
//
//         if (!init())
//         {
//
//            //dappy(::platform::type(this).name() + " : initialize failure : " + as_string(m_iErrorCode));
//
//            return false;
//
//         }
//
//      }
//      catch (const ::scoped_string & scopedstr)
//      {
//
//         if (!strcmp(scopedstr, "You have not logged in! Exiting!"))
//         {
//
//            return false;
//
//         }
//
//         return false;
//
//      }
//
//      psystem->install_progress_add_up(); // 5
//
////      m_bAuraInitializeInstanceResult = true;
//
//      return true;
//
//   }



   void application::init1()
   {
      information() << "startup: axis::application::init1: enter";


      information() << "startup: axis::application::init1: before ::aura::application::init1()";
      ::aura::application::init1();
      information() << "startup: axis::application::init1: after ::aura::application::init1()";

      ::file::path pathDatabase;
      const char * pszStage = "resolving application database path";

      information() << "startup: axis::application::init1: app=" << m_strAppId
         << ", initialize data central=" << (bool) m_bInitializeDataCentral;

      try
      {

         if (m_bInitializeDataCentral)
         {

            if (m_strDatabaseAppId.is_empty())
            {

               m_strDatabaseAppId = m_strAppId;

            }

            // auto pcontext = get_context();

            auto pplatformapplication = platform_application();

            information() << "startup: axis::application::init1: before ::file::path pathFolder = directory()->appdata(m_strDatabaseAppId)";
            ::file::path pathFolder = pplatformapplication->appdata() /m_strDatabaseAppId;
            information() << "startup: axis::application::init1: after ::file::path pathFolder = directory()->appdata(m_strDatabaseAppId)";

            if (is_system())
            {

               pathDatabase = pathFolder / "system.sqlite";

            }
            else if (is_session())
            {

               pathDatabase = pathFolder / "session.sqlite";

            }
            else
            {

               pathDatabase = pathFolder / "app.sqlite";

            }

            information() << "axis::application::init1: initializing database for " << m_strAppId << " at " << pathDatabase;

            pszStage = "initializing simpledb server (database_sqlite3)";

            if (!m_psimpledb)
            {

               throw ::exception(error_wrong_state, "simpledb server was not constructed during process_init");

            }

            information() << "startup: axis::application::init1: before m_psimpledb->initialize_simpledb_server(this, pathDatabase)";
            m_psimpledb->initialize_simpledb_server(this, pathDatabase);
            information() << "startup: axis::application::init1: after m_psimpledb->initialize_simpledb_server(this, pathDatabase)";

            pszStage = "creating and registering database client stream";

            information() << "startup: axis::application::init1: before initialize_data_client(m_psimpledb)";
            initialize_data_client(m_psimpledb);
            information() << "startup: axis::application::init1: after initialize_data_client(m_psimpledb)";

            information() << "axis::application::init1: database client stream ready for " << m_strAppId;

         }

      }
      catch (const ::exception & e)
      {

         information() << "axis::application::init1: " << pszStage << " failed for " << m_strAppId
            << " at " << pathDatabase << ": " << e.get_message() << " " << e.m_strDetails;

         throw;

      }
      catch (...)
      {

         information() << "axis::application::init1: " << pszStage << " failed for " << m_strAppId
            << " at " << pathDatabase << " (unknown exception)";

         throw;

      }

      information() << "startup: axis::application::init1: leave";

   }


   void application::term1()
   {

      ::aura::application::term1();

      ////try
      ////{

      ////   impl_term1();

      ////}
      ////catch (...)
      ////{

      ////}

      //try
      //{

      //   ca_term1();

      //}
      //catch(...)
      //{

      //}

   }


   void application::init2()
   {

      ::aura::application::init2();

      //if (!impl_init2())
      //{

      //   return false;

      //}

      //if (!ca_init2())
      //{

      //   return false;

      //}



      //return true;

   }


   void application::term2()
   {

      ::aura::application::term2();
      ////try
      ////{

      ////   impl_term2();

      ////}
      ////catch (...)
      ////{

      ////}

      //try
      //{

      //   ca_term2();

      //}
      //catch(...)
      //{

      //}

   }

   void application::init3()
   {

      //string strFolder = m_strAppName;

      //strFolder.replace_with("_", ".");
      //strFolder.replace_with("-", "::");
      //strFolder.replace_with("_", ":");

      //m_strRelativeFolder = strFolder;

      aura::application::init3();

      //if (!impl_init3())
      //{

      //   return false;

      //}

      //if (!ca_init3())
      //{

      //   return false;

      //}

      //return true;

   }


   void application::term3()
   {

      ::aura::application::term3();

      ////try
      ////{

      ////   impl_term3();

      ////}
      ////catch (...)
      ////{

      ////}

      //try
      //{

      //   ca_term3();

      //}
      //catch(...)
      //{

      //}

   }



   void application::term_application()
   {

      ::aura::application::term_application();

      //try
      //{

      //   m_spobjectUserFs.release();

      //}
      //catch (...)
      //{


      //}

      //m_puserfs = nullptr;

      //__release(m_pexperience);

      //try
      //{

      //   ::aura::application::term_application();

      //}
      //catch (...)
      //{

      //}

      ///release_exclusive();

      //::application_message signal(::application_message_term_instance);

      //try
      //{

      //   route_message(&signal);

      //}
      //catch (...)
      //{

      //}

      try
      {

         try
         {

            term();

         }
         catch(...)
         {


         }

         try
         {

            term3();

         }
         catch(...)
         {


         }

         try
         {

            term2();

         }
         catch(...)
         {


         }

         try
         {

            term1();

         }
         catch(...)
         {


         }


      }
      catch (...)
      {

      }

      if (m_psimpledb.is_set())
      {

         try
         {

            m_psimpledb->destroy();

         }
         catch (...)
         {

            //m_result.add(error_failed);

         }

      }

      m_psimpledb.release();

   }


   bool application::Ex2OnAppInstall()
   {

      return true;

   }


   bool application::Ex2OnAppUninstall()
   {

      return true;

   }



   //string application::http_get_locale_schema(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrLocale, const ::scoped_string & scopedstrSchema)
   //{

   //   throw ::interface_only();

   //   return "";

   //}





   //void application::set_locale(const ::scoped_string & scopedstr, const ::action_context & context)

   //{

   //   string strLocale(pcsz);


   //   strLocale.trim();

   //   m_strLocale = strLocale;

   //   on_set_locale(m_strLocale, context);

   //}


   //void application::set_schema(const ::scoped_string & scopedstr, const ::action_context & context)

   //{

   //   string strSchema(pcsz);


   //   strSchema.trim();

   //   m_strSchema = strSchema;

   //   on_set_schema(m_strSchema, context);

   //}


   //void application::on_set_locale(const ::scoped_string & scopedstr, const ::action_context & context)

   //{
   //   __UNREFERENCED_PARAMETER(context);
   //   __UNREFERENCED_PARAMETER(pcsz);

   //   //psystem->appa_load_string_table();
   //}


   //void application::on_set_schema(const ::scoped_string & scopedstr, const ::action_context & context)

   //{
   //   __UNREFERENCED_PARAMETER(context);
   //   __UNREFERENCED_PARAMETER(pcsz);

   //   //psystem->appa_load_string_table();
   //}





   void application::interactive_credentials(::account::credentials * pcredentials)
   {

      auto psession = session();

      psession->interactive_credentials(pcredentials);

   }


   ::account::user * application::get_user(::file::path pathUrl, bool bFetch, bool bInteractive)
   {

      auto psession = session();

      if(::is_null(psession))
      {

         return nullptr;

      }

      return psession->get_user(pathUrl, bFetch, bInteractive);

   }


   ::account::user * application::interactive_get_user(::file::path pathUrl)
   {

      return get_user(pathUrl, true, true);

   }


   ::account::user * application::noninteractive_get_user(::file::path pathUrl)
   {

      return get_user(pathUrl, true, false);

   }



   ::simpledb::server * application::simpledb()
   {

      return m_psimpledb;

   }


   ::database::server * application::dataserver()
   {

      return m_psimpledb;

   }




   void application::verb()
   {

      //return true;

   }


   void application::on_run()
   {

      //try
      //{

      //   ::application_message signal(::application_message_begin);

      //   route_message(&signal);

      //}
      //catch (...)
      //{

      //}

      install_message_routing(this);

      m_bReady = true;

      try
      {

         string strType = ::platform::type(this).name();

         //if(::is_set(system()))
         //{

         //   system()->add_reference(this);

         //}

         //if(::is_set(m_psession))
         //{

         //   m_psession->add_reference(this);

         //}

         //if (::is_set(m_pappParent))
         //{

         //   m_pappParent->add_reference(this);

         //}

      //resume_on_exception:

         try
         {

            run();

         }
         catch (const ::exception & e)
         {

            handle_exception(e);
//            {
//
//               goto resume_on_exception;
//
//            }

            m_estatus = e.m_estatus;

         }

      }
      catch (const ::exception &)
      {

      }


      try
      {

         thread * pthread = this;

         if (pthread != nullptr && pthread->m_phappeningReady != nullptr)
         {

            pthread->m_phappeningReady->set_happening();

         }

      }
      catch (...)
      {

         //m_result.add(error_failed);

      }

      //return m_estatus;

   }





   //void application::application_pre_run()
   //{

   //   return ::aura::application::application_pre_run();

   //}



   //bool application::InitApplication()
   //{

   //   return true;

   //}


   //bool application::do_install()
   //{


   //   if (!::aura::application::do_install())
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool application::do_uninstall()
   //{

   //   bool bOk = aura::application::do_uninstall();

   //   return bOk;

   //}


   //bool application::on_install()
   //{

   //   if (!aura::application::on_install())
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //bool application::on_uninstall()
   //{

   //   if (!aura::application::on_uninstall())
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //void application::os_native_bergedge_start()
   //{

   //   if (!::aura::application::os_native_bergedge_start())
   //   {

   //      return false;

   //   }

   //   return true;

   //}


   //void application::on_request(::request * prequest)
   //{

   //   aura::application::on_request(pcreate);

   //}


   //void     application::run()
   //{

   //   return ::aura::application::run();

   //}


   //::pointer<::aura::application>application::assert_running(const ::scoped_string & scopedstrAppId)
   //{

   //   ::pointer<::aura::application>papp;

   //   papp = psession->m_applicationa.find_running_defer_try_quit_damaged(scopedstrAppId);

   //   if(papp.is_null())
   //   {

   //      ::pointer<::create>spcreate(e_create);

   //      papp = psession->start_application(scopedstrAppId,spcreate);

   //   }

   //   return papp;

   //}


   ::string application::calculate_data_key()
   {

      //return ::database::key("app://" + m_strDatabaseAppId, is_local_data());

      return "app://" + m_strDatabaseAppId;

   }




   //void application::init1()
   //{

   //   //if (m_bAxisInitialize1)
   //   //{

   //   //   return m_bAxisInitialize1Result;

   //   //}

   //   //m_bAxisInitialize1 = true;

   //   //m_bAxisInitialize1Result = false;

   //   m_timeHeartBeat.Now();

   //   if (!::aura::application::init1())
   //   {

   //      return false;

   //   }

   //   /*     if (!system()->m_phtml->initialize())
   //        {

   //           return false;

   //        }*/



   //        //m_bAxisInitialize1Result = true;

   //   return true;

   //}


   //void application::init2()
   //{

   //   if (!::aura::application::init2())
   //      return false;

   //   return true;

   //}


   //void application::init3()
   //{

   //   if (!::aura::application::init3())
   //   {

   //      return false;

   //   }

   //   return true;

   //}
   void application::init()
   {

      //auto estatus = 
      
      ::aura::application::init();

      //if(!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }
   //void application::term_application()
   //{


   //   try
   //   {


   //      //destroy_message_queue();

   //   }
   //   catch (...)
   //   {

   //      m_result.add(error_failed);

   //   }

   //   release_exclusive();

   //   ::aura::application_message signal(::aura::application_message_term_instance);

   //   try
   //   {

   //      route_message(&signal);

   //   }
   //   catch (...)
   //   {

   //   }

   //   try
   //   {

   //      try
   //      {

   //         aura::application::term_application();

   //      }
   //      catch (...)
   //      {

   //      }

   //   }
   //   catch (...)
   //   {

   //   }

   //   if (m_psimpledb.is_set())
   //   {

   //      try
   //      {

   //         m_psimpledb->destroy();

   //      }
   //      catch (...)
   //      {

   //         m_result.add(error_failed);

   //      }

   //   }

   //   m_psimpledb.release();

   //}


   void application::term()
   {

      ::aura::application::term();

   }


   bool application::assert_user_logged_in()
   {

      //const_char_pointer pszRequestUrl = nullptr;

      string strRequestUrl;

      if (file_system()->as_string(directory_system()->userconfig() / "config\\system\\ignition_server.txt").has_character())
      {

         strRequestUrl = "https://" + file_system()->as_string(directory_system()->userconfig() / "config\\system\\ignition_server.txt") + "/api/spaignition";

         //pszRequestUrl = strRequestUrl;

      }

      if (session() == nullptr)
      {

         return false;

      }

      auto psession = session();

      if (psession->account() == nullptr)
      {

         return false;

      }

      if (interactive_get_user() == nullptr)
      {

         return false;

      }

      return true;

   }


   ::platform::type application::control_type_from_id(const ::atom& atom, ::user::enum_control_type& econtroltype)
   {

      string str(atom);

      if (str.case_insensitive_begins("still_"))
      {

         econtroltype = ::user::e_control_type_static;

         return ::type<::user::still>();

      }
      else if (str.case_insensitive_begins("label_"))
      {

         econtroltype = ::user::e_control_type_static;

         return ::type<::user::still>();

      }
      else if (str.case_insensitive_begins("combo_"))
      {

         econtroltype = ::user::e_control_type_combo_box;

         return ::type<::user::combo_box>();

      }
      else if (str.case_insensitive_begins("check_") || str.case_insensitive_begins("checkbox_"))
      {

         econtroltype = ::user::e_control_type_check_box;

         return ::type<::user::check_box>();

      }
      if (str.case_insensitive_begins("button_"))
      {

         econtroltype = ::user::e_control_type_button;

         return ::type<::user::button>();

      }

      return ::axis::application::control_type_from_id(atom, econtroltype);

   }


   ::user::interaction* application::create_menu_interaction()
   {

      return ___new ::user::button ();

   }
//
//void application::handle_url(const ::scoped_string & scopedstrUrl)
//{
//   
//
//   ::aura::aplication::handle_url(strUrl);
//
//}


   
} // namespace axis



