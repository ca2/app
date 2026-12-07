#pragma once


#include "acme/parallelization/semaphore.h"
#include "acme/prototype/collection/string_map.h"
#include "acme/prototype/geometry2d/size.h"
#include "apex/message/channel.h"
#include "acme/filesystem/watcher/listener.h"
#include "acme/filesystem/filesystem/file_system_cache_item.h"
#include "acme/filesystem/filesystem/file_system_cache.h"
#include "acme/filesystem/filesystem/file_system_real_path_interface.h"
#include "acme/operating_system/process_process.h"


namespace dynamic_source
{




   class CLASS_DECL_APP_PROGRAMMING script_manager :
      virtual public ::channel,
      virtual public ::file_system_cache,
      virtual public ::file_system_interface,
      virtual public ::file_system_real_path_interface
   {
   public:


      class CLASS_DECL_APP_PROGRAMMING clear_include_matches_file_watcher :
         virtual public ::file::listener::base
      {
      public:


         script_manager * m_pmanager;

         clear_include_matches_file_watcher(::particle * pparticle);

         virtual void operator()(::file::action * paction) override;


      };



      class CLASS_DECL_APP_PROGRAMMING plugin_map_item :
         virtual public ::object
      {
      public:


         string         m_strHost;
         string         m_strScript;
         string         m_strPlugin;

         plugin_map_item();
         plugin_map_item(const plugin_map_item & item);


         plugin_map_item & operator = (const plugin_map_item & item);

      };


      class CLASS_DECL_APP_PROGRAMMING tunnel_map_item
      {
      public:


         string                  m_strServer;
         class ::time            m_time;


      };


      ::netnode::script_manager *                           m_pnetnodescriptmanager;

      ::i32 m_iFileSystemScriptSlotIndex = -1;
      pointer_array < plugin_map_item >                     m_pluginmapitema;

      ::semaphore                                           m_semCompiler;
      //::pointer<::user::message_window>                  m_pmessagequeue;

      ::i32                                                   m_iTunnelPluginCount;
      ::pointer < ::parallelization::mutex >                                 m_pmutexOutLink;
      string_map_base < ::pointer<::sockets::link_out_socket > > m_mapOutLink;
      ::pointer < ::parallelization::mutex >                                 m_pmutexInLink;
      ::pointer<::sockets::in_link_map>                     m_pmapInLink;
      ::pointer < ::parallelization::mutex >                                 m_pmutexTunnel;
      ::string_map < tunnel_map_item >                      m_mapTunnel;


      ::pointer < ::parallelization::mutex >                                 m_pmutexImageSize;
      string_map_base < ::i32_size >                             m_mapImageSize;



      string                                                m_strRepos;
      string                                                m_strNamespace;
      ::file::path                                          m_pathBase;
      ::file::path                                          m_pathNetnodeBase;
      ::file::path                                          m_pathNetnodenet;
      ::file::path                                          m_pathNetnodenetNet;
      //::file::path                                          m_pathNetnodenetNet;

      ::pointer < ::parallelization::mutex >                                 m_pmutexSimage;
      ::pointer < ::parallelization::mutex >                                 m_pmutexSpider;

      ::pointer < ::parallelization::mutex >                                 m_pmutexRsa;
      
      ::crypto::rsaptra                                     m_rsaptra;

      class ::time                                          m_timeLastRsa;

      ::pointer < ::parallelization::mutex >                                 m_pmutexShouldBuild;
      string_map_base < ::logic::boolean >                       m_mapShouldBuild2;


      class ::time                                          m_timeDatabaseWaitTimeOut;

      ::pointer < ::parallelization::mutex >                                 m_pmutexSession;
      string_map_base < ::pointer<::dynamic_source::session > >  m_mapSession;
      ::pointer < ::parallelization::mutex >                                 m_pmutexMusicDbPool;
      ::pointer < ::parallelization::mutex >                                 m_pmutexWayDbPool;
      ::pointer<script_cache>                               m_pcache;
      ::pointer<script_compiler>                            m_pcompiler;
      class ::time                                          m_timeBuildInterval;
      class ::time                                          m_timeTimeRandomInterval;

      string_to_string_base                                      m_strmapFunUserKey;

      string                                                m_strPersistentError;

      ::pointer < ::parallelization::mutex >                                 m_pmutexPersistentStr;
      ::pointer < ::parallelization::mutex >                                 m_pmutexUiRedir;
      ::pointer < ::parallelization::mutex >                                 m_pmutexTagId;
      string_to_string_base                                      m_tagid;
      string_to_string_base                                      m_usersecuretagid;
      ::pointer < ::parallelization::mutex >                                 m_pmutexTagName;
      string_to_string_base                                      m_tagname;


      string                                                m_strSeed1;
      ::file_system_cache_item                              m_filesystemcacheitemSeed;


      bool                                                  m_bCompiler;
      struct debug_access_request
      {
         ::i64 id = 0;
         string session;
         string address;
         class ::time requested;
         class ::time approved_at;
         bool approved = false;
      };

      ::array < debug_access_request > m_debugAccessRequests;
      ::i64 m_nextDebugAccessRequest = 0;
      ::i64 request_debug_access(const ::string & session, const ::string & address);
      bool debug_access_approved(const ::string & session, const ::string & address);
      bool approve_debug_access(::i64 id);
      bool delete_pending_debug_access(::i64 id);
      void pending_debug_access(::array < debug_access_request > & requests);
      void expire_debug_access_requests();

      bool                                                  m_bPrepareBrowserCpp = false;
      ::pointer < ::parallelization::mutex >                 m_pmutexBrowserPreparation;
      ::operating_system::process_pointer                    m_pprocessBrowserBuilder;
      class ::time                                          m_timeSessionExpiration;
      ///::pointer < ::programming::file_system_cache >        m_pfilesystemcache;

      script_manager();
      ~script_manager() override;

      
      void initialize(::particle * pparticle) override;


      void on_initialize_particle() override;


      void destroy() override;


      virtual void init1();

      void start_browser_preparation();
      void prepare_browser_page(const ::file::path & pathPage);
      string browser_build_command();


      ::file_system_real_path_interface* get_file_system_real_path_interface() override;
      //virtual ::programming::file_system_cache* fs_cache();

      ::pointer<::dynamic_source::session>get_session(const ::scoped_string & scopedstrId);

      virtual ::file_system_cache_item netnode_file_path(const ::scoped_string& scopedstrName, ::file_system_interface * pfilesysteminterface);

      using file_system_interface::file_system_item;
      using file_system_cache::file_system_item;


      //::pointer<script_instance>get(const ::scoped_string & scopedstrName);
      //::pointer<script_instance>get(const ::scoped_string & scopedstrName, ::pointer<script> & pscript);
      ::pointer<script_instance>get(const ::file_system_cache_item & pfilesystemcacheitem);
      ::pointer<script_instance>get(const ::file_system_cache_item & pfilesystemcacheitem, ::pointer<script>& pscript);
      virtual void handle(::dynamic_source::httpd_socket * psocket);
      //::payload get_output_internal(::dynamic_source::script_interface * pinstanceParent, const ::scoped_string & scopedstrName);
      ::payload get_output_internal(::dynamic_source::script_interface* pinstanceParent, const ::file_system_cache_item & pfilesystemcacheitem);
      void run(const ::file_system_cache_item& pfilesystemcacheitem);

      void LoadEnv();

      string get_library_build_log();


      //static ::u32 c_cdecl clear_include_matches_FolderWatchThread(LPVOID lpParam); // thread procedure

      ::file::real_and_logical_path _real_path1(const ::scoped_string& scopedstrName) override;
      //virtual ::file_system_cache_item _real_path(const ::file::path & str);
      virtual ::file::real_and_logical_path _real_path2(const ::file::path & strBase,const ::file::path & str);


      ::pointer<::crypto::rsa>get_rsa_key();

      string get_rsa_key(script_interface * pscriptinterface);

      void calc_rsa_key();


      virtual void on_load_env();

      virtual void register_plugin(const ::scoped_string & scopedstrHost, const ::file_system_cache_item& pfilesystemcacheitem, script * pscript);


      virtual string get_root_plugin();


      void wait_link_out(const ::scoped_string & scopedstrServer, ::sockets::link_in_socket * pinsocket);
      bool has_link_out_link(const ::scoped_string & scopedstrServer, ::sockets::link_in_socket * pinsocket, ::httpd::socket * phttpdsocket);
      ::sockets::link_in_socket * get_link_in(const ::scoped_string & scopedstrServer, ::sockets::link_out_socket * poutsocket);
      bool is_online(const ::scoped_string & scopedstrServer);
      ::sockets::link_out_socket * create_link_out(const ::scoped_string & scopedstrServer, ::httpd::socket * phttpdsocket);
      ::i32_size get_image_size(const ::file::path & strFile);
      bool extract_image_size(const ::file::path & strFile,::i32_size * psize);


      virtual void defer_clean_session();

      virtual ::file::path get_full_stage_path(const ::file::path & strScript);

      virtual ::file::path get_stage_path(const ::file::path & strScript);

      virtual bool should_build(const ::file::path & strScript);

      virtual ::file::path netnode_file_path(const ::file::path & strName, const ::scoped_string & scopedstrModifier);

   };


} // namespace dynamic_source



