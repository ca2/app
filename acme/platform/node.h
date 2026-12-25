//
// Created by camilo on 19/01/2021. <33TBS!!
//

//
// Created by camilo on 19/01/2021. <3-<3ThomasBS!!
//

// Created by camilo on 2021-03-21 18:11 <3ThomasBS_!!
#pragma once


#include "acme/platform/node_acme.h"
#include "acme/platform/node_apex.h"
#include "acme/platform/node_aqua.h"
#include "acme/platform/node_aura.h"


namespace platform
{


   class CLASS_DECL_ACME node :
      virtual public ::acme::shell,
      virtual public ::platform::acme_node_layer_t,
      virtual public ::platform::apex_node_layer_t,
      virtual public ::platform::aqua_node_layer_t,
      virtual public ::platform::aura_node_layer_t,
      virtual public ::platform::acme_node_layer,
      virtual public ::platform::apex_node_layer,
      virtual public ::platform::aqua_node_layer,
      virtual public ::platform::aura_node_layer
   {
   public:

   //       bool                          m_bDropboxCalculated;
   //       bool                          m_bDropbox;
   //       ::file::path                  m_pathDropbox;
   //
   //
   //       bool                          m_bOneDriveCalculated;
   //       bool                          m_bOneDrive;
   //       ::file::path                  m_pathOneDrive;
   //
   // protected:
   //
   //
   //
   //
   // //::procedure_array            m_routineaPost;
   //
   //
   // public:
   //
   //
   //    union
   //    {
   //
   //       ::u64                                              m_uNodeFlags;
   //
   //       bool                                               m_bHasNodePostedSystemInitialRequest : 1;
   //
   //    };
   //
   //    htask                                               m_htaskSystem;
   //    ::apex::node *                                        m_papexnode;
   //    ::aura::node *                                        m_pauranode;
   //
   //    ::acme_posix::node *                                  m_pAcmePosix;
   //    ::apex_posix::node *                                  m_pApexPosix;
   //    ::aura_posix::node *                                  m_pAuraPosix;
   //
   //    :: IDENTIFIER_SUFFIX_OPERATING_SYSTEM(acme_)::node *  m_pAcmePlatform;
   //    :: IDENTIFIER_SUFFIX_OPERATING_SYSTEM(apex_)::node *  m_pApexPlatform;
   //    :: IDENTIFIER_SUFFIX_OPERATING_SYSTEM(aura_)::node *  m_pAuraPlatform;
   //
   //
   //    //::particle_pointer                              m_pparticleQuit;
   //
   //
   //    //::particle_pointer                              m_pparticleStandardIOSynchronization;
   //
   //
   //    bool                                                  m_bCallStackInitialized;
   //    bool                                                  m_bUpdateCallStack;
   //
   //
   //    string                                                m_strTheme;
   //    string                                                m_strIconTheme;
   //
   //    map_base < enum_character_set, ::string >                  m_mapCharacterSetDefaultSampleText;
   //    string_map_base < enum_character_set >                     m_mapCharacterSetEnum;
   //
   //    ::os_theme_colors *                                   m_pthemecolors;
   //
   //    //:: IDENTIFIER_PREFIX_OPERATING_SYSTEM(_node)::node *  m_pNode;
   //
   //
   //    //::windowing_win32::node *                             m_pWindowingWin32Node;
   //    //::windowing_universal_windows::node *                 m_pWindowingUniversalWindowsNode;
   //
   //
   //    //::windowing_x11::node *                               m_pNodeX11;
   //    //::windowing_xcb::node *                               m_pNodeXcb;
   //    ::node_gtk3::node *                                   m_pNodeGtk3;
   //    ::node_gtk4::node *                                   m_pNodeGtk4;
   //    ::node_gtk_based::node *                              m_pNodeGtkBased;
   //    ::node_kde5::node *                                   m_pNodeKDE5;
   //    ::node_kde6::node *                                   m_pNodeKDE6;
   //    ::node_xfce::node *                                   m_pNodeXfce;
   //    ::operating_ambient_gtk_based::node *               m_pNodeDesktopEnvironmentGtkBased;
   //    ::desktop_environment_kde::node *                     m_pNodeDesktopEnvironmentKDE;
   //    ::desktop_environment_xfce::node *                    m_pNodeDesktopEnvironmentXfce;
   //
   //    //bool                                                m_bUserDarkMode;
   //
   //    //bool                                                  m_bOperatingSystemDarkMode;
   //    //::i32                                                   m_iWeatherDarkness;
   //    ::file::path                                          m_pathModule;
   //
   //
   //    enum_application_capability_array                     m_eapplicationcapabilitya;
   //    string_map_base < ::pointer<::acme::exclusive > >          m_mapExclusive;
      struct font_t
      {
         ::file::path m_path;

 };
      ::string_map_base < font_t > m_mapFont;

      node();
      ~node() override;


#ifdef _DEBUG

      ::i64 increment_reference_count() override;
      ::i64 decrement_reference_count() override;

#endif

      virtual ::string get_file_type_identifier(const ::file::path & path) override;


      virtual void call_async(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, bool bPrivileged, ::u32 * puiPid = nullptr) override;
      virtual void call_sync(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, const class time & timeTimeout, ::property_set & set, ::i32 * piExitCode) override;


      virtual ::process_identifier_array module_list_file_processes_identifiers(const ::scoped_string & scopedstr) override;

      virtual void defer_add_to_system_recent_file_list(const ::file::path& pathRecentFile);
      virtual ::enum_id key_command(const ::user::e_key & ekey) override;
      //idaPid = pnode->(path, false);


      //virtual ::particle_pointer create_mutex() override;


      virtual void initialize(::particle * pparticle) override;

      virtual void node_application_on_status(const_char_pointer pszStatus, void * p = nullptr, ::i64 hi = 0) override;
      //virtual ::particle_pointer create_quit_particle(::pointer<::platform::node>& pnode);

      //virtual ::particle_pointer create_quit_particle();
      virtual ::file::path get_default_base_integration_folder() override;


      ///virtual void implement(::pointer<::platform::node>& pnode, ::pointer<::platform::system> & psystem);

      //virtual void _001NodeMain();
      void node_main() override;
      void node_implement_main() override;


      void on_app_activated(::user::activation_token * puseractivationtoken) override;

      void on_system_main() override;


      void start_application(::pointer<::platform::node> & pnode) override;


      //void acme_application_main(::platform::system * psystem) override;
      void _will_finish_launching() override;
      
      void _did_finish_launching() override;

      //virtual void element_quit_post_quit();


      string audio_get_default_implementation_name() override;
      string multimedia_audio_get_default_implementation_name() override;
      string multimedia_audio_mixer_get_default_implementation_name() override;
      string veriwell_multimedia_music_midi_get_default_implementation_name() override;


      virtual void defer_register_server_library(const ::platform::uuid & uuid, const ::file::path & path);
      virtual void defer_unregister_server_library(const ::platform::uuid & uuid, const ::file::path & path);
      virtual bool is_server_library_registered(::file::path & path, const ::platform::uuid & uuid);


      void _launch_macos_app(const ::scoped_string & scopedstrAppFolder) override;

      void _launch_macos_app_args(const ::scoped_string & scopedstrAppFolder, const ::scoped_string & scopedstrArgs) override;

      void on_initialize_particle() override;

      void initialize_memory_counter() override;

      void system_main() override;

      void reboot() override;

      void defer_show_system_menu(::user::mouse * pmouse) override;
      void install_crash_dump_reporting(const ::scoped_string & scopedstrModuleNameWithTheExeExtension) override;


      ::file::path module_path_source() override;
      //virtual ::file::path module_path_seed();
      //virtual ::file::path module_path_origin();
      //::file::path update_module_path();


      ::pointer < ::parallelization::mutex > create_named_mutex(::particle * pparticleContext, bool bInitiallyOwn, const_char_pointer pszName, security_attributes * psecurityattributes);


      ::pointer < ::parallelization::mutex > create_local_named_mutex(::particle * pparticleContext, bool bInitiallyOwned, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes = nullptr) override;
      ::pointer < ::parallelization::mutex > create_global_named_mutex(::particle * pparticleContext, bool bInitiallyOwned, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes = nullptr) override;


      ::pointer < ::parallelization::mutex > open_local_named_mutex(::particle * pparticleContext, const ::scoped_string & scopedstrName) override;
      ::pointer < ::parallelization::mutex > open_global_named_mutex(::particle * pparticleContext, const ::scoped_string & scopedstrName) override;


      ::pointer < ::parallelization::mutex > get_install_mutex(::particle * pparticleContext, const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrSuffix) override;

      ::pointer < ::acme::exclusive > _get_exclusive(::particle * pparticleContext, const ::scoped_string & scopedstrName, ::security_attributes * psecurityattributes = nullptr) override;

      ::pointer < ::acme::exclusive > get_exclusive(::particle * pparticleContext, const ::scoped_string & scopedstrName, ::security_attributes * psecurityattributes = nullptr) override;

      bool erase_exclusive(const ::scoped_string & scopedstrName) override;

      void release_exclusive() override;

      bool exclusive_fails(::particle * pparticleContext, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes = nullptr) override;


      string app_id_to_app_name(const ::scoped_string & scopedstrAppId) override;
      string app_id_to_executable_name(const ::scoped_string & scopedstrAppId) override;


      bool is_application_installed(const ::file::path& pathExe, const ::scoped_string & scopedstrAppId, string& strBuild, const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration, const ::scoped_string & scopedstrLocale, const ::scoped_string & scopedstrSchema) override;
      void set_application_installed(const ::file::path& pathExe, const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrBuild, const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration, const ::scoped_string & scopedstrLocale, const ::scoped_string & scopedstrSchema) override;


      ::file::path application_installer_folder(const ::file::path& pathExe, const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration, const ::scoped_string & scopedstrLocale, const ::scoped_string & scopedstrSchema) override;
      ::file::path get_application_path(const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration) override;


      ::file::path get_last_run_application_path_file(const ::scoped_string & scopedstrAppId) override;
      ::file::path get_last_run_application_path(const ::scoped_string & scopedstrAppId) override;
      void  set_last_run_application_path(const ::scoped_string & scopedstrAppId) override;


      virtual ::file::path _module_path() override;

      //virtual void do_windowing_system_factory();


      //virtual bool memory_counter_on();

      //virtual ::file::path memory_counter_base_path();

      virtual void datetime_to_file_time(::file_time_t* pfile_time, const ::earth::time& time) override;



      virtual ::i32 node_init_check(::i32 * pi, char_pointer ** ppz) override;

      virtual void start_node() override;

      virtual void install_sigchld_handler() override;

      // virtual ::color::color get_system_color(enum_system_color esystemcolor);
      //
      // //virtual bool dark_mode() const;
      //
      // virtual ::os_theme_colors * _new_os_theme_colors();
      //
      // virtual ::os_theme_colors * _get_os_theme_colors();
      //
      // virtual void _fill_os_theme_colors(::os_theme_colors * pthemecolors);
      //
      // virtual void _set_os_theme_colors(::os_theme_colors * pthemecolors);
      //
      // virtual void _del_os_theme_colors(::os_theme_colors * pthemecolors);
      //
      // virtual void _term_os_theme_colors();

//      virtual ::i32 get_simple_ui_darkness();

//      virtual void set_simple_ui_darkness(::i32 iWeatherDarkness);

      //virtual void set_dark_mode(bool bDark);

      // virtual void fetch_user_color();
      //
      // virtual void _fetch_user_color();

      //virtual void on_operating_system_user_theme_change();

      //virtual void on_operating_system_user_color_change();

      //virtual void on_operating_system_font_list_change();

      //virtual string os_get_user_theme();

      //virtual void os_set_user_theme(const ::scoped_string & scopedstrUserTheme);

      //virtual void os_process_user_theme(const ::scoped_string & scopedstrTheme);

      //virtual void os_process_user_icon_theme(const ::scoped_string & scopedstrIconTheme);

      virtual string get_file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize) override;

