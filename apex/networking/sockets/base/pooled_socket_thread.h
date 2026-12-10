#pragma once


#include "apex/networking/sockets/base/socket_thread.h"
#include "acme/parallelization/critical_section.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/prototype/collection/list.h"
#include "acme/prototype/collection/pointer_array.h"
#include "acme/prototype/collection/string_map.h"


namespace sockets
{


   class pooled_socket_thread;
   class socket_thread_pool;


   class CLASS_DECL_APEX socket_thread_pool :
      virtual public ::object
   {
   public:


      ::critical_section                                             m_criticalsection;
      ::collection::count                                            m_iCoreWorkerCount;
      ::collection::count                                            m_iMaximumWorkerCount;
      class ::time                                                   m_timeIdleTimeout;
      bool                                                           m_bShuttingDown;
      ::collection::count                                            m_iWorkerCount;

      ::pointer_array < ::sockets::pooled_socket_thread >            m_workeraAll;
      ::pointer_array < ::sockets::pooled_socket_thread >            m_workeraIdle;
      ::list_base < ::pointer < ::sockets::base_socket > >           m_socketqueuePending;


      socket_thread_pool();
      ~socket_thread_pool() override;


      void configure(
         ::collection::count iCoreWorkerCount,
         ::collection::count iMaximumWorkerCount,
         const class ::time & timeIdleTimeout);

      bool dispatch_socket(
         ::sockets::base_socket * psocket,
         ::sockets::pooled_socket_thread * pworkerInitial = nullptr);

      bool acquire_next_socket(
         ::sockets::pooled_socket_thread * pworker,
         ::pointer < ::sockets::base_socket > & psocket);

      void unregister_worker(::sockets::pooled_socket_thread * pworker);

      void shutdown();

      void destroy() override;


   };


   class CLASS_DECL_APEX socket_thread_pool_registry :
      virtual public ::object
   {
   public:


      ::critical_section                                             m_criticalsection;
      ::string_map_base < ::pointer < socket_thread_pool > >         m_mapPool;
      bool                                                           m_bShuttingDown;


      socket_thread_pool_registry();
      ~socket_thread_pool_registry() override;


      ::pointer < socket_thread_pool > find_pool(const ::scoped_string & scopedstrKey);

      ::pointer < socket_thread_pool > get_or_create_pool(
         const ::scoped_string & scopedstrKey,
         ::sockets::pooled_socket_thread * pworkerTemplate);

      void shutdown();

      void destroy() override;


   };


   class CLASS_DECL_APEX pooled_socket_thread :
      virtual public ::sockets::socket_thread
   {
   public:


      ::pointer < socket_thread_pool >                               m_psocketthreadpool;
      ::pointer < ::sockets::base_socket >                           m_psocketAssigned;
      ::pointer < ::manual_reset_happening >                         m_phappeningWork;


      pooled_socket_thread();
      ~pooled_socket_thread() override;


      static ::string socket_pool_key(::sockets::base_socket * psocket);

      static bool try_dispatch_socket(::sockets::base_socket * psocket);

      static bool register_and_dispatch_socket(
         ::sockets::base_socket * psocket,
         pooled_socket_thread * pworkerInitial);


      virtual ::collection::count core_worker_count() const;
      virtual ::collection::count maximum_worker_count() const;
      virtual class ::time idle_timeout() const;

      virtual void initialize_pooled_worker(::sockets::base_socket * psocket);
      virtual bool should_continue_pooled_worker();

      virtual void on_socket_thread_attach(::sockets::base_socket * psocket);
      virtual void on_socket_thread_detach(::sockets::base_socket * psocket);

      virtual void run_socket(::sockets::base_socket * psocket);

      void initialize_socket_thread(::sockets::base_socket * psocket) override;
      void run() override;
      void destroy() override;


   };


} // namespace sockets
