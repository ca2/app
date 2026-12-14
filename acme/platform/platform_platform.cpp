// Created by camilo on 2022-10-09 21:01 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "platform.h"
#include "acme.h"
#include "simple_log.h"
//#include "acme.h"
#include "acme/exception/library_not_loaded.h"
#include "acme/memory/counter.h"
#include "acme/nano/nano.h"
#include "acme/operating_system/dynamic_library.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/parallelization/synchronous_lock.h"
////#include "acme/exception/exception.h"
#include "acme/platform/application.h"
#include "acme/platform/library.h"
//#include "acme/handler/sequence.h"
#include "acme/platform/system.h"
////#include "acme/exception/exception.h"
#include "../user/interface/message_box.h"
#include "acme/_operating_system.h"
#include "acme/operating_system/operating_system.h"
#include "acme/parallelization/task.h"

#ifdef CA2_HAS_LIBSPEECHD
#include <atomic>
#include <cerrno>
#include <cstdlib>
#include <dlfcn.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern char ** environ;
#endif
//
//

//#include "acme/include/_acme.h"

CLASS_DECL_ACME void initialize_nano_http(::factory::factory * pfactory);
CLASS_DECL_ACME void initialize_nano_user(::factory::factory * pfactory);

extern bool g_bWindowingOutputDebugString;

void IDENTIFIER_PREFIX_OPERATING_SYSTEM(_factory)(::factory::factory * pfactory);


namespace acme
{
   extern ::array < matter * > * g_paAura;
//
//
//   CLASS_DECL_ACME extern ::acme::acme * g_p;
//
//
} // namespace acme
//#ifdef CUBE
#include "factory_function.h"
//#endif


//namespace mathematics
//{
//
//
//   void initialize_mathematics();
//
//   void finalize_mathematics();
//
//
//} // namespace mathematics


#if REFERENCING_DEBUGGING


extern bool g_bDefaultEnableObjectReferenceCountDebug;


#endif


namespace platform
{


   ::platform::platform * platform::s_pplatform = nullptr;


   platform::platform()
   {

      if (!s_pplatform)
      {

         s_pplatform = this;

      }
      

#if REFERENCING_DEBUGGING

      //disable_referencing_debugging();

#endif


      m_pdynamiclibrary = ::operating_system::new_dynamic_library();

      //factory_initialize();
      
      platform_initialize();


   }


   platform::~platform()
   {

      //if (::is_set(m_papplication))
      //{

      //   if (m_papplication->m_countReference > 0)
      //   {

      //      m_papplication->check

      //   }

      //}

      delete_all_release_on_end();

      factory_terminate();

      {

         array<library_t *> operatingsystemlibrarya;

         for (auto & pair : m_mapLibrary)
         {

            auto plibrary = pair.element2();

            if (plibrary)
            {

               operatingsystemlibrarya.add(plibrary->m_plibrary);

               plibrary->m_plibrary = nullptr;

               plibrary->destroy();

            }

         }

         m_mapLibrary.clear();

         for (auto & poperatingsystemlibrary : operatingsystemlibrarya)
         {

            dynamic_library()->close(poperatingsystemlibrary);

         }

      }

      //finalize_memory_counter();

      on_acme_before_destroy();

      if (s_pplatform == this)
      {

         s_pplatform = nullptr;

      }

   }


   bool platform::is_console() const
   {

      return m_bConsole;

   }


   bool platform::is_desktop_system() const
   {

      return ::operating_system::is_desktop_system();

   }


   bool platform::is_sandboxed() const
   {

       return ::operating_system::is_sandboxed();

   }


   ::string platform::command_line() const
   {

      if (m_bCommandLineSystemNative)
      {

         return m_strCommandLineSystemNative;

      }

      if (!m_bCommandLineCalculated)
      {

         ((platform*)this)->calculate_command_line();

      }

      return m_strCommandLineCalculated;

   }


   void platform::calculate_command_line()
   {

      m_bCommandLineCalculated = true;

      ::string_array stra;

      auto argc = m_argc;

      auto args = m_args;

#ifdef WINDOWS

      auto wargs = m_wargs;

      if (!args && !wargs)
      {

         if (::system()->m_bSystemLoadedFromALibrary)
         {

            m_strCommandLineCalculated.empty();

            return;

         }
         else
         {

            throw ::exception(error_wrong_state);

         }

      }

#elif !defined(ANDROID)

      if (!args)
      {

         throw ::exception(error_wrong_state);

      }

#endif

      for (::i32 i = 0; i < argc; i++)
      {

         ::string strArg;

#ifdef WINDOWS

         if (wargs[i])
         {

            strArg = wargs[i];

         }
         else
#endif
         {

            strArg = args[i];

         }

         if (strArg.contains_any_character_in(" \t\r\n"))
         {

            strArg.surround("\"");

         }

         stra.add(strArg);

      }

      ::string strCommandLineCalculated = stra.implode(" ");

      m_strCommandLineCalculated = strCommandLineCalculated;

   }