      virtual string get_file_content_type(const ::scoped_string & scopedstrPath) override;

      virtual ::i32 os_launch_uri(const ::scoped_string & scopedstrUri, char_pointer pszError = NULL, ::i32 iBufferSize = 0) override;

      //virtual void enable_wallpaper_change_notification() override;

      virtual bool has_xcb() override;

      virtual void * get_os_xcb_connection() override;

      virtual bool is_wayland() override;

      void user_send(const ::procedure & procedure) override;
      void user_post(const ::procedure & procedure) override;
      void main_send(const ::procedure & procedure) override;
      void main_post(const ::procedure & procedure) override;

      //virtual void _user_send(::subparticle * psubparticle) override;
      //virtual void _user_post(::subparticle * psubparticle) override;

      //void post_procedure(const ::procedure & procedure) override;

      //void send_procedure(const ::procedure & procedure) override;

      virtual void defer_do_main_tasks() override;

      //virtual void user_post_quit() override;

      //virtual void node_quit();

      virtual bool should_launch_on_node(::topic * ptopic) override;

      virtual bool defer_launch_on_node(::topic * ptopic) override;

      virtual bool launch_on_node(::topic * ptopic) override;


      virtual string get_user_name() override;


      virtual void set_console_colors(::u32 dwScreenColors, ::u32 dwPopupColors, ::u32 dwWindowAlpha) override;


