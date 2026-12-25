// application back to apex namespace by camilo on 2022-09-17 18:51 <3ThomasBorregaardSorensen!!
#pragma once


#include "context.h"
//#include "application_exit.h"
#include "acme/constant/exclusive_instance.h"
#include "apex/database/client.h"
#include "apex/networking/application/application_handler.h"
//#include "acme/parallelization/semaphore.h"
#include "apex/platform/context.h"
#include "acme/platform/application.h"
//#include "acme/prototype/mathematics/scalar.h"
#include "apex/progress/real.h"


class api;


namespace apex
{


   class CLASS_DECL_APEX application :
      virtual public ::platform::application,
      virtual public ::apex::context ,
      virtual public ::number::scalar_source,
      virtual public ::database::client,
      virtual public ::networking::application_handler
   {
   public:


      // The active ca2 login profile exposed to the shared Options footer.
      ::pointer<::api> m_papiCa2Authentication;

      ::string m_strPreferredExperience;
      ::i32_map<string > m_mapResourceName;
      ::string_map<::i32 > m_mapResourceId;


      ::string                                           m_strGpuImplementation;
      // Set in the derived application constructor; empty means use settings.
      //::string                                           m_strGraphics3DImplementationOverride;
      ::string                                           m_strGraphics3dOutput;
      ::string                                           m_strDraw2dImplementation;
      ::string                                           m_strTypefaceImplementation;

      ::string                                           m_strImagingImplementation;

      ::logic::boolean                                   m_bGpuImplementation;
      ::logic::boolean                                   m_bGraphics3dOutput;
      ::logic::boolean                                   m_bDraw2dImplementation;
      ::logic::boolean                                   m_bTypefaceImplementation;

      ::logic::boolean                                   m_bImagingImplementation;

      //       //__creatable(application);
      //
      //       void * m_pnativeapp;
      //
      //       ::string m_strNetworkingApplicationHostname;
      //       //class application_impl *                     m_pappimpl;
      //
      //       // 2020-01-25: removing from ::apex::system, placing here (at ::handler_context)
      //       // 2020-07-23: now at ::application
      //       ::pointer<::user::language_map>              m_puserlanguagemap;
      //
      //       //::pointer<::apex::application>             m_pappParent;
      //       string                                       m_strBaseSupportId;
      //       string                                       m_strDatabaseAppId;
      //       string                                       m_strRelativeFolder;
      //       string                                       m_strInstallTraceLabel;
      //       string                                       m_strInstallBuild;
      //       string                                       m_strHttpUserAgentToken;
      //       string                                       m_strHttpUserAgentVersion;
      //       bool                                         m_bRequiresInstallation;
      //
      //       bool                                         m_bReadStringTable;
      //
      //       ::pointer<class ::application_menu>          m_papplicationmenu;
      //       //::pointer<::apex::menu>                 m_pmainmenu;
      //
      //       //::pointer<::game::game>                    m_pgame;
      //
      //       ::pointer<::user::interaction_base>                 m_puiCurrent;
      //       bool                                         m_bContextTheme;
      //
      // // #if defined(LINUX) || defined(FREEBSD) || defined(OPENBSD)
      // //       bool                                         m_bSnLauncheeSetup;
      // // #endif
      //       //semaphore                                    m_semCompiler;
      //       // former ::application_interface // moved on 2015-05-23 Sammstag while listening to RocketBeansTV (a German channel?) at TwitchTV
      //       string_array_base                                 m_straActivationMessage;
      //
      //       ::u32                                        m_dwInstallGoodToCheckAgain;
      //
      //       bool                                         m_bAppHasInstallerProtected;
      //       bool                                         m_bAppHasInstallerChangedProtected;
      //       ::pointer<::install::installer>              m_pinstaller;
      //
      //       particle_address_array                       m_particleaddressaEventHook;
      //
      //       bool                                         m_bAttendedFirstRequest;
      //
      //       //bool                                       m_bAgreeExit;
      //       //bool                                       m_bAgreeExitOk;
      //       //bool                                       m_bFranceExit;
      //
      //       bool                                         m_bEnableAutoStartOption;
      //       bool                                         m_bInterprocessCommunication;
      //       ::pointer<::interprocess::communication>     m_pinterprocesscommunication;
      //       ::pointer<::interprocess::handler>           m_pinterprocesshandler;
      //       //::pointer<service>                         m_pservice;
      //
      //       //::string_array_base                               m_straInterprocessCommunicationPendingHandleUri;
      //
      //
      //       // apex commented
      //       //::pointer < ::parallelization::mutex >                                         m_pmutexFrame;
      //       //::pointer<::user::interaction_pointer_array> m_puiptraFrame;
      //
      //       enum_thread_context                          m_ethreadcontextClose;
      //
      //       enum_exclusive_instance                      m_eexclusiveinstance;
      //
      //       bool                                         m_bService;
      //
      //       bool                                         m_bUpdateMatterOnInstall;
      //
      //       //::user::interaction *                      m_puiMainContainer;
      //
      //       string_table_base                                 m_stringtable;
      //       string_table_base                                 m_stringtableStd;
      //       atom_map_base < string >                            m_stringmap;
      //
      //       atom_map_base < ::pointer<::channel >>              m_mapNotify;
      //
      //       string                                       m_strLicense;
      //
      //       ::i32                                          m_iWaitCursorCount;         // for wait cursor (>0 => waiting)
      //
      //       //::pointer<::simpledb::server>              m_psimpledb;
      //
      //       //::userex::pane_tab_impact *                m_pmainpane;
      //
      //
      //       string                                       m_strHelpFilePath;
      //
      //       //#ifdef WINDOWS
      //       //
      //       //      HGLOBAL                                         m_hDevMode;             // printer Dev Mode
      //       //      HGLOBAL                                         m_hDevNames;            // printer Device Names
      //       //
      //       //#endif
      //
      //       ::u32                                          m_dwPromptContext;        // help action_context override for message box
      //       // LKG
      //       ::u32                                          m_dwPolicies;            // block for storing boolean system policies
      //
      //       // Support for Shift+F1 help mode.
      //       // true if we're in SHIFT+F1 mode.
      //       bool                                         m_bHelpMode;
      //
      //       //::userex::pane_tab_impact *                m_ppaneimpactMain;
      //
      //       string                                       m_strProfileName;
      //
      //       //#ifdef WINDOWS
      //       //      ATOM                                 m_atomApp;
      //       //      ATOM                                 m_atomSystemTopic;   // for DDE open
      //       //#endif
      //
      //       ::u32                                        m_nNumThumbnailPages; // number of default printed pages
      //
      //       string                                       m_strId;
      //
      //       ::i32                                          m_iResourceId;
      //
      //       //::pointer<::experience::department>        m_pexperience;
      //       //::pointer<::apex::theme>                   m_ptheme;
      //
      //
      //       string_array_base                                 m_straAppInterest;
      //
      //       ::pointer<::service_handler>                 m_pservicehandler;
      //
      //       ::string_map_base < ::pointer < ::fs::folder_sync > >  m_fsfoldersyncmap;

      application();


      ~application() override;


#ifdef _DEBUG

      ::i64 increment_reference_count() override;
      ::i64 decrement_reference_count() override;

#endif
      void initialize(::particle* pparticle) override;


      void on_set_platform() override;


      virtual ::file::path cloud_protocol() override;

      ::string getResourceName(::i32 iId) override;
      void setResourceName(::i32 iId, const ::scoped_string & scopedstr) override;
      ::i32 getResourceId(const ::scoped_string & scopedstr) override;
      //void on_initialize_application(::main* pmain) override;
      //// void assert_ok() const override;
      //// void dump(dump_context & dumpcontext) const override;
      void main() override;

      virtual string __get_text(const ::scoped_string & scopedstr) override;


      ::pointer<::fs::folder_sync> fs_folder_sync(const ::scoped_string& scopedstr);


      // void on_application_system_start() override;
      void on_prepare_application() override;


      //       virtual bool on_start_application() override;
      void on_after_prepare_application() override;

      //virtual void process_command_line(command_line* pcommandline);

      virtual ::string _draw2d_get_implementation_name_setting();

      virtual void _draw2d_set_implementation_name_setting(const ::string &strImplementationName);

      virtual void _on_set_draw2d_implementation_name_setting();

      ::string _draw2d_get_implementation_name() override;

      ::string _imaging_get_implementation_name() override;

      ::string _typeface_get_implementation_name() override;

      virtual ::string _gpu_get_implementation_name_setting();

      virtual void _gpu_set_implementation_name_setting(const ::string & strImplementationName);

      virtual void _on_set_gpu_implementation_name_setting();

      ::string _gpu_get_implementation_name() override;

      ::string draw2d_get_implementation_name() override;

      ::string imaging_get_implementation_name() override;

      ::string typeface_get_implementation_name() override;

      ::string gpu_get_implementation_name() override;

      virtual ::string _get_graphics3d_output_setting();

      virtual void _set_graphics3d_output_setting(const ::string &strOutput);

      virtual void _on_set_graphics3d_output_setting();

      ::string get_graphics3d_output() override;

      bool use_gpu_swap_chain() override;

      //virtual ::user::style* get_user_style() const;
      //virtual bool app_data_get(const ::atom & atom, stream & os) override;
      //virtual bool app_data_set(const ::atom & atom, stream & is) override;

      //virtual bool app_data_set(const ::atom & atom, object & obj) override;
      //virtual bool app_data_get(const ::atom & atom, object & obj) override;

      //      virtual void     interactive_credentials(::account::credentials * pcredentials) override;

      //virtual ::database::key calc_data_key() override;


      //virtual string load_podata(const ::scoped_string & scopedstrLang, bool bOnlyHeader);

      virtual string load_string(const ::atom& atom);


      virtual bool load_string(string& str, const ::atom& atom);


      virtual void load_string_table() override;


      virtual bool load_cached_string(string& str, const ::atom& atom, bool bLoadStringTable) override;


      virtual bool load_cached_string_by_id(string& str, const ::atom& atom, bool bLoadStringTable) override;


      virtual void load_string_table(const ::scoped_string & scopedstrApp, const ::scoped_string & scopedstrId) override;


      virtual bool is_application() const override;


      virtual bool is_system() const override;


      virtual bool is_session() const override;


      bool is_using_gpu() override;


      bool is_service() const override;


      bool is_user_service() const override;


      //::file::watcher * file_watcher() override;


      virtual ::pointer<::service> create_service() override;


      virtual void on_service_request(::request* prequest) override;


      //virtual ::simpledb::server * simpledb();
      virtual ::database::server* dataserver() override;


      //virtual void verb();


      virtual bool Ex2OnAppInstall();


      virtual bool Ex2OnAppUninstall();


      //virtual void init_application();

      void init1() override;


      void init2() override;


      void init3() override;


      void init() override;


      void init_instance() override;


      ::interprocess::communication * interprocess_communication() override;


      virtual void run() override;


      //virtual void     main() override;
      virtual void on_run();


      void destroy() override;


      ////virtual bool initial_check_directrix() override;
      //void os_native_bergedge_start() override;


      //virtual bool on_application_menu_action(const ::scoped_string & scopedstrCommand);


      void term() override;


      void term_application() override;


      void show_about_box(::user::activation_token * puseractivationtoken) override;
      void show_lines_box(const ::string_array_base & straLines, const ::string_array_base & straIconUrl, ::user::activation_token *puseractivationtoken) override;


      ::pointer<::innate_ui::icon> innate_ui_icon(const ::i32_size& size) override;
      ::pointer<::innate_ui::icon>
      innate_ui_icon(const ::scoped_string &scopedstrIconUrl, const ::i32_size &size) override;


      virtual void init_fs_set(::fs::set* pfsset) override;


      //virtual bool InitApplication();


      void do_install() override;


      void do_uninstall() override;


      void on_install() override;


      void on_uninstall() override;


      virtual void enable_service() override;


      virtual void disable_service() override;


      virtual void update_appmatter(::pointer<::sockets::http_session>& psession, const ::file::path & pathRoot,
                                    const ::scoped_string & scopedstrRelative) override;


      virtual void update_appmatter(::pointer<::sockets::http_session>& psession, const ::file::path & pathRoot,
                                    const ::scoped_string & scopedstrRelative, const ::scoped_string & scopedstrLocale, const ::scoped_string & scopedstrStyle) override;

      //virtual void SetCurrentHandles() override;

      //virtual void france_exit();


      void process_exception(const ::exception& e) override;


      //virtual ::pointer<::apex::application>assert_running(const ::scoped_string & scopedstrAppId) override;

      bool is_task_set2() const override;


      //bool pump_runnable() override;

      void add_activation_message(const ::scoped_string & scopedstrMessage) override;


      bool has_activation_message() const override;


      virtual void handle_posted_activation_message();

      bool task_iteration() override;




      //virtual void on_request(::request * prequest) override;


      virtual bool assert_user_logged_in() override;


      virtual string matter_as_string(const ::scoped_string & scopedstrMatter, const ::scoped_string & scopedstrMatter2 = nullptr) override;


      //virtual bool do_prompt_file_name(::payload & payloadFile, string nIDSTitle, ::u32 lFlags, bool bOpenFileDialog, ::user::impact_system * ptemplate, ::user::document * pdocument);
      //virtual bool do_prompt_file_name(::payload& payloadFile, string nIDSTitle, ::u32 lFlags, bool bOpenFileDialog, ::user::impact_system* ptemplate, ::user::document* pdocument);
      //user virtual bool do_prompt_file_name(::payload& payloadFile, string nIDSTitle, ::u32 lFlags, bool bOpenFileDialog, ::user::impact_system* ptemplate, ::user::document* pdocument);


      virtual void process_message_filter(::i32 code, ::message::message * pmessage) override;


      virtual void DoWaitCursor(::i32 nCode) override; // 0 => restore, 1=> begin, -1=> end

      void _001PostTryCloseApplication() override;


      virtual void _001CloseApplication() override;


      virtual bool try_close_application() override;


      virtual bool can_close_application() override;


      virtual void close_application() override;


      virtual string get_license_id() override;


      void process_init() override;


      virtual string get_mutex_name_gen() override;


      //virtual ::user::interaction * user_interaction_from_oswindow(::windowing::window * pwindow);


      //virtual void hotplugin_host_starter_start_sync(const ::scoped_string & scopedstrCommandLine, ::apex::application* papp,
      //                                               hotplugin::host* phost, hotplugin::plugin* pplugin = nullptr) override;


      //virtual void hotplugin_host_host_starter_start_sync(const ::scoped_string & scopedstrCommandLine, ::apex::application* papp,
      //                                                    hotplugin::host* phost, hotplugin::plugin* pplugin = nullptr) override;


      //virtual bool is_local_data() override;

      class ::application_menu* application_menu() override;


      //virtual ::file::path appconfig_folder() override;


      //// void assert_ok() const override;
      //// void dump(dump_context & dumpcontext) const override;


      //virtual bool app_data_set(const ::atom & atom, stream & os);
      //virtual bool app_data_get(const ::atom & atom, stream & is);

      virtual bool app_data_set(const ::atom& atom, ::object& obj) override;


      virtual bool app_data_get(const ::atom& atom, ::object& obj) override;


      void install_message_routing(::channel* pchannel) override;


      virtual string dialog_box(const ::scoped_string & scopedstrMatter, ::property_set& propertyset) override;


      virtual void application_menu_update() override;


      //virtual string calc_data_key();


      //virtual void notify_changed(const ::atom & atom, const ::action_context & action_context);


      virtual ::file::path local_application_path() override;


      virtual ::file::path local_application_home_path() override;


      //virtual void destroy() override;


      //virtual void release_parents() override;
      ::property_object* parent_property_set_holder() const override;


      //virtual bool is_set_finish() const override;


      // virtual void on_change_theme() override;
      //
      //
      // virtual string get_theme() override;


      //virtual bool start_application(::request * prequest);


      //virtual void release_children() override;
      //virtual void merge_command_line(::create * pcommand);

      //   virtual void merge(::handler * phandler);

      //virtual void record(::create * pcommand);

      //virtual void on_event(::u64 u, ::particle * pparticle) override;
      //virtual ::pointer<::thread_toolset>create_thread_toolset(::enum_task_tool etool);


      //// ca2verses
      //// os_* functions generally
      //// reserves a lot of surprises from each
      //// operating system specific behavior
      //virtual void auto pmessageboxpayload = __initialize_new ::message_box_payload(::user::interaction_base * puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, ::callback callback = ::callback());

      //send(pmessageboxpayload);


      //virtual void ui_message_box(::user::interaction_base * puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, ::callback callback = ::callback());
      //virtual void ui_message_box_timeout(::user::interaction_base * puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const class ::time& timeTimeOut = time::infinite(), const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, ::callback callback = ::callback());


      //using ::platform::context::message_box;
      //virtual void message_box(::user::interaction_base * puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, ::callback callback = ::callback());
      //virtual void message_box_timeout(::user::interaction_base * puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const class ::time& timeTimeOut = time::infinite(), const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, ::callback callback = ::callback());


      virtual void on_file_new() override;


      virtual string title() override;


      virtual string_array_base get_categories() override;


      virtual void defer_create_keyboard() override;


      //virtual bool set_keyboard_layout(const ::scoped_string & scopedstrPath, const ::action_context & action_context);


      virtual bool enable_application_events(::particle* pparticle, bool bEnable) override;


       virtual bool is_equal_file_path(const ::file::path& path1, const ::file::path& path2) override;


      //virtual bool process_exception(const ::exception & e) override;


      void set_has_installer(bool bSet);


      //virtual ::file::path defer_process_path(::file::path path);
      //virtual ::file::path full_process_path(::file::path path);

      //virtual void DoWaitCursor(::i32 nCode); // 0 => restore, 1=> begin, -1=> end
      //virtual void show_wait_cursor(bool bShow = true);


      //virtual void process_message_filter(::i32 code,::message::message * pmessage) override;

      virtual void on_thread_on_idle(::thread * pthread, ::i32 lCount) override;


      virtual void app_set(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrValue) override;


      virtual string app_get(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrDefault = "") override;


      //virtual bool Ex2OnAppInstall();
      //virtual bool Ex2OnAppUninstall();

      //virtual bool on_application_menu_action(const ::scoped_string & scopedstrCommand);
      //virtual void _001CloseApplication();

      //virtual string get_license_id();

      virtual string get_version() override;


      //virtual ::pointer < ::interprocess::handler > create_interprocess_handler();

      //virtual void process_init();
      void process_term() override;


      //virtual void impl_process_init();
      //virtual void impl_init1();
      //virtual void impl_init2();
      //virtual void impl_init3();

      //virtual void impl_process_term();
      //virtual void impl_term1();
      //virtual void impl_term2();
      //virtual void impl_term3();

      //virtual void init1();
      //virtual void init2();
      //virtual void init3();

      void term1() override;


      void term2() override;


      void term3() override;


      virtual void init_task() override;


      //virtual void init_application();
      //virtual void term_application();
      virtual void term_task() override;


      //virtual void init_instance() override;
      void term_instance() override;


      //virtual void init();
      //virtual void term();

      virtual void notify_process_init() override;


      virtual void notify_init1() override;


      virtual void notify_init2() override;


      virtual void notify_init3() override;


      virtual void notify_term3() override;


      virtual void notify_term2() override;


      virtual void notify_term1() override;


      virtual void notify_process_term() override;


      // virtual bool is_installing();
      // virtual bool is_unstalling();

      //virtual string get_version();
      //virtual void     run() override;
      //virtual void     main() override;
      //virtual void     on_run();

      void on_before_launching() override;


      //virtual void os_native_bergedge_start();

      // virtual void pre_run();
      //virtual void application_pre_run();

      //virtual void on_pos_run_thread() override;
      //virtual void pos_run() override;
      //virtual void application_pos_run() override;


      //virtual bool InitApplication();
      //virtual void TermApplication();

      //virtual bool on_install();
      //virtual bool on_uninstall();

      virtual bool system_add_app_install(const ::scoped_string & scopedstrId, const ::scoped_string & scopedstrBuild) override;


      //virtual void TermThread(HINSTANCE hInstTerm);

      //virtual void SetCurrentHandles();

      //virtual void set_env_var(const string & payload,const string & value);
      //virtual itask get_thread_id();


      virtual bool _001OnDDECommand(const ::scoped_string & scopedstr) override;


      virtual void _001InitializeShellOpen() override;


      virtual void _001OnFileNew(::message::message* pmessage) override;


      virtual void get_temp_file_name_template(string& str, const ::scoped_string & scopedstrName, const ::scoped_string & scopedstrExtension,
                                               const ::scoped_string & scopedstrTemplate) override;


      virtual void get_temp_file_name(string& str, const ::scoped_string & scopedstrName, const ::scoped_string & scopedstrExtension) override;


      inline ::service_handler* service_handler() const { return m_pservicehandler; }

      //virtual void on_service_request(::request * prequest);

      //virtual bool is_running();

      //virtual string get_mutex_name_gen();


      void ___property_set_test_001();


      /// return true if this instance might continue execution
      /// bHandled true if some action was done in response to this ___new additional instance creation
      virtual void on_exclusive_instance_conflict(::request* prequest, bool& bHandled,
                                                  enum_exclusive_instance eexclusive, const ::scoped_string & scopedstrId) override;


      /// return true if this instance might continue execution
      /// bHandled true if some action was done in response to this ___new additional instance creation
      virtual void on_exclusive_instance_local_conflict(::request* prequest, bool& bHandled) override;


      /// return true if this instance might continue execution
/// bHandled true if some action was done in response to this ___new additional instance creation
      virtual void on_exclusive_instance_local_conflict_id(::request* prequest, bool& bHandled, const ::scoped_string & scopedstrId) override;


       virtual void on_exclusive_instance_global_conflict(::request* prequest, bool& bHandled) override;

      /// return true if the external additional instance might continue execution
      /// bHandled true if some action was done in response to the external aaa_memory_new additional instance creation
      virtual void on_additional_local_instance(bool& bHandled, const ::scoped_string & scopedstrModule, ::i32 iPid, const ::scoped_string & scopedstrCommandLine) override;


      virtual void on_new_instance(const ::scoped_string & scopedstrModule, const ::atom& idPid) override;


      virtual string get_local_mutex_id() override;


      virtual string get_global_mutex_id() override;


      //virtual ::pointer< ::parallelization::mutex > get_local_mutex();
      //virtual ::pointer< ::parallelization::mutex > get_global_mutex();

      virtual string get_local_mutex_name() override;


      virtual string get_local_id_mutex_name() override;


      virtual string get_global_mutex_name() override;


      virtual string get_global_id_mutex_name() override;


      virtual bool check_exclusive(bool& bHandled) override;


      virtual bool erase_exclusive(const ::scoped_string & scopedstrId) override;


      virtual bool exclusive_fails(const ::scoped_string & scopedstr, security_attributes* psecurityattributes = nullptr) override;


      virtual bool exclusive_erase(const ::scoped_string & scopedstr) override;


      virtual void release_exclusive() override;


      bool on_set_scalar(enum_scalar escalar, ::number::number number, ::i32 iFlags) override;


      ::number::number get_scalar_minimum(enum_scalar escalar) override;


      ::number::number get_scalar(enum_scalar escalar) override;


      ::number::number get_scalar_maximum(enum_scalar escalar) override;


      //bool safe_is_running();


      //virtual void on_request(::request * prequest) override;

      // name by Mummi (Japanese -> Guddo : from English : Good, ca2 interpretation : Goods).
      // get/set serializables to user directory
      //template < typename TYPE >
      //bool gudo_get(const ::scoped_string & scopedstrKey, TYPE & t);

      //template < typename TYPE >
      //bool gudo_set(const ::scoped_string & scopedstrKey, const TYPE & t);


      //virtual bool assert_user_logged_in();

      void request(::request* prequest) override;


      //virtual void call_request(::request * prequest) override;


      //virtual void process_message(::user::message * base) override;

      virtual void message_handler(::message::message* pmessage) override;


      virtual string http_get_locale_schema(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrLocale,
                                            const ::scoped_string & scopedstrSchema) override;


      //virtual void on_update_matter_locator() override;

      virtual bool platform_open_by_file_extension(::collection::index iEdge, const ::scoped_string & scopedstrPathName,
                                                   ::request* prequest = nullptr) override;


      virtual bool platform_open_by_file_extension(::collection::index iEdge, ::request* prequest) override;




      //#if !defined(LINUX)
      //
      //      virtual bool os_on_start_application();
      //
      //#endif

      DECLARE_MESSAGE_HANDLER(on_message_app_exit);


      DECLARE_MESSAGE_HANDLER(on_message_close);


      DECLARE_MESSAGE_HANDLER(on_command_display_about);


      bool handle_command(const ::atom & atom, ::user::activation_token * puseractivationtoken) override;

      // //virtual bool _001OnAgreeExit();


      //virtual void request_exit_application();
      //virtual void can_exit_application();
      void exit_application() override;


      //virtual void _001FranceExit();


      //virtual string lstr(const ::atom & atom, const ::scoped_string & scopedstrDefault = "") override;


      //virtual bool do_install();
      //virtual bool do_uninstall();


      //void request(::create * pcommand) override;
      //void on_create(::request * prequest) override;

      void post_request(::request* prequest) override;

      //      virtual void dispatch_user_message(::user::message * pusermessage);

      //virtual void throw_not_installed();

      //virtual void play_audio(::payload payloadFile, bool bSynch = false);

      virtual void post_critical_error_message(const ::scoped_string & scopedstrMessage, bool bShowLog = true) override;


      virtual void show_critical_error_log() override;


      virtual string get_app_user_friendly_task_bar_name() override;


      //void signal(::signal * psignal) override;
      //void handle(::topic * ptopic, ::handler_context * phandlercontext) override;

      //virtual bool compress_ungz(::file::file * pfileUncompressed, ::file::file * pfileCompressed);

      //virtual bool compress_gz(::file::file * pfileCompressed, ::file::file * pfileUncompressed, ::i32 iLevel = 6);

      //virtual void interactive_credentials(::account::credentials * pcredentials) override;

      virtual ::file::path get_executable_path() override;


      virtual string get_executable_extension() override;


      virtual string get_executable_title() override;


      virtual string get_executable_appid() override;


      virtual bool on_open_document_file(::payload payloadFile) override;


      virtual string get_app_id(string wstr) override;


      virtual void install_trace(const ::scoped_string & scopedstr) override;


      virtual void install_trace(::f64 dRate) override;


       //virtual void register_application_as_spa_file_type_handler() override;

      //virtual bool low_is_app_app_admin_running(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration);
      //virtual void defer_start_program_files_app_app_admin(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration);
      // virtual void start_program_files_app_app_admin(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration);


      virtual bool keyboard_focus_is_focusable(const ::user::interaction_base* pue) override;


      virtual bool keyboard_focus_OnSetFocus(::user::interaction_base* pue) override;


      //virtual ::user::interaction * main_window();

      //         virtual ::pointer<::user::message>get_message_base(MESSAGE * pmsg) override;


      //virtual bool get_frame(::pointer<::user::interaction>& pinteraction);
      //virtual void add_frame(::user::interaction * puserinteraction);
      //virtual void erase_frame(::user::interaction * puserinteraction);

      virtual void send_message_to_windows(::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam) override; // with tbs in <3

      virtual void route_message_to_windows(::message::message* pmessage) override; // with tbs in <3


      virtual void send_language_change_message() override;


      // apex commented
      //virtual LPWAVEOUT waveout_open(::i32 iChannel, LPAUDIOFORMAT pformat, LPWAVEOUT_CALLBACK pcallback);


      virtual string preferred_experience() override;


      // user virtual ::user::document * place_hold(::user::interaction * pinteraction);


      virtual void post_message(::user::enum_message eusermessage, ::wparam wparam = {}, ::lparam lparam = {}) override;


      //virtual ::image::icon * set_icon(object * pparticle, ::image::icon * picon, bool bBigIcon);

      //virtual ::image::icon * get_icon(object * pparticle, bool bBigIcon) const;

      //virtual void handle(::topic * ptopic, ::handler_context * phandlercontext);


      //      virtual ::account::user * get_user(::file::path pathUrl = nullptr, bool bFetch = false, bool bInteractive = true);
      //
      ////      virtual ::account::user * interactive_get_user(::file::path pathUrl = nullptr);
      //
      //      virtual ::account::user * noninteractive_get_user(::file::path pathUrl = nullptr);

      //virtual void on_initial_frame_position(::user::frame_interaction * pframe);

      //virtual void on_graphics_ready();

      //virtual ::platform::type user_default_controltype_to_typeinfo(::user::enum_control_type econtroltype);
      // apex commented
      //virtual ::platform::type control_type_from_id(const ::atom & atom, ::user::enum_control_type & econtroltype);


      //virtual ::atom translate_property_id(const ::atom & atom) override;
      //virtual property fetch_property(const ::atom & atom) override;

      //virtual void get_time(micro_time * pmicrotime);


      virtual void close(::enum_exit eexit) override;


      //user virtual ::pointer<::user::document>defer_create_impact(const ::scoped_string & scopedstrImpact, ::user::interaction * puiParent, e_window_flag ewindowflag, const ::atom & atom = nullptr);


      virtual void HideApplication() override;


      //virtual void initialize(::particle * pparticle) override;

      //virtual void process_init() override;

      //virtual void init1() override; // first initialization
      //virtual void init2() override; // second initialization
      //virtual void init3() override; // third initialization and so on...

      //virtual void init() override; // last initialization

      //virtual void bergedge_start();
      //virtual void os_native_bergedge_start() override;

      //virtual void term_application() override;

      //virtual void term() override;

      //virtual void     main() override;

      //virtual ::application * get_app() const override;


      //virtual ::u32 guess_code_page(const ::scoped_string & scopedstr);

      //virtual ::i32 _sync_message_box(::user::interaction_base* puiOwner, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, ::u32 fuStyle) override;


      virtual void pre_translate_message(::message::message* pmessage) override;


      //virtual void install_message_routing(::channel* pchannel) override;


      //virtual void EnableShellOpen();


      //virtual void _001CloseApplication() override;


      //user virtual void on_create_split_impact(::user::split_impact* pimpact);


      //virtual ::platform::type control_type_from_id(const ::atom& atom, ::user::enum_control_type& econtroltype) override;


      // virtual bool base_support();

      //virtual string sync_message_box(const ::scoped_string & scopedstrMatter,::property_set & propertyset) override;


      //virtual ::pointer<::user::interaction>uie_from_point(const ::i32_point& point);

      //virtual bool on_application_menu_action(const ::scoped_string & scopedstrCommand) override;

      //virtual bool on_install() override;
      //virtual bool on_uninstall() override;
      virtual bool on_run_install() override;


      virtual bool on_run_uninstall() override;


      DECLARE_MESSAGE_HANDLER(on_application_signal);


      DECLARE_MESSAGE_HANDLER(_001OnSwitchContextTheme);


      // open named file, trying to match a regsitered
      // document template to it.
      //virtual void on_request(::create* pcreate) override;

      //for implementation
      virtual bool on_idle(::i32 lCount) override; // return true if more idle processing
      virtual void process_window_procedure_exception(const ::exception& e, ::message::message* pmessage) override;


      //      void EnableModelessEx(bool bEnable);
      ////#ifdef WINDOWS
      ////      HENHMETAFILE LoadEnhMetaFile(::u32 uResource);
      ////#endif
      //      bool GetResourceData(::u32 nID, const ::scoped_string & scopedstrType, memory& storage);

      //#ifdef WINDOWS
      //      virtual bool OnMessageWindowMessage(MESSAGE * pmsg);
      //
      //#elif defined(LINUX)
      //      virtual bool OnX11WindowMessage(void* pev);
      //#endif

      //bool CreateFileFromRawResource(::u32 nID, const ::scoped_string & scopedstrType, const ::scoped_string & scopedstrFilePath);

      //virtual LRESULT GetPaintMsgProc(::i32 nCode, WPARAM wParam, LPARAM lParam);


      //void OnUpdateRecentFileMenu(::message::command* pcommand);

      //virtual void send_app_language_changed();
      void route_command(::message::command* pcommand, bool bRouteToKeyDescendant = false) override;


      //virtual pointer< ::extended::future < ::conversation > > message_box(::user::interaction * puserinteraction, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const ::user::e_message_box & emessagebox = ::user::e_message_box_ok) override;
      //virtual ::enum_dialog_result message_box_timeout(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle = nullptr, const class time & timeTimeout = ::time::infinite(), const ::user::e_message_box & emessagebox = ::user::e_message_box_ok, const ::future & future = ::future()) override;


      //void EnableHtmlHelp();


      //virtual ::i32 sync_message_box_timeout(::user::interaction_base * puiOwner,::payload payload, const ::scoped_string & scopedstrTitle, class ::time timeTimeout,::u32 fuStyle = ::user::e_message_box_ok) override;
      //virtual ::i32 sync_message_box(::user::interaction_base * puiOwner,const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, ::u32 fuStyle = ::user::e_message_box_ok) override;


      //bool on_exclusive_instance_conflict(bool & bHandled, enum_exclusive_instance eexclusive, const ::scoped_string & scopedstrId) override;

      //virtual bool process_exception(const ::exception & e) override;

      //virtual bool on_uninstall() override;

      //virtual bool on_install() override;


      //::user::document* place_hold(::user::interaction* pinteraction) override;


      //virtual bool on_install() override;
      //virtual bool on_application_menu_action(const ::scoped_string & scopedstrCommand) override;


      //virtual ::pointer<::user::menu_interaction>create_menu_button(::user::style_pointer & pstyle,::menu::item * pitem) override;

      // set regsitry key name to be used by application's
      // profile member functions; prevents writing to an INI spfile->
      //void SetRegistryKey(const ::scoped_string & scopedstrRegistryKey);

      //void SetRegistryKey(::u32 nIDRegistryKey);


      //void RegisterShellFileTypes(bool bCompat = false);

      //// call after all doc templates are registered
      //void UnregisterShellFileTypes();

      //
      //#ifdef WINDOWS
      //      // Printer DC Setup routine, 'struct tagPD' is a PRINTDLG structure.
      //      void SelectPrinter(HANDLE hDevNames, HANDLE hDevMode, bool bFreeOld = true);
      //#endif

      // create a DC for the system default printer.
      //::draw2d::graphics* CreatePrinterDC();


      //   bool GetPrinterDeviceDefaults(PRINTDLG* pPrintDlg);

      // run this cast as an embedded object.
      //bool RunEmbedded();

      // run this cast as an OLE automation server.
      //bool RunAutomated();

      // Parse the command line for stock options and commands.
      //   void ParseCommandLine(CCommandLineInfo& rCmdInfo);

      // React to a shell-issued command line directive.
      //   bool ProcessShellCommand(CCommandLineInfo& rCmdInfo);

      // Overridables


      // exiting
      virtual bool save_all_modified() override; // save before exit
      //virtual void HideApplication() override;
      //virtual void close(::apex::e_end eend) override; // close documents before exiting

      // Advanced: to override message boxes and other hooks
      //virtual ::i32 DoMessageBox(const ::scoped_string & scopedstrPrompt,::u32 nType,::u32 nIDPrompt);


      // Advanced: process async DDE request
      //virtual bool OnDDECommand(LPWSTR pszCommand);

      void _001OnFileNew() override;


      void on_file_open() override;


      virtual bool does_launch_window_on_startup() override;


      virtual bool activate_app() override;


      virtual void initialize_contextualized_theme() override;


      virtual bool get_fs_size(string& strSize, const ::scoped_string & scopedstrPath, bool& bPending) override;


      virtual bool get_fs_size(::i64& i64Size, const ::scoped_string & scopedstrPath, bool& bPending) override;


      virtual void set_title(const ::scoped_string & scopedstrTitle) override;


      void update_app_interest();


      void ensure_app_interest();


      //      virtual ::pointer<::apex::application>create_platform(::apex::session* psession);


      virtual ::pointer<::progress::real> show_progress(::user::interaction* puiParent, const ::scoped_string & scopedstrTitle,
                                                        ::collection::count iProgressCount) override;


      void userfs_init1() override;


      void userfs_process_init() override;


      void data_on_after_change(::database::client* pclient, const ::scoped_string& scopedstr,
                                ::topic* ptopic) override;


      void report_error(const ::exception& e, const ::user::e_message_box & emessagebox, const ::scoped_string & scopedstrTopic) override;


      void create_impact_system() override;


      void on_song_added(const ::scoped_string & scopedstr) override;


      //string get_visual_studio_build();


      virtual string sound_path(const ::scoped_string & scopedstr) override;


      virtual string get_default_playlist_path() override;


      virtual string as_string(const ::payload& payload) override;

#if defined(LINUX) || defined(__BSD__) || defined(__SUNOS__)

      virtual string get_wm_class() const override;

#endif


      virtual void on_create_app_shortcut() override;


      virtual void create_app_shortcut() override;


      virtual class ::networking::application* networking_application(
         ::networking::application_handler* papplicationhandlerCreateNetworkApplication = nullptr) override;


      virtual void create_networking_application(const ::scoped_string& scopedstrHostName,
                                                 ::networking::application_handler*
                                                 papplicationhandlerCreateNetworkApplication = nullptr) override;

      void did_pick_document_at_url(const ::scoped_string & scopedstrUrl) override;

      ::e_status on_html_response(::networking::application_socket* psocket, ::string& strHtml, const ::scoped_string & scopedstrUrl,
                                  const ::property_set& setPost) override;


      bool _handle_uri(const ::scoped_string & scopedstrUri) override;


      //bool on_interprocess_handle(const ::scoped_string & scopedstrUri) override;

      
      using ::channel::on_command;
      bool on_command_final(const ::atom& atom, ::user::activation_token * puseractivationtoken) override;


      void on_request(::request * prequest) override;


   };


} // namespace apex