   void platform::platform_initialize()
   {

      //initialize_memory_counter();

      // One of first time to set a main user thread

      //set_main_user_thread();

      factory_initialize();

      //::mathematics::initialize_mathematics();

      ////factory_init();

::acme::g_paAura = øraw_new ::array < matter* > ();

////::task_on_after_new_particle(g_paAura);
#if REFERENCING_DEBUGGING

{

   auto p = ::allocator::task_get_top_track();

   ASSERT(p == nullptr);

}
#endif

      m_bVerboseLog = true;
      m_bConsole = false;
      //m_papplication = nullptr;
      m_pmemorycounter = nullptr;
      m_bOutputDebugString = true;

//#ifdef WINDOWS
//
//      m_strCommandLine = ::GetCommandLineW();
//
//#endif


   }


   void platform::platform_finalize()
   {

      //initialize_memory_counter();

      // One of first time to set a main user thread
      //::mathematics::finalize_mathematics();

      //set_main_user_thread();

      factory_initialize();

      m_bVerboseLog = true;
      m_bConsole = false;
      //m_papplication = nullptr;
      m_pmemorycounter = nullptr;
      m_bOutputDebugString = true;

//#ifdef WINDOWS
//
//      m_strCommandLine = ::GetCommandLineW();
//
//#endif

#if REFERENCING_DEBUGGING

      g_bDefaultEnableObjectReferenceCountDebug = true;

#endif

   }


   //::platform::platform * platform::platform() const
   //{

   //   return ((platform *)this);

   //}


#if defined(WINDOWS)  && defined(UNICODE)


   void platform::initialize_system(::i32 argc, wchar_t * args[], wchar_t * envp[])
   {

      m_argc = argc;
      m_wargs = args;
      m_wenvp = envp;

   }


   void platform::initialize_system(hinstance hinstanceThis, hinstance hinstancePrev, wchar_t * pCmdLine, ::i32 nCmdShow)
   {

      m_hinstanceThis = hinstanceThis;
      m_hinstancePrev = hinstancePrev;
      //m_strCommandLine = pCmdLine; // pCmdLine lacks the executable file path arg[0]
      m_strCommandLineSystemNative = ::GetCommandLineW();
      m_bCommandLineSystemNative = true;
      m_nCmdShow = nCmdShow;

      m_argc = __argc;
      m_wargs = __wargv;
      m_wenvp = (wchar_t **)*__p__wenviron();


   }


#endif


   void platform::initialize_system(::i32 argc, char_pointer * args, char_pointer * envp)
   {

      m_argc = argc;
      m_args = args;
      m_envp = envp;

   }



   //void platform::initialize_memory_counter()
   //{

   //   if (!m_pmemorycounter)
   //   {

   //      m_pmemorycounter = ___new ::memory_counter();

   //   }

   //}


   //void platform::finalize_memory_counter()
   //{

   //   ::acme::del(m_pmemorycounter);

   //}


   //::memory_counter * platform::get_memory_counter()
   //{

   //   return m_pmemorycounter;

   //}



   //::platform * platform::get()
   //{
   //
   //   return g_psub_system;
   //
   //}


   void platform::set_args(::i32 argc, char_pointer * args, wchar_t ** wargs)
   {

      m_argc = argc;

      m_args = args;

#ifdef WINDOWS_DESKTOP

      m_wargs = wargs;

#endif

   }


   ::collection::count platform::get_argc()
   {

      return m_argc;

   }


   string platform::_get_args(::collection::index iArgument) const
   {

      if (iArgument < 0 || iArgument >= _get_argc())
      {

         return "";

      }

#ifdef WINDOWS

      if (m_wargs && m_wargs[iArgument])
      {

         return m_wargs[iArgument];

      }
      else

#endif

         if (m_args && m_args[iArgument])
         {

            return m_args[iArgument];

         }

      return "";

   }


   bool platform::is_verbose_log() const
   {

      return m_bVerboseLog;

   }


   string platform::get_executable() const
   {

      return _get_args(0);

   }


   string_array_base platform::get_arguments()
   {

      string_array_base stra;

      for (::collection::index i = 0; i < m_argc; i++)
      {

         string strArgument;

#ifdef WINDOWS

         if (m_wargs && m_wargs[i])
         {

            strArgument = m_wargs[i];

         }
         else

#endif

            if (m_args && m_args[i])
            {

               strArgument = m_args[i];

            }
            else
            {

               break;

            }

         stra.add(strArgument);

      }

      return ::transfer(stra);

   }


   ::string platform::get_argument_begins_eat(const ::scoped_string & scopedstrPrefix)
   {

      auto stra = this->get_arguments();

      ::string str;

      auto find = stra.find_first_begins_eat(str, scopedstrPrefix);

      if(!find)
      {

         return {};

      }

      return str;

   }