      virtual void browse_for_folder(::file::path & pathFolder) override;
      virtual void browse_for_file(::file::path & path) override;


      virtual ::f64 get_time_zone() override;


      virtual string font_name(enum_font efont) override;


      //virtual string font_name(enum_operating_system eoperatingsystem, ::i32 iVariant, enum_font efont);


      virtual string file_memory_map_path_from_name(const ::scoped_string & scopedstrName) override;

      ///virtual enum_operating_system get_operating_system() const override;

      virtual void launch_app(const ::scoped_string & scopedstr, const_char_pointer *argv, ::i32 iFlags) override;

      virtual ::file::path get_executable_path_by_app_id(const ::scoped_string & scopedstrAppId, bool bSingleExecutableVersion) override;
      virtual ::file::path get_executable_path_by_app_id(const ::scoped_string & scopedstrRepos, const ::scoped_string & scopedstrApp, bool bSingleExecutableVersion) override;
      virtual void launch_app_by_app_id(const ::scoped_string & scopedstrAppId, bool bSingleExecutableVersion) override;

      virtual ::process_identifier create_process(const ::scoped_string & scopedstrCommandLine) override;

      virtual void run_silent(const ::scoped_string & scopedstrFunct, const ::scoped_string & scopedstrstrParams) override;

      virtual ::file::path_array_base process_identifier_modules_paths(::process_identifier processidentifier) override;

      virtual ::file::path_array_base modules_paths() override;

      virtual bool load_modules_diff(string_array_base& straOld, string_array_base& straNew, const ::scoped_string & scopedstrExceptDir) override;

      virtual ::process_identifier_array processes_identifiers() override;

      virtual ::process_identifier_array module_path_processes_identifiers(const ::scoped_string & scopedstrModulePath, bool bModuleNameIsPropertyFormatted) override;

      virtual ::file::path process_identifier_module_path(::process_identifier processidentifier) override;

      virtual string process_identifier_command_line(::process_identifier processidentifier) override;

      //virtual bool is_shared_library_busy(::process_identifier processidentifier, const string_array_base& stra);