   ::string_array_base platform::get_argument_options(const ::scoped_string & scopedstrArgument)
   {

      string strArgument = scopedstrArgument;

      strArgument.trim_right("=");

      strArgument += "=";

      auto strOptions = get_argument_begins_eat(strArgument);

      if(strOptions.is_empty())
      {

         return {};

      }

      ::string_array_base straOptions;

      straOptions.explode(",", strOptions);

      return straOptions;

   }


   string platform::get_argument1(::collection::index iArgument) const
   {

      return _get_args(iArgument + 1);

   }


   string platform::arguments_from1(::collection::index iArgument) const
   {

      auto iCount1 = this->get_argument_count1();

      string strArguments;

      for (::collection::index i = iArgument; i < iCount1; i++)
      {

         auto strArgument = get_argument1(i);

         if (strArgument.contains_any_character_in(" \t"))
         {

            strArgument.surround("\"", "\"");

         }
         
         strArguments += " ";
         
         strArguments += strArgument;

      }

      strArguments.trim_left();

      return strArguments;

   }


   bool platform::has_argument(const ::scoped_string & scopedArgument) const
   {

      bool bHasArgument = false;

      for (::collection::index iArg = 0; iArg < get_argument_count1(); iArg++)
      {

         ::string strArg = get_argument1(iArg);

         if (strArg == scopedArgument)
         {

            bHasArgument = true;

            break;

         }

      }

      return bHasArgument;

   }


   ::i32 * platform::get_pargc()
   {

      return &m_argc;

   }


   char_pointer ** platform::get_pargs()
   {

      return &m_args;

   }


   char_pointer * platform::get_args()
   {

      return *get_pargs();

   }


#ifdef WINDOWS


   wchar_t *** platform::get_pwargs()
   {

      return &m_wargs;

   }


   wchar_t ** platform::get_wargs()
   {

      return *get_pwargs();

   }


#endif


   ::factory::factory * platform::get_factory(const ::atom & atomFactory)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      auto & pfactory = m_factorymap[atomFactory];

      if (!pfactory)
      {

         ::system()->construct_newø(pfactory);

      }