      //virtual bool is_shared_library_busy(const string_array_base& stra);

      virtual bool process_contains_module(string& strImage, ::process_identifier processidentifier, const ::scoped_string & scopedstrLibrary) override;

      virtual ::process_identifier_array shared_library_process(string_array_base& straProcesses, const ::scoped_string & scopedstrLibrary) override;

      virtual bool is_process_running(::process_identifier processidentifier) override;

      virtual string get_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable) override;

      virtual string expand_environment_variables(const ::scoped_string & scopedstr) override;

      virtual void set_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable, const ::scoped_string& scopedstrValue) override;

      virtual void unset_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable) override;

      virtual string get_user_language() override;


      virtual ::pointer < security_attributes > get_application_exclusivity_security_attributes() override;

      //virtual void register_spa_file_type(const ::scoped_string & scopedstrAppIdHandler) override;

      //virtual bool low_is_app_app_admin_running(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration) override;
      //virtual void defer_start_program_files_app_app_admin(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration) override;
      // virtual void start_program_files_app_app_admin(const ::scoped_string& scopedstrPlatform, const ::scoped_string& scopedstrConfiguration) override;

      virtual void get_folder_path_from_user(::file::path & pathFolder) override;


      //virtual ::string expand_environment_variables(const ::scoped_string & scopedstr);

      virtual ::file::path command_find_path(const ::scoped_string & scopedstrCommand) override;



      virtual void launch_application(::particle * pparticle, const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrParams, ::i32 iBitCount) override;


       virtual void shell_open(const ::file::path & path, const ::scoped_string & scopedstrParams = "", const ::file::path & pathFolder = {}) override;
      //virtual void open_url(const ::scoped_string & scopedstrUrl);


      virtual void shell_execute_async(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, const ::file::path& pathWorkingDirectory = {}) override;
      virtual ::i32 shell_execute_sync(const ::scoped_string& scopedstrFile, const ::scoped_string& scopedstrParams, const class time& timeTimeout = 1_minute, const ::file::path& pathWorkingDirectory = {}) override;

      virtual void root_execute_async(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, const ::file::path& pathWorkingDirectory = {}) override;
      virtual ::i32 root_execute_sync(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, const class time & timeTimeout = 1_minute, const ::file::path& pathWorkingDirectory = {}) override;


      virtual void on_start_system() override;


      virtual void create_app_shortcut(::platform::application * papplication) override;


      virtual void report_exception_to_user(::particle* pparticle, ::exception& exception, const ::scoped_string & scopedstrMoreDetails) override;


      virtual void shell_launch(const ::scoped_string & scopedstrAppId) override;


      virtual bool has_application_capability(::enum_application_capability ecapability) const override;
      virtual void add_application_capability(const ::enum_application_capability_array& ecapabilitya) override;
      virtual void on_change_application_capability() override;


      virtual string get_local_mutex_name(const ::scoped_string & scopedstrAppId) override;
      virtual string get_local_id_mutex_name(const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrId) override;
      virtual string get_global_mutex_name(const ::scoped_string & scopedstrAppId) override;
       virtual string get_global_id_mutex_name(const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrId) override;




//      virtual ::string get_call_stack();


      virtual ::process_identifier current_process_identifier() override;


      virtual bool stdin_has_input_events() override;
      virtual void flush_stdin_input_events() override;
      virtual void flush_stdin() override;


      virtual void defer_update_call_stack() override;
//#if defined(__ANDROID__)
//      virtual string unwind_call_stack(const ::scoped_string & scopedstrFormat = call_stack_default_format(), ::i32 iSkip = CALLSTACK_DEFAULT_SKIP_TRIGGER, ::i32 iCount = -1);
//#else
      ::i32 get_call_stack_default_frame_count() override;
      void get_call_stack_frames(void ** stack, ::i32 & frame_count) override;
      string get_call_stack_trace(const ::scoped_string & scopedstrFormat = call_stack_default_format(), ::i32 iSkip = CALLSTACK_DEFAULT_SKIP_TRIGGER, void * caller_address = nullptr, ::i32 iCount = -1) override;

      string get_call_stack_trace(void ** stack, ::i32 frame_count, const ::scoped_string& scopedstrFormat = call_stack_default_format(), ::i32 iSkip = CALLSTACK_DEFAULT_SKIP_TRIGGER, void* caller_address = nullptr, ::i32 iCount = -1) override;
//#endif
      string _get_call_stack_trace(const ::scoped_string & scopedstrFormat = call_stack_default_format(), ::i32 iSkip = CALLSTACK_DEFAULT_SKIP_TRIGGER, void * caller_address = nullptr, ::i32 iCount = -1) override;

      string _get_call_stack_trace(void ** stack, ::i32 frame_count, const ::scoped_string& scopedstrFormat = call_stack_default_format(), ::i32 iSkip = CALLSTACK_DEFAULT_SKIP_TRIGGER, void* caller_address = nullptr, ::i32 iCount = -1) override;




      virtual ::string get_command_line() override;


      //virtual ::pointer<::acme::exclusive> get_exclusive(const ::scoped_string & scopedstr, const security_attributes & securityattributes = nullptr);


      virtual ::i32 get_current_processor_index() override;
      virtual ::i32 get_current_process_maximum_affinity() override;
      virtual ::i32 get_current_process_affinity_order() override;
      virtual ::u64 translate_processor_affinity(::i32 i) override;

      //CLASS_DECL_ACME string expand_env(const ::scoped_string & scopedstr);
      //CLASS_DECL_ACME string xxxget_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable);
      //CLASS_DECL_ACME string ca2_command_line();


      //virtual ::i32 process_get_status();
      //virtual void process_set_status(::i32 iStatus);
      //virtual ::i32 * process_get_pargc();
      //virtual ::i32 process_get_argc();


      virtual bool set_process_priority(::enum_priority epriority) override;




      //virtual string time_binary_platform(const ::scoped_string & scopedstrPlatform);