      return pfactory;

   }



   string platform::get_arg(::collection::index i) const
   {

#ifdef WINDOWS

      if (m_wargs)
      {

         return string(m_wargs[i]);

      }
      else

#endif

         if (m_args)
         {

            return string(m_args[i]);

         }

      return "";


   }


   string platform::get_env(const ::scoped_string & scopedstrVariableName) const
   {

#ifdef WINDOWS

      if (m_wenvp)
      {

         wstring wstrPrefix(scopedstrVariableName);

         wstrPrefix += "=";

         for (auto p = m_wenvp; p != nullptr; p++)
         {

            wstring wstr(*p);

            if (wstr.case_insensitive_begins_eat(wstrPrefix))
            {

               return wstr;

            }

         }

         return "";

      }
      else

#endif

         if (m_envp)
         {

            string strPrefix(scopedstrVariableName);

            strPrefix += "=";

            for (auto p = m_envp; p != nullptr; p++)
            {

               string str(*p);

               if (str.case_insensitive_begins_eat(strPrefix))
               {

                  return str;

               }

            }

            return "";

         }

      return "";

   }


   ::i32 platform::get_status()
   {

      return m_iProcessStatus;

   }


   void platform::set_status(::i32 iStatus)
   {

      m_iProcessStatus = iStatus;

   }


   void platform::set_resource_block(const_char_pointer pstart, const_char_pointer pend)
   {

      m_blockMatter = ::block(pstart, pend);

   }


   void platform::defer_initialize_platform()
   {

      // if (!m_psystem)
      // {
      //
      //    factory()->øraw_construct(m_psystem);
      //
      //    m_psystem->set_platform();
      //
      //    //initialize(m_psystem);
      //
      //    m_psystem->on_initialize_particle();

	 auto strWindowingDebug = get_argument_begins_eat("--windowing-debug=");

	 if(strWindowingDebug.case_insensitive_equals("true")
|| strWindowingDebug == "1"
|| strWindowingDebug.case_insensitive_equals("yes"))
{
g_bWindowingOutputDebugString = true;
}

      //}

   }


   void platform::factory_initialize()
   {

      m_pfactory = { transfer_t{}, øraw_new::factory::factory() };

      //__raw_construct_new(m_pfactorymap);

      //__raw_construct_new(m_pcomponentfactorymap);

      //m_pfactory = allocateø ::factory::factory();


      //m_pfactory->m_mapByRawNamePointer.InitHashTable(16381);

      m_pfactory->m_mapByTypeName.InitHashTable(16381);

      m_pfactory->m_mapByTypeIndex.InitHashTable(16381);

      m_pfactory->m_mapByCustomNameId2.InitHashTable(16381);

      m_pfactory->m_mapByCustomIpairId.InitHashTable(16381);

      //::acme::acme::g_pstaticstatic->m_pfactorya = ___new factory_array();

      __check_refdbg

      factory()->add_factory_item<manual_reset_happening>();

      __check_refdbg

      factory()->add_factory_item<task>();


      factory()->add_factory_item<simple_log, ::platform::logger>();
      //factory()->add_factory_item<property>();


      //operating_system_initialize_nano_user();

      //IDENTIFIER_PREFIX_OPERATING_SYSTEM(_factory)(factory());


   }


   // ::factory::factory_item_interface* platform::get_factory_item_by_type_index(const ::std::type_index & typeindex)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    return m_pfactory->get_factory_item_by_type_index(typeindex);
   //
   // }


   // ::factory::factory_item_interface* platform::get_factory_item_by_custom_id(const ::type_custom_id & typecustomid)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    return m_pfactory->get_factory_item_by_custom_id(typecustomid);
   //
   // }


   // ::factory::factory_item_interface * platform::get_factory_item_by_type_index(const ::std::type_index & typeindex, const ::atom & atomFactory)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    if (atomFactory.is_empty())
   //    {
   //
   //       return m_pfactory->get_factory_item_by_type_index(typeindex);
   //
   //    }
   //
   //    auto pfactory = get_factory(atomFactory);
   //
   //    return pfactory->get_factory_item_by_type_index(typeindex);
   //
   // }


   // ::factory::factory_item_interface * platform::get_factory_item_by_custom_id(const ::type_custom_id & typecustomid, const ::atom & atomFactory)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    if (atomFactory.is_empty())
   //    {
   //
   //       return m_pfactory->get_factory_item_by_custom_id(typecustomid);
   //
   //    }
   //
   //    auto pfactory = get_factory(atomFactory);
   //
   //    return pfactory->get_factory_item_by_custom_id(typecustomid);
   //
   // }


   ::factory::factory_item_interface * platform::find_factory_item(const ::platform::type & type, const ::atom & atomFactory)
   {

      critical_section_lock cs(&m_criticalsection);

      if (atomFactory.is_empty())
      {

         return m_pfactory->_find_factory_item(type);

      }

      auto pfactory = get_factory(atomFactory);

      return pfactory->_find_factory_item(type);

   }


   // bool platform::has_factory_item_by_type_index(const ::std::type_index & typeindex)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    auto bHasFactoryItemByTypeIndex = m_pfactory->has_factory_item_by_type_index(typeindex);
   //
   //    return bHasFactoryItemByTypeIndex;
   //
   // }


   // bool platform::has_factory_item_by_custom_id(const ::type_custom_id & typecustomid)
   // {
   //
   //    critical_section_lock cs(&m_criticalsection);
   //
   //    auto bHasFactoryItemByCustomId = m_pfactory->has_factory_item_by_custom_id(typecustomid);
   //
   //    return bHasFactoryItemByCustomId;
   //
   // }


   bool platform::has_factory_item(const ::platform::type & type)
   {

      critical_section_lock cs(&m_criticalsection);

      auto bHasFactoryItem = m_pfactory->has_factory_item(type);

      return bHasFactoryItem;

   }


   // void platform::set_factory_item_by_type(const ::platform::type & type, const ::pointer<::factory::factory_item_interface> & pfactoryitem)
   // {
   //
   //    m_pfactory->set_factory_item_by_type(type, pfactoryitem);
   //
   // }


   // void platform::set_factory_item_by_custom_id(const ::type_custom_id & typecustomid, const ::pointer<::factory::factory_item_interface>& pfactoryitem)
   // {
   //
   //    m_pfactory->set_factory_item_by_custom_id(typecustomid, pfactoryitem);
   //
   // }


   // void platform::set_factory_item_by_type_for_factory(const ::platform::type & type, const ::atom& atomFactory, const ::pointer<::factory::factory_item_interface>& pfactoryitem)
   // {
   //
   //    auto pfactory = get_factory(atomFactory);
   //
   //    pfactory->set_factory_item_by_type(type, pfactoryitem);
   //
   // }


   // void platform::set_factory_item_by_custom_id_for_factory(const ::type_custom_id & typecustomid, const ::atom & atomFactory, const ::pointer<::factory::factory_item_interface> & pfactoryitem)
   // {
   //
   //    auto pfactory = get_factory(atomFactory);
   //
   //    pfactory->set_factory_item_by_custom_id(typecustomid, pfactoryitem);
   //
   // }


   ::factory::factory_pointer & platform::factory()
   {

      return m_pfactory;

   }


   ::factory::factory_pointer & platform::factory(const ::scoped_string & scopedstrLibraryRequest)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      string strLibrary;

      strLibrary = library_filter(scopedstrLibraryRequest);

      auto & pfactory = m_factorymap[strLibrary];

      if (pfactory)
      {

         return pfactory;

      }

      information() << "system::factory Going to get library \"" << strLibrary << "\".";

      auto & plibrary = library(strLibrary);

      if (!plibrary)
      {

//#ifdef CUBE

         auto pfnFactory = ::factory_function::get(strLibrary);

         if (!pfnFactory)
         {

            throw ::exception(error_resource);


         }

         plibrary = system()->create_newø < ::acme::library >();

         plibrary->m_strName = strLibrary;

         plibrary->m_pfnFactory = pfnFactory;

//#endif

      }

      information() << "system::factory Going to create factory from library \"" << strLibrary << "\".";

      plibrary->create_factory();

      pfactory = plibrary->m_pfactory;

      if (!pfactory)
      {

         return pfactory;

      }

      return pfactory;

   }


   ::factory::factory * platform::component_factory(const ::scoped_string & scopedstrComponent)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      auto & factorymapComponent = m_componentfactorymap[scopedstrComponent];

      if (factorymapComponent.size() <= 0)
      {

         debugf("No existing factory for component \"%s\".\n", scopedstrComponent.as_string().c_str());

         return nullptr;

      }

      return factorymapComponent.first().element2();

      // if(strImplementation == "(built-in)")
      // {
      //
      //    if(strComponent == "nano_http")
      //    {
      //
      //       pfactory = system()->create_newø < ::factory::factory >();
      //
      //       initialize_nano_http(pfactory);
      //
      //       return pfactory;
      //
      //    }
      //    else if(strComponent == "nano_user")
      //    {
      //
      //       pfactory = system()->create_newø < ::factory::factory >();
      //
      //       initialize_nano_user(pfactory);
      //
      //       return pfactory;
      //
      //    }
      //    else
      //    {
      //
      //       informationf("Not known built-in component: \"%s\".\n", strComponent.c_str());
      //
      //       //pfactory = (const ::extended::status&)plibrary;
      //       throw ::exception(error_resource, strComponent + " factory not found!!");
      //
      //    }
      //
      // }

      //string strLibrary;

      ////strLibrary = library_name(strComponent, strImplementation);
      //strLibrary = strComponent + "_" + strImplementation;

      ////informationf("Getting library \"%s\".", strLibrary.c_str());

      //auto& plibrary = library(strLibrary);

      //if (!plibrary)
      //{

      //   //#ifdef CUBE

      //   auto pfnFactory = ::factory_function::get(strLibrary);

      //   if (pfnFactory)
      //   {

      //      pfactory = system()->create_newø < ::factory::factory >();

      //      pfnFactory(pfactory);

      //      return pfactory;

      //   }

      //   //#endif

      //   informationf("Library not found : \"%s\".\n", strLibrary.c_str());

      //   //pfactory = (const ::extended::status&)plibrary;
      //   throw ::exception(error_resource, strComponent + "_" + strImplementation + "_factory not found!!");

      //}

      //plibrary->create_factory();

      //pfactory = plibrary->m_pfactory;

      //return pfactory;

   }


   ::string platform::component_factory_implementation_name(const ::scoped_string & scopedstrComponent)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      auto& factorymapComponent = m_componentfactorymap[scopedstrComponent];

      if (factorymapComponent.size() <= 0)
      {

         debugf("No existing factory for component \"%s\".\n", scopedstrComponent.as_string().c_str());

         return nullptr;

      }

      return factorymapComponent.first().element1();

   }


   ::factory::factory_pointer & platform::factory(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      //informationf("platform::factory(\"%s\", \"%s\");\n", strComponent.c_str(), strImplementation.c_str());

      auto strImplementationName = implementation_name(scopedstrComponent, scopedstrImplementation);

      auto & pfactory = m_componentfactorymap[scopedstrComponent][strImplementationName];

      if (pfactory)
      {

         ///BIG WARNING, putting logs in this factory thing can compromise
         /// debuging and referencing couutning debugging, because the trace_statment
         /// function uses referencing counting debuggin, and frequently
         /// this factory function is used during eartly times in the allocation of an object.

         //debugf("Returning existing factory \"%s\" - \"%s\".\n", scopedstrComponent.as_string().c_str(), scopedstrImplementation.as_string().c_str());

         return pfactory;

      }
      
      // if(strImplementation == "(built-in)")
      // {
      //
      //    if(strComponent == "nano_http")
      //    {
      //
      //       pfactory = system()->create_newø < ::factory::factory >();
      //
      //       initialize_nano_http(pfactory);
      //
      //       return pfactory;
      //
      //    }
      //    else if(strComponent == "nano_user")
      //    {
      //
      //       pfactory = system()->create_newø < ::factory::factory >();
      //
      //       initialize_nano_user(pfactory);
      //
      //       return pfactory;
      //
      //    }
      //    else
      //    {
      //
      //       informationf("Not known built-in component: \"%s\".\n", strComponent.c_str());
      //
      //       //pfactory = (const ::extended::status&)plibrary;
      //       throw ::exception(error_resource, strComponent + " factory not found!!");
      //
      //    }
      //
      // }

      string strLibrary;

      //strLibrary = library_name(strComponent, strImplementation);
      strLibrary = scopedstrComponent + "_" + scopedstrImplementation;

      //informationf("Getting library \"%s\".", strLibrary.c_str());

      auto & plibrary = library(strLibrary);

      if (!plibrary)
      {

//#ifdef CUBE

         auto pfnFactory = ::factory_function::get(strLibrary);

         if (pfnFactory)
         {

            pfactory = system()->create_newø < ::factory::factory >();

            pfnFactory(pfactory);

            return pfactory;

         }

//#endif

         informationf("Library not found : \"%s\".\n", strLibrary.c_str());

         return pfactory;

         //pfactory = (const ::extended::status&)plibrary;
//         throw ::exception(error_resource, scopedstrComponent + "_" + scopedstrImplementation + "_factory not found!!");

      }

      plibrary->create_factory();

      pfactory = plibrary->m_pfactory;

      return pfactory;

   }


   //::factory::factory_pointer& platform::_factory(const ::scoped_string & scopedstrLibraryRequest)
   ////{
   ////
   ////   critical_section_lock criticalsectionlock(&m_criticalsection);
   ////
   ////   string strLibrary;
   ////
   ////   strLibrary = library_filter(strLibraryRequest);
   ////
   ////   auto& pfactory = m_factorymap[strLibrary];
   ////
   ////   if (pfactory)
   ////   {
   ////
   ////      return pfactory;
   ////
   ////   }
   ////
   ////   information() << "system::factory Going to get library \"" << strLibrary << "\".";
   ////
   ////   auto& plibrary = library(strLibrary);
   ////
   ////   if (!plibrary)
   ////   {
   ////
   ////#ifdef CUBE
   ////
   ////      auto pfnFactory = ::system_setup::get_factory_function(strLibrary);
   ////
   ////      if (!pfnFactory)
   ////      {
   ////
   ////         throw ::exception(error_resource);
   ////
   ////
   ////      }
   ////
   ////      plibrary = system()->create_newø < ::acme::library >();
   ////
   ////      plibrary->m_strName = strLibrary;
   ////
   ////      plibrary->m_pfnFactory = pfnFactory;
   ////
   ////#endif
   ////
   ////   }
   ////
   ////   information() << "system::factory Going to create factory from library \"" << strLibrary << "\".";
   ////
   ////   pfactory = plibrary->create_factory();
   ////
   ////   if (!pfactory)
   ////   {
   ////
   ////      return pfactory;
   ////
   ////   }
   ////
   ////   return pfactory;
   ////
   ////}


   void platform::factory_terminate()
   {

      m_pfactory->terminate();

      critical_section_lock synchronouslock(factory_critical_section());

      //m_pfactory->m_mapByRawNamePointer.erase_all();

      m_factorymap.erase_all();

      m_componentfactorymap.erase_all();

   }


   ::pointer<::factory::factory> & platform::impact_factory(const ::scoped_string & scopedstrComponent, const ::scoped_string & scopedstrImplementation)
   {

      critical_section_lock criticalsectionlock(&m_criticalsection);

      auto & pfactory = m_componentfactorymap[scopedstrComponent][implementation_name(scopedstrComponent, scopedstrImplementation)];

      try
      {

         return factory(scopedstrComponent, scopedstrImplementation);

      }
      catch (const ::exception & exception)
      {

         string strMessage = "Library couldn't be opened : " + exception.m_strMessage;

         string strDetails = exception.get_consolidated_details(this);

         auto pmessagebox = message_box(strMessage, "Library Loading Failure", ::user::e_message_box_ok | ::user::e_message_box_icon_warning,
            strDetails);

         pmessagebox->display(e_display_normal, {});

         throw exception;

      }

      return pfactory;

   }

   
   ::pointer<::acme::library> platform::create_library_dynamically(const ::scoped_string & scopedstrLibrary)
   {

      //::allocator::add_referer(REFERENCING_DEBUGGING_THIS_FUNCTION_FILE_LINE);

      auto plibrary = create_newø < ::acme::library >();

      __check_refdbg
      //plibrary->initialize_matter(this);

      //auto estatus = plibrary->open(strLibrary);

      debugf("platform::create_library Going to open library \"%s\".", scopedstrLibrary.as_string().c_str());

      //information() << "platform::create_library Going to open library \"" << strLibrary << "\".";

      plibrary->open(scopedstrLibrary);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      if (!plibrary->is_opened())
      {

         string strMessage = plibrary->m_strMessage;

         warning() << "Library wasn't opened (\"" << scopedstrLibrary << "\") : " << strMessage;

         throw ::exception(error_failed, "Library wasn't opened (\"" + scopedstrLibrary + "\")", strMessage);

      }
      
      // #ifdef _DEBUG
      //
      // information() << "Library was opened: \"" << strLibrary << "\".";
      //
      // #endif

      informationf("Library was opened: \"%s\".", scopedstrLibrary.as_string().c_str());

      return plibrary;

   }


   ::pointer<::acme::library> platform::create_library_statically(const ::scoped_string & scopedstrLibrary)
   {

      auto pfnFactory = ::factory_function::get(scopedstrLibrary);

      if (!pfnFactory)
      {

         return nullptr;

      }

      auto plibrary = create_newø < ::acme::library >();

      plibrary->m_strName = scopedstrLibrary;

      plibrary->m_pfnFactory = pfnFactory;

      return plibrary;

   }



   ::pointer<::acme::library> platform::create_library(const ::scoped_string & scopedstrLibrary)
   {

#ifdef CUBE

      return create_library_statically(scopedstrLibrary);

#else

      ::pointer<::acme::library> plibrary;

//      try
  //    {

         plibrary = create_library_dynamically(scopedstrLibrary);

    //  }
//      catch (library_not_loaded& librarynotloaded)
  //    {

    //     auto pmessageboxpayload = __initialize_new_with(this) ::message_box_payload(librarynotloaded.get_message(),
            //"Library not loaded", ::user::e_message_box_icon_error, librarynotloaded.m_strDetails);

      //   post(pmessageboxpayload);

      //}
      //catch (...)
      //{


      //}

      if (!plibrary)
      {

         plibrary = create_library_statically(scopedstrLibrary);

      }

      return plibrary;

#endif

   }


   bool platform::on_before_library_load(const ::scoped_string & libraryName)
   {

#ifdef CA2_HAS_LIBSPEECHD
      if (libraryName == "nano_speech_libspeechd" || libraryName == "text_to_speech_libspeechd")
      {

         // pkgsrc and the BSD ports use the regular dynamic loader search path.
         for (auto name : {"libspeechd.so.2", "libspeechd.so"})
         {

            if (auto handle = ::dlopen(name, RTLD_NOW | RTLD_LOCAL))
            {

               ::dlclose(handle);

               return true;

            }

         }

         auto psystem = ::system();

         auto application = psystem ? psystem->application() : nullptr;

         static std::atomic_flag prompted;

         if (!application || (!std::getenv("DISPLAY") && !std::getenv("WAYLAND_DISPLAY"))
            || prompted.test_and_set())
            return false;

#if defined(__NetBSD__)
         constexpr auto manager = "/usr/pkg/bin/pkgin";
         constexpr auto action = "-y";
         constexpr auto command = "install";
#elif defined(__OpenBSD__)
         constexpr auto manager = "/usr/sbin/pkg_add";
         constexpr auto action = "speech-dispatcher";
         constexpr const char * command = nullptr;
#else
         constexpr auto manager = "/usr/local/sbin/pkg";
         constexpr auto action = "install";
         constexpr auto command = "-y";
#endif

         const char * elevation = ::access("/usr/pkg/bin/pkexec", X_OK) == 0
            ? "/usr/pkg/bin/pkexec" : "/usr/local/bin/pkexec";

         application->post([application, elevation, manager, action, command]()
         {

            if (::access(elevation, X_OK) != 0 || ::access(manager, X_OK) != 0)
            {

               auto notice = application->message_box(
                  "Install the speech-dispatcher package with your system package manager, then retry.",
                  "Speech Dispatcher", ::user::e_message_box_ok);

               notice->display(e_display_normal, {});

               return;

            }

            auto prompt = application->message_box(
               "Install Speech Dispatcher to enable local text-to-speech?",
               "Speech Dispatcher", ::user::e_message_box_yes_no);

            prompt->message_box_response_callback() = [application, elevation, manager, action, command]
               (::user_interface::message_box * response)
            {

               if (response->get_dialog_response() != e_dialog_result_yes)
                  return;

               application->fork([application, elevation, manager, action, command]()
               {

                  char * arguments[] = {
                     const_cast<char *>(elevation), const_cast<char *>("--disable-internal-agent"),
                     const_cast<char *>(manager),
                     const_cast<char *>(action), const_cast<char *>(command),
                     const_cast<char *>("speech-dispatcher"), nullptr
                  };

                  pid_t process;

                  int status = 0;

                  if (::posix_spawn(&process, elevation, nullptr, nullptr, arguments, environ) != 0)
                     status = -1;
                  else
                  {

                     pid_t result;

                     do
                     {
                        result = ::waitpid(process, &status, 0);
                     }
                     while (result < 0 && errno == EINTR);

                     if (result < 0)
                        status = -1;

                  }

                  if (status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 126)
                     return;

                  bool installed = status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 0;

                  application->post([application, installed]()
                  {

                     auto notice = application->message_box(
                        installed ? "Speech Dispatcher was installed. Retry text-to-speech."
                           : "Speech Dispatcher installation failed. Check your package manager and administrator permissions.",
                        "Speech Dispatcher", ::user::e_message_box_ok);

                     notice->display(e_display_normal, {});

                  });

               });

            };

            prompt->display(e_display_normal, {});

         });

         return false;

      }
#endif

      return true;

   }

   ::pointer<::acme::library> & platform::library(const ::scoped_string & scopedstr)
   {

      // Ex. "audio" (library)

      //informationf("platform::library \"%s\".", str.c_str());

      if (scopedstr.is_empty())
      {

         throw ::exception(error_bad_argument);

      }

      critical_section_lock criticalsectionlock(&m_criticalsection);

      string strLibrary = library_filter(scopedstr);

      auto & plibrary = m_mapLibrary[strLibrary];

      if (plibrary)
      {

         informationf("platform::library Returning existing library \"%s\".", strLibrary.c_str());

         return plibrary;

      }

      plibrary = create_library(strLibrary);

      return plibrary;

   }

   
   void platform::delete_all_release_on_end()
   {

      critical_section_lock criticalsectionlock(globals_critical_section());

      //m_pelementaddraReleaseOnEnd->erase_all();

     // ::acme::del(m_pelementaddraReleaseOnEnd);

      //if (is_set(::acme::g_pelementaddraReleaseOnEnd))
   //   {
   //
   //      for (auto pmatter : ::acme::g_elementaddraReleaseOnEnd)
   //      {
   //
   //         ::acme::del(pmatter);
   //
   //      }
   //
   //      ::acme::del(::acme::g_pelementaddraReleaseOnEnd);
   //
   //   }

   }

   //class ::time platform::start_nanosecond()
   //{

   //   return m_timeStart;

   //}


   //::particle * platform::__call__add_referer2(const ::reference_referer & referer) const
   //{

   //   ::allocator::defer_add_referer(referer);

   //   return (::particle *)this;

   //}


   release_time_for_project platform::as_release_time_for_project(const_char_pointer pszStaticText)
   {

      release_time_for_project releasetimeforproject;

      releasetimeforproject.m_pszStatic = pszStaticText;

      // 0123-56-89-12-45-78

      auto len = ansi_length(pszStaticText);

      if (len >= 10
         && ::character_isdigit(pszStaticText[0])
         && ::character_isdigit(pszStaticText[1])
         && ::character_isdigit(pszStaticText[2])
         && ::character_isdigit(pszStaticText[3])
         && !::character_isalnum(pszStaticText[4])
         && ::character_isdigit(pszStaticText[5])
         && ::character_isdigit(pszStaticText[6])
         && !::character_isalnum(pszStaticText[7])
         && ::character_isdigit(pszStaticText[8])
         && ::character_isdigit(pszStaticText[9])
         )
      {

         releasetimeforproject.m_iYear = ::as_i32(scoped_ansi_string(pszStaticText + 0, 4));
         releasetimeforproject.m_iMonth = ::as_i32(scoped_ansi_string(pszStaticText + 5, 2));
         releasetimeforproject.m_iDay = ::as_i32(scoped_ansi_string(pszStaticText + 8, 2));

         if (len >= 19
            && !::character_isalnum(pszStaticText[10])
            && ::character_isdigit(pszStaticText[11])
            && ::character_isdigit(pszStaticText[12])
            && !::character_isalnum(pszStaticText[13])
            && ::character_isdigit(pszStaticText[14])
            && ::character_isdigit(pszStaticText[15])
            && !::character_isalnum(pszStaticText[16])
            && ::character_isdigit(pszStaticText[17])
            && ::character_isdigit(pszStaticText[18])
            )
         {

            releasetimeforproject.m_iHour = ::as_i32(scoped_ansi_string(pszStaticText + 11, 2));
            releasetimeforproject.m_iMinute = ::as_i32(scoped_ansi_string(pszStaticText + 14, 2));
            releasetimeforproject.m_iSecond = ::as_i32(scoped_ansi_string(pszStaticText + 17, 2));

         }

      }

      return releasetimeforproject;

   }
   
   


   //::operating_system::dynamic_library* platform::dynamic_library()
   //{

   //   return m_pdynamiclibrary;

   //}


} // namespace platform


   //void platform::factory_term()
   //{
   //
   //   critical_section_lock synchronouslock(factory_critical_section());
   //
   //   m_pfactory.release();
   //
   //   //::acme::del(::acme::acme::g_pstaticstatic->m_pfactorya);
   //
   //   //::acme::del(::acme::acme::g_pstaticstatic->m_pfactory);
   //
   //}


//CLASS_DECL_ACME::factory::factory * get_system_factory()
//{
//
//   return this->::system()->m_pfactory;
//
//}


CLASS_DECL_ACME::string as_string(const ::release_time_for_project& releasetimeforproject)
{

   return releasetimeforproject.m_pszStatic;

}



CLASS_DECL_ACME ::subparticle* refdbg_this()
{ 
   
   return (::subparticle*)::platform::get(); 

}