//
//#if !defined(UNIVERSAL_WINDOWS)
//
//      //virtual ::i32 call_async(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, bool bPrivileged, ::u32 * puiPid = nullptr);
//
//      typedef ::i32 CALLSYNCONRETRY(::i32 iTry, uptr dwParam);
//
//      typedef CALLSYNCONRETRY * PFNCALLSYNCONRETRY;
//
//      //CLASS_DECL_ACME ::u32 call_sync(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, const class time & timeTimeout, ::property_set & set);
//
//#endif


//#if !defined(UNIVERSAL_WINDOWS) && !defined(LINUX) && !defined(__APPLE__) && !defined(__ANDROID__)
//
//
//      //virtual ::i32 get_current_processor_index();
//
//      //virtual ::i32 get_current_process_maximum_affinity();
//
//      //virtual ::i32 get_current_process_affinity_order();
//
//
//#endif


      //virtual string expand_env(const ::scoped_string & scopedstr);

      //CLASS_DECL_ACME string consume_command_line_parameter(const ::scoped_string & scopedstrCommandLine, const ::string * & pszEndPtr);
      //CLASS_DECL_ACME bool is_command_line_parameter_true(string& strValue, const ::scoped_string & scopedstrCommandLine, const ::scoped_string & scopedstrParam, bool bDefault = false);
      //CLASS_DECL_ACME bool get_command_line_parameter(string & strValue, const ::scoped_string & scopedstrCommandLine, const ::scoped_string & scopedstrParam);
      //CLASS_DECL_ACME bool get_command_line_parameter(string & strValue, const ::scoped_string & scopedstrCommandLine, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDefault);
      //CLASS_DECL_ACME string get_command_line_parameter(const ::scoped_string & scopedstrCommandLine, const ::scoped_string & scopedstrParam);


      //virtual bool launch_command(const ::scoped_string & scopedstrCommand);


      virtual string process_configuration_name() override;

      virtual string time_binary_platform(const ::scoped_string & scopedstrPlatform) override;
      virtual string process_platform_name() override;
      //virtual string process_platform_name();
      virtual string process_version_dir_name() override;

      virtual ::file::path core_app_path(const ::scoped_string & scopedstrApp) override;




      //virtual bool is_shared_library_busy(::process_identifier processidentifier, const string_array_base & stra);
      //virtual bool is_shared_library_busy(const string_array_base & stra);


      // virtual bool launch_application(::particle * pparticle, const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrParams, ::i32 iBitCount);



      //virtual bool shell_execute_async(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams);
      //virtual bool shell_execute_sync(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, const class time & timeTimeout = 1_minute);

      //virtual bool root_execute_async(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams);
      //virtual bool root_execute_sync(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, const class time & timeTimeout = 1_minute);


      //CLASS_DECL_ACME bool os_init_application();
      //CLASS_DECL_ACME void os_term_application();



      virtual string executable_title_from_appid(const ::scoped_string & scopedstrAppId) override;


      //CLASS_DECL_ACME ::u32 get_current_process_id();




      //virtual string process_version_dir_name();



      virtual ::i32 is_debug_build() override;


      virtual ::i32 is_release_build() override;


      //virtual bool succeeded(const ::error_code& errorcode);
      //virtual bool failed(const ::error_code& errorcode);


      virtual void _node_file_dialog(::file::file_dialog * pdialog) override;
      virtual void _node_folder_dialog(::file::folder_dialog * pdialog) override;


      virtual ::pointer < ::file::file_dialog > node_file_dialog() override;
      virtual ::pointer < ::file::folder_dialog > node_folder_dialog() override;




      ::file::path library_file_name(const ::scoped_string & scopedstr) override;


      ::string default_component_implementation(const ::scoped_string & scopedstrComponentName) override;

      void integration_factory() override;


      //virtual void unzip_to_folder(const ::file::path& pathFolder, const ::file::path& pathZip);


      ::string get_user_permanent_environment_variable(const ::scoped_string& scopedstr) override;
      ::string get_system_permanent_environment_variable(const ::scoped_string& scopedstr) override;
      void set_user_permanent_environment_variable(const ::scoped_string& scopedstr, const ::scoped_string& strPayload, bool bNoSystemNotify = false) override;

      void system_notify_environment_variable_change() override;

      void update_process_environment_variables() override;


      void set_user_run_once(const ::scoped_string& scopedstrLabel, const ::scoped_string & scopedstrCommand) override;


      ::string operating_system_store_release() override;

      ::pointer <::operating_system::summary > operating_system_summary() override;


      //virtual void module_path_main_window_post_close(const ::scoped_string & scopestr);

      // ::pointer < ::operating_system::application > module_path_application(const ::scoped_string & scopestr) override;
      //
      // ::pointer < ::operating_system::application > process_identifier_application(::process_identifier processidentifier) override;
      //
      // ::pointer < ::operating_system::application > application_predicate(const ::function < bool(::operating_system::application * papplication) > & function) override;


      ::string get_character_set_default_sample_text(enum_character_set echaracterset) override;
      void load_character_set_default_sample_text() override;


      void play_sound(const ::file::path& path) override;

      //virtual void speak(const ::scoped_string& scopedstr);

      ::string operating_system_application_version() override;


      bool is_application_running_good_effort(const ::scoped_string & scopedstrRepos, const ::scoped_string & scopedstrApp) override;


      bool are_framework_shared_libraries_busy(const ::scoped_string & scopedstrRepos, const ::scoped_string & scopedstrApp) override;
      
      bool are_any_shared_libraries_mapped(const ::file::path_array_base & patha) override;


      ::string get_error_code_message(const ::error_code & errorcode) override;


      bool defer_enumerate_protocol(::file::listing_base& listing) override;

      bool defer_process_protocol_path(::file::path & path) override;

      bool defer_process_picker_protocol_path(::file::path & path) override;


      void google_drive_appdata_set_data(const ::scoped_string & scopedstrPath, const ::block & block) override;
      ::memory google_drive_appdata_get_data(const ::scoped_string & scopedstrPath) override;
      ::string google_drive_appdata_list() override;
      void google_drive_appdata_delete(const ::scoped_string & scopedstrPath) override;

      bool secure_app_storage_set(const ::scoped_string & scopedstrName, const ::scoped_string & scopedstrValue) override;
      ::string secure_app_storage_get(const ::scoped_string & scopedstrName) override;
      bool secure_app_storage_delete(const ::scoped_string & scopedstrName) override;
      bool secure_app_storage_contains(const ::scoped_string & scopedstrName) override;
      ::string get_google_access_token(const ::scoped_string & scopedstrScope) override;
      void clear_google_access_token(const ::scoped_string & scopedstrScope, const ::scoped_string & scopedstrAccessToken) override;

      void destroy() override;

   //virtual string get_command_line();

   //virtual void reboot();
   void shutdown(bool bPowerOff) override;

   void terminate_processes_by_title(const ::scoped_string & scopedstrName) override;

//#ifdef WINDOWS
//      virtual ::file::path get_module_path(HMODULE hmodule);
//#endif

   ::process_identifier_array module_path_processes_identifiers(const ::scoped_string & scopedstrName) override;
   ::process_identifier_array title_processes_identifiers(const ::scoped_string & scopedstrName) override;
   //virtual ::process_identifier_array processes_identifiers();
   //virtual ::file::path process_identifier_module_path(::process_identifier dwPid);


   //virtual ::process_identifier current_process_identifier();

   ::payload connection_settings_get_auto_detect() override;
   ::payload connection_settings_get_auto_config_url() override;

      void open_internet_link_in_browser(const ::scoped_string & scopedstrUrl,
                                         const ::scoped_string & scopedstrBrowser, const ::scoped_string & scopedstrProfile = {}, const ::scoped_string & scopedstrTarget = {}) override;

   void open_internet_link(const ::scoped_string & scopedstrUrl, const ::scoped_string &
                           scopedstrProfile = {}, const ::scoped_string & scopedstrTarget = {}) override;

   void local_machine_set_run(const ::scoped_string & scopedstrKey, const ::file::path & pathExecutable, const ::scoped_string & scopedstrArguments, bool bSet) override;
   void local_machine_set_run_once(const ::scoped_string & scopedstrKey, const ::file::path & pathExecutable, const ::scoped_string & scopedstrArguments, bool bSet) override;
   void current_user_set_run(const ::scoped_string & scopedstrKey, const ::file::path & pathExecutable, const ::scoped_string & scopedstrArguments, bool bSet) override;
   void current_user_set_run_once(const ::scoped_string & scopedstrKey, const ::file::path & pathExecutable, const ::scoped_string & scopedstrArguments, bool bSet) override;

   //void defer_register_ca2_plugin_for_mozilla() override;


   void file_extension_get_open_with_list_keys(string_array_base & straKey, const ::scoped_string & scopedstrExtension) override;
   void file_extension_get_open_with_list_commands(string_array_base & straCommand, const ::scoped_string & scopedstrExtension) override;

   void file_association_set_default_icon(const ::scoped_string & scopedstrExtension, const ::scoped_string & scopedstrExtensionNamingClass, const ::file::path & pathIcon) override;
   void file_association_set_shell_open_command(const ::scoped_string & scopedstrExtension, const ::scoped_string & scopedstrExtensionNamingClass, const ::file::path & pathExecutable, const ::scoped_string & scopedstrParam) override;
   void file_association_get_shell_open_command(const ::scoped_string & scopedstrExtension, string & strExtensionNamingClass, string & strCommand, string & strParam) override;

   void native_full_web_browser(const ::scoped_string & scopedstr) override;


   void native_modern_web_browser(const ::scoped_string & scopedstr) override;


   void enable_service() override;

   void disable_service() override;

   void start_service() override;

   void stop_service() override;

   void enable_service(const ::scoped_string & scopedstrServiceName, const ::scoped_string & scopedstrDisplayName, const ::scoped_string & scopedstrCommand, const ::scoped_string & scopedstrUser = "", const ::scoped_string & scopedstrPass = "") override;

   void disable_service(const ::scoped_string & scopedstrServiceName) override;

   void start_service(const ::scoped_string & scopedstrServiceName) override;

   void stop_service(const ::scoped_string & scopedstrServiceName) override;

//#ifdef WINDOWS
//      virtual DECLSPEC_NO_RETURN void raise_exception(::u32 dwExceptionCode, ::u32 dwExceptionFlags = EXCEPTION_NONCONTINUABLE);
//#endif

   bool is_remote_session() override;

   void set_file_status(const ::file::path & path, const ::file::file_status& status) override;

   //virtual void edit_link_target(const ::file::path & path, const ::file::path & pathLink);
   //virtual void edit_link_folder(const ::file::path & path, const ::file::path & pathLink);
   //virtual void edit_link_icon(const ::file::path& path, ::i32 iIcon, const ::file::path& pathLink);
//   virtual ::pointer < ::file::link > resolve_link(const ::file::path & path, ::file::e_link elink = ::file::e_link_all);
   bool has_alias_in_path(const ::scoped_string & scopedstr, bool bNoUI = false, bool bNoMount = false) override;
   bool is_alias(const ::file::path & path) override;

   void initialize_wallpaper_fileset(::file::set* pfileset, bool bAddSearch) override;

   //virtual void set_dark_mode(bool bDarkMode);

   void file_open(const ::file::path & path, const ::scoped_string & scopedstrParams = "", const ::file::path & pathFolder = "") override;
   void hidden_start(const ::file::path& path, const ::scoped_string & scopedstrParams = "", const ::file::path& pathFolder = "") override;
   void hidden_run(const class time & timeWait, const ::file::path& path, const ::scoped_string & scopedstrParams = "", const ::file::path& pathFolder = "") override;

   string get_default_browser() override;

   void get_default_browser(string & strId, ::file::path & path, string & strParam) override;

   void set_default_browser() override;

   void set_file_extension_mime_type(::get_file_extension_mime_type * pgetfileextensionmimetype) override;

   void set_file_extension_mime_type(string_array_base & straExtension, string_array_base & straMimeType) override;

   void register_user_auto_start(::platform::application * papplication, const ::scoped_string & scopedstrArguments, bool bRegister) override;

   bool is_user_auto_start(const ::scoped_string & scopedstrAppId) override;

   ::file::path get_app_path(const ::scoped_string & scopedstrApp) override;

   void on_process_request(::request * prequest) override;

   /// set["file_filter_specs"] : string array of file extensions (with dot)
   /// set["file_filter_names"] : string array of the file extensions titles
   /// set["default_file_extension"] : default file extension (with dot)
   /// set["folder"] : folder path
   /// set["file_name"] : in/out file name
   //virtual void browse_file_open(::property_set & set);

   /// set["file_filter_specs"] : string array of extensions (with dot)
   /// set["file_filter_names"] : string array of the file extensions titles
   /// set["default_file_extension"] : default file extension (with dot)
   /// set["folder"] : folder path
   /// set["file_name"] : in/out file name
   //virtual void browse_file_save(::property_set & set);

   /// set["folder"] : in/out folder path
   //virtual void browse_folder(::property_set & set);

   /// set["folder"] : in/out folder path
   //virtual void browse_file_or_folder(::property_set & set);


   void list_process(::file::path_array_base & patha, ::process_identifier_array& uaPid) override;


   ::file::path_array_base list_process_path();

   //virtual ::icon_pointer load_icon(const ::payload & payloadFile);

   //virtual void enum_draw2d_fonts(::write_text::font_enumeration_item_array& itema);

   void broadcast_environment_variable_change() override;


   void set_this_application_as_default_for_file_extension(const ::scoped_string & scopedstrExtension) override;


   string get_file_extension_mime_type(const ::scoped_string & scopedstrExtension);


#ifdef LINUX

      virtual enum_linux_distribution get_linux_distribution() const;
//#ifdef LINUX

  //    inline enum_linux_distribution get_linux_distribution() const;

      virtual void calculate_linux_distribution();

#endif

#if !defined(WINDOWS)
      string_array_base cmdline_from_pid(::process_identifier processidentifier) override;
      atom_array app_get_pid(const ::scoped_string & scopedstrModuleName) override;

#endif


#if defined(WINDOWS)

      virtual error_code defer_co_initialize_ex(bool bMultiThread, bool bDisableOleDDE = false);

#endif

      //#ifdef WINDOWS_DESKTOP
//
//#endif
//
//
//#endif

      virtual ::string display_file_path(const ::file::path & path);


#ifdef WINDOWS_DESKTOP

      virtual platform_char ** _get_envp(wcsdup_array& a);

      virtual void register_dll(const ::file::path& pathDll);

      virtual ::e_status _defer_beta_use_unicode_utf8();

      virtual ::e_status _defer_enable_coder_mode();

      virtual bool _has_beta_use_unicode_utf8();

      virtual bool _is_visual_studio_installed();

      virtual bool _is_tortoise_git_installed();

      virtual bool _is_msys2_installed();

      //virtual void _defer_install_msys2_package(const ::scoped_string & scopedstr);

      //virtual bool _has_msys2_command(const ::scoped_string & scopedstr);

      //virtual void _install_msys2_package(const ::scoped_string & scopedstr);

      bool _is_strawberry_perl_installed();


      bool _is_coder_mode_enabled();

      void _enable_coder_mode(bool bEnable = true);

#endif

      bool _is_code_exe_user_path_environment_variable_ok(::string *pstrCorrectPath=nullptr, const_char_pointer pszPath = nullptr) override;

#if defined(WINDOWS_DESKTOP) || defined(MACOS) || defined(LINUX)

      bool _is_smart_git_installed() override;

#endif

      bool _is_google_drive_installed() override;

      //bool _is_dropbox_installed() override;

      bool _is_onedrive_installed() override;

      //void calculate_dropbox_installed() override;

      void calculate_onedrive_installed() override;

      bool _is_google_chrome_installed() override;

      bool _is_opera_browser_installed() override;

      bool _is_visual_studio_code_installed() override;

      bool _is_git_credential_manager_installed() override;

      bool _is_jetbrains_clion_installed() override;

      bool _is_shell_patched() override;

#ifndef UNIVERSAL_WINDOWS

      ::array <::serial::port_info> list_serial_ports() override;

#endif

//#if !defined(UNIVERSAL_WINDOWS)
//
//
//      //virtual string module_path_from_pid(::process_identifier processidentifier);
//      //virtual atom_array module_path_get_pid(const ::scoped_string & scopedstrModuleName, bool bModuleNameIsPropertyFormatted = true);
//
//
//#ifndef WINDOWS
//
//
//
//#endif
//
//
//#endif
//
//#ifndef UNIVERSAL_WINDOWS
//      //virtual bool process_contains_module(string & strImage, ::process_identifier processidentifier, const ::scoped_string & scopedstrLibrary);
//      //virtual void shared_library_process(dword_array & dwa, string_array_base & straProcesses, const ::scoped_string & scopedstrLibrary);
//#endif
#if defined(__BSD__) || defined(__APPLE__) || defined(__SUNOS__)

      void arp_a(void *p, void(*callback)(void * p, ::u32 uIp, const_char_pointer status)) override;

#endif

      ::string eol() override;


      ::i32 building_core_count(bool bDedicatedBuilding) override;
      ::i32 performance_core_count() override;
      ::i32 efficiency_core_count() override;

      bool defer_component_factory(const ::scoped_string & scopedstrComponent) override;

      void detached_command(const ::scoped_string & scopedstrCommand, const ::file::path & pathLog) override;

//      virtual void * fetch_windowing_system_display();
//      virtual void windowing_system_async(const ::procedure & procedure);
//      virtual void windowing_system_display_error_trap_push(::i32 i);
//      virtual void windowing_system_display_error_trap_pop_ignored(::i32 i);




      bool _get_monitor_rectangle(::collection::index iMonitor, ::i32_rectangle & rectangle) override;
      bool _get_workspace_rectangle(::collection::index iWorkspace, ::i32_rectangle & rectangle) override;

      void realize(::particle_pointer pparticle) override;
      virtual ::string dynamic_library_prefix();
      virtual ::string dynamic_library_suffix();


      virtual ::file::path get_font_path_from_name(const ::scoped_string& scopedstrName);
      virtual ::file::path _get_font_path_from_name(const ::scoped_string& scopedstrName);


      void protocol_set_data(const ::file::path & path, const ::block & block) override;
      ::memory protocol_get_data(const ::file::path & path) override;


      void on_protocol_set_data(const ::scoped_string & scopedstrProtocol, const ::scoped_string & scopedstrPath, const ::block & block) override;
      ::memory on_protocol_get_data(const ::scoped_string & scopedstrProtocol, const ::scoped_string & scopedstrPath) override;





//    void media_store_set_data(const ::scoped_string & scopedstrPath, const ::block & block) override;
//    ::memory media_store_get_data(const ::scoped_string & scopedstrPath) override;

      virtual ::string get_current_operating_system_name();
      virtual ::string get_more_operating_system_version_information();
      virtual ::i32_size get_main_monitor_size();
      virtual ::string_array_base get_operating_system_information_lines();

      virtual memsize get_current_memory_usage();
      

      virtual bool _windows_isVistaOrLater();
      virtual bool _windows_isWin7();

      virtual void run_loop1(::task *ptask);
virtual ::string decode_os_release_value(::string strValue);
virtual ::string_to_string_base read_os_release();
   virtual ::string os_release_value(
      ::string_to_string_base & mapOsRelease,
      const ::scoped_string & scopedstrKey);

   virtual bool terminate_other_instances_by_executable_path(const ::file::path & pathExecutable, const ::comparable_array_base < process_identifier > & processidentifiera);

   };


} // namespace linux



