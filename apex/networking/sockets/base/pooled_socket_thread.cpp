#include "platform.h"
#include "pooled_socket_thread.h"
#include "apex/networking/networking.h"
#include "apex/networking/sockets/base/base_socket.h"
#include "apex/networking/sockets/basic/socket_handler.h"
#include "apex/platform/application.h"


namespace sockets
{


   namespace
   {

      constexpr ::collection::count default_core_worker_count = 16;
      constexpr ::collection::count default_maximum_worker_count = 128;

      void close_and_release_socket(::pointer < ::sockets::base_socket > & psocket)
      {

         if (!psocket)
         {

            return;

         }

         try
         {

            psocket->SetCloseAndDelete();

            psocket->close();

         }
         catch (...)
         {

         }

         psocket.defer_destroy_and_release();

      }

   } // namespace


   socket_thread_pool::socket_thread_pool() :
      m_iCoreWorkerCount(default_core_worker_count),
      m_iMaximumWorkerCount(default_maximum_worker_count),
      m_timeIdleTimeout(60_s),
      m_bShuttingDown(false),
      m_iWorkerCount(0)
   {

   }


   socket_thread_pool::~socket_thread_pool()
   {

      shutdown();

   }


   void socket_thread_pool::configure(
      ::collection::count iCoreWorkerCount,
      ::collection::count iMaximumWorkerCount,
      const class ::time & timeIdleTimeout)
   {

      critical_section_lock lock(&m_criticalsection);

      m_iCoreWorkerCount = maximum((::collection::count) 1, iCoreWorkerCount);

      m_iMaximumWorkerCount = maximum(m_iCoreWorkerCount, iMaximumWorkerCount);

      m_timeIdleTimeout = timeIdleTimeout > 0_s ? timeIdleTimeout : 60_s;

   }


   bool socket_thread_pool::dispatch_socket(
      ::sockets::base_socket * psocket,
      ::sockets::pooled_socket_thread * pworkerInitial)
   {

      if (::is_null(psocket))
      {

         return false;

      }

      ::pointer < ::sockets::base_socket > psocketHold(psocket);

      ::pointer < ::sockets::pooled_socket_thread > pworkerToStart;

      bool bCreateNewWorker = false;

      {

         critical_section_lock lock(&m_criticalsection);

         if (m_bShuttingDown)
         {

            lock.unlock();

            close_and_release_socket(psocketHold);

            return true;

         }

         if (m_workeraIdle.has_element())
         {

            auto pworkerIdle = m_workeraIdle.last();

            m_workeraIdle.erase(pworkerIdle.m_p);

            pworkerIdle->m_psocketAssigned = ::transfer(psocketHold);

            if (pworkerIdle->m_phappeningWork)
            {

               pworkerIdle->m_phappeningWork->set_happening();

            }

            return true;

         }

         if (m_iWorkerCount < m_iMaximumWorkerCount)
         {

            m_iWorkerCount++;

            if (::is_set(pworkerInitial))
            {

               pworkerToStart = pworkerInitial;

               pworkerToStart->m_psocketthreadpool = this;

               pworkerToStart->m_psocketAssigned = ::transfer(psocketHold);

               m_workeraAll.add(pworkerToStart);

            }
            else
            {

               bCreateNewWorker = true;

            }

         }
         else
         {

            // Queued sockets have no worker to observe a peer disconnect.
            if (m_socketqueuePending.get_count() >= m_iMaximumWorkerCount)
            {

               lock.unlock();
               close_and_release_socket(psocketHold);
               return true;
            }

            m_socketqueuePending.add_tail(::transfer(psocketHold));

            return true;

         }

      }

      if (bCreateNewWorker)
      {

         ::pointer < ::sockets::socket_thread > psocketthreadCreated;

         try
         {

            psocketthreadCreated = ::transfer(psocketHold->create_socket_thread());

         }
         catch (...)
         {

            critical_section_lock lock(&m_criticalsection);

            m_iWorkerCount--;

            if (m_iWorkerCount > 0 && !m_bShuttingDown
                && m_socketqueuePending.get_count() < m_iMaximumWorkerCount)
            {

               m_socketqueuePending.add_tail(::transfer(psocketHold));

               return true;

            }

            lock.unlock();

            close_and_release_socket(psocketHold);

            return true;

         }

         ::cast < ::sockets::pooled_socket_thread > pworkerCreated = psocketthreadCreated;

         if (!pworkerCreated)
         {

            {

               critical_section_lock lock(&m_criticalsection);

               m_iWorkerCount--;

            }

            if (psocketthreadCreated)
            {

               psocketthreadCreated->initialize_socket_thread(psocketHold);

               return true;

            }

            close_and_release_socket(psocketHold);

            return true;

         }

         {

            critical_section_lock lock(&m_criticalsection);

            if (m_bShuttingDown)
            {

               m_iWorkerCount--;

               lock.unlock();

               close_and_release_socket(psocketHold);

               return true;

            }

            pworkerToStart = pworkerCreated;

            pworkerToStart->m_psocketthreadpool = this;

            pworkerToStart->m_psocketAssigned = ::transfer(psocketHold);

            m_workeraAll.add(pworkerToStart);

         }

      }

      try
      {

         pworkerToStart->initialize_pooled_worker(psocket);

      }
      catch (...)
      {

         ::pointer < ::sockets::base_socket > psocketFallback;

         bool bQueuedFallback = false;

         {

            critical_section_lock lock(&m_criticalsection);

            psocketFallback = ::transfer(pworkerToStart->m_psocketAssigned);

            pworkerToStart->m_psocketthreadpool.release();

            if (m_workeraAll.erase(pworkerToStart.m_p) > 0)
            {

               m_iWorkerCount--;

            }

            if (psocketFallback && m_iWorkerCount > 0 && !m_bShuttingDown
                && m_socketqueuePending.get_count() < m_iMaximumWorkerCount)
            {

               m_socketqueuePending.add_tail(::transfer(psocketFallback));

               bQueuedFallback = true;

            }

         }

         if (!bQueuedFallback && psocketFallback)
         {

            close_and_release_socket(psocketFallback);

         }

      }

      return true;

   }


   bool socket_thread_pool::acquire_next_socket(
      ::sockets::pooled_socket_thread * pworker,
      ::pointer < ::sockets::base_socket > & psocket)
   {

      psocket.release();

      if (::is_null(pworker))
      {

         return false;

      }

      class ::time timeIdleStart;

      {

         critical_section_lock lock(&m_criticalsection);

         if (pworker->m_psocketAssigned)
         {

            if (m_bShuttingDown || !pworker->should_continue_pooled_worker())
            {

               auto psocketDrop = ::transfer(pworker->m_psocketAssigned);

               m_workeraIdle.erase(pworker);

               if (m_workeraAll.erase(pworker) > 0)
               {

                  m_iWorkerCount--;

               }

               lock.unlock();

               close_and_release_socket(psocketDrop);

               return false;

            }

            psocket = ::transfer(pworker->m_psocketAssigned);

            return true;

         }

         if (m_bShuttingDown || !pworker->should_continue_pooled_worker())
         {

            m_workeraIdle.erase(pworker);

            if (m_workeraAll.erase(pworker) > 0)
            {

               m_iWorkerCount--;

            }

            return false;

         }

         if (m_socketqueuePending.has_element())
         {

            psocket = ::transfer(m_socketqueuePending.pick_head());

            return true;

         }

         if (pworker->m_phappeningWork)
         {

            pworker->m_phappeningWork->reset_happening();

         }

         m_workeraIdle.add_unique(pworker);

         timeIdleStart.Now();

      }

      while (true)
      {

         if (pworker->m_phappeningWork)
         {

            pworker->m_phappeningWork->_wait(500_ms);

         }
         else
         {

            preempt(500_ms);

         }

         critical_section_lock lock(&m_criticalsection);

         if (pworker->m_psocketAssigned)
         {

            if (m_bShuttingDown || !pworker->should_continue_pooled_worker())
            {

               auto psocketDrop = ::transfer(pworker->m_psocketAssigned);

               m_workeraIdle.erase(pworker);

               if (m_workeraAll.erase(pworker) > 0)
               {

                  m_iWorkerCount--;

               }

               lock.unlock();

               close_and_release_socket(psocketDrop);

               return false;

            }

            psocket = ::transfer(pworker->m_psocketAssigned);

            return true;

         }

         if (m_bShuttingDown || !pworker->should_continue_pooled_worker())
         {

            m_workeraIdle.erase(pworker);

            if (m_workeraAll.erase(pworker) > 0)
            {

               m_iWorkerCount--;

            }

            return false;

         }

         if (m_socketqueuePending.has_element())
         {

            m_workeraIdle.erase(pworker);

            psocket = ::transfer(m_socketqueuePending.pick_head());

            return true;

         }

         if (m_iWorkerCount > m_iCoreWorkerCount && timeIdleStart.elapsed() >= m_timeIdleTimeout)
         {

            m_workeraIdle.erase(pworker);

            if (m_workeraAll.erase(pworker) > 0)
            {

               m_iWorkerCount--;

            }

            return false;

         }

         if (pworker->m_phappeningWork)
         {

            pworker->m_phappeningWork->reset_happening();

         }

      }

   }


   void socket_thread_pool::unregister_worker(::sockets::pooled_socket_thread * pworker)
   {

      if (::is_null(pworker))
      {

         return;

      }

      ::pointer < ::sockets::base_socket > psocketDrop;

      {

         critical_section_lock lock(&m_criticalsection);

         psocketDrop = ::transfer(pworker->m_psocketAssigned);

         m_workeraIdle.erase(pworker);

         if (m_workeraAll.erase(pworker) > 0)
         {

            m_iWorkerCount--;

         }

      }

      if (psocketDrop)
      {

         close_and_release_socket(psocketDrop);

      }

   }


   void socket_thread_pool::shutdown()
   {

      ::pointer_array < ::sockets::pooled_socket_thread > workeraToWake;

      ::list_base < ::pointer < ::sockets::base_socket > > socketqueueToClose;

      {

         critical_section_lock lock(&m_criticalsection);

         if (m_bShuttingDown && m_workeraAll.is_empty() && m_socketqueuePending.is_empty())
         {

            return;

         }

         m_bShuttingDown = true;

         workeraToWake = m_workeraAll;

         m_workeraIdle.erase_all();

         while (m_socketqueuePending.has_element())
         {

            socketqueueToClose.add_tail(::transfer(m_socketqueuePending.pick_head()));

         }

      }

      while (socketqueueToClose.has_element())
      {

         auto psocket = ::transfer(socketqueueToClose.pick_head());

         close_and_release_socket(psocket);

      }

      for (auto & pworker : workeraToWake)
      {

         if (pworker)
         {

            pworker->set_finish();

            if (pworker->m_phappeningWork)
            {

               pworker->m_phappeningWork->set_happening();

            }

         }

      }

   }


   void socket_thread_pool::destroy()
   {

      shutdown();

      ::object::destroy();

   }


   socket_thread_pool_registry::socket_thread_pool_registry() :
      m_bShuttingDown(false)
   {

   }


   socket_thread_pool_registry::~socket_thread_pool_registry()
   {

      shutdown();

   }


   ::pointer < socket_thread_pool > socket_thread_pool_registry::find_pool(const ::scoped_string & scopedstrKey)
   {

      if (scopedstrKey.is_empty())
      {

         return {};

      }

      critical_section_lock lock(&m_criticalsection);

      if (m_bShuttingDown)
      {

         return {};

      }

      ::pointer < socket_thread_pool > ppool;

      if (m_mapPool.find(scopedstrKey, ppool))
      {

         return ppool;

      }

      return {};

   }


   ::pointer < socket_thread_pool > socket_thread_pool_registry::get_or_create_pool(
      const ::scoped_string & scopedstrKey,
      ::sockets::pooled_socket_thread * pworkerTemplate)
   {

      if (scopedstrKey.is_empty())
      {

         return {};

      }

      critical_section_lock lock(&m_criticalsection);

      if (m_bShuttingDown)
      {

         return {};

      }

      ::pointer < socket_thread_pool > ppool;

      if (m_mapPool.find(scopedstrKey, ppool))
      {

         return ppool;

      }

      ppool = allocateø socket_thread_pool();

      if (::is_set(pworkerTemplate))
      {

         ppool->configure(
            pworkerTemplate->core_worker_count(),
            pworkerTemplate->maximum_worker_count(),
            pworkerTemplate->idle_timeout());

      }

      m_mapPool.set_at(scopedstrKey, ppool);

      return ppool;

   }


   void socket_thread_pool_registry::shutdown()
   {

      ::pointer_array < socket_thread_pool > poola;

      {

         critical_section_lock lock(&m_criticalsection);

         m_bShuttingDown = true;

         for (auto & pair : m_mapPool)
         {

            if (pair.element2())
            {

               poola.add(pair.element2());

            }

         }

         m_mapPool.erase_all();

      }

      for (auto & ppool : poola)
      {

         if (ppool)
         {

            ppool->shutdown();

         }

      }

   }


   void socket_thread_pool_registry::destroy()
   {

      shutdown();

      ::object::destroy();

   }


   pooled_socket_thread::pooled_socket_thread()
   {

   }


   pooled_socket_thread::~pooled_socket_thread()
   {

   }


   ::string pooled_socket_thread::socket_pool_key(::sockets::base_socket * psocket)
   {

      if (::is_null(psocket))
      {

         return {};

      }

      auto typeThread = psocket->socket_thread_type();

      if (!typeThread.is_empty())
      {

         return typeThread.name();

      }

      return ::platform::type(psocket).name();

   }


   bool pooled_socket_thread::try_dispatch_socket(::sockets::base_socket * psocket)
   {

      if (::is_null(psocket))
      {

         return false;

      }

      auto pnetworking = psocket->networking();

      if (::is_null(pnetworking))
      {

         return false;

      }

      auto pregistry = pnetworking->socket_thread_pool_registry();

      if (::is_null(pregistry))
      {

         return false;

      }

      auto strKey = socket_pool_key(psocket);

      auto ppool = pregistry->find_pool(strKey);

      if (!ppool)
      {

         return false;

      }

      return ppool->dispatch_socket(psocket);

   }


   bool pooled_socket_thread::register_and_dispatch_socket(
      ::sockets::base_socket * psocket,
      pooled_socket_thread * pworkerInitial)
   {

      if (::is_null(psocket) || ::is_null(pworkerInitial))
      {

         return false;

      }

      auto pnetworking = psocket->networking();

      if (::is_null(pnetworking))
      {

         return false;

      }

      auto pregistry = pnetworking->socket_thread_pool_registry();

      if (::is_null(pregistry))
      {

         return false;

      }

      auto strKey = socket_pool_key(psocket);

      auto ppool = pregistry->get_or_create_pool(strKey, pworkerInitial);

      if (!ppool)
      {

         ::pointer < ::sockets::base_socket > psocketDrop(psocket);

         close_and_release_socket(psocketDrop);

         return true;

      }

      return ppool->dispatch_socket(psocket, pworkerInitial);

   }


   ::collection::count pooled_socket_thread::core_worker_count() const
   {

      return default_core_worker_count;

   }


   ::collection::count pooled_socket_thread::maximum_worker_count() const
   {

      return default_maximum_worker_count;

   }


   class ::time pooled_socket_thread::idle_timeout() const
   {

      return 60_s;

   }


   void pooled_socket_thread::initialize_pooled_worker(::sockets::base_socket * psocket)
   {

      initialize(psocket);

      if (!m_phappeningWork)
      {

         m_phappeningWork = allocateø ::manual_reset_happening();

      }

      branch_asynchronously();

   }


   bool pooled_socket_thread::should_continue_pooled_worker()
   {

      if (!task_get_run())
      {

         return false;

      }

      auto papplication = application();

      if (::is_set(papplication) && papplication->has_finishing_flag())
      {

         return false;

      }

      return true;

   }


   void pooled_socket_thread::on_socket_thread_attach(::sockets::base_socket * psocket)
   {

      m_psockethandler = create_socket_handler();

      psocket->m_psocketthread = this;

      m_psockethandler->SetSlave();

      m_psockethandler->add(psocket);

   }


   void pooled_socket_thread::on_socket_thread_detach(::sockets::base_socket * psocket)
   {

      if (::is_set(psocket))
      {

         psocket->m_psocketthread.release();

      }

      m_psockethandler.defer_destroy_and_release();

   }


   void pooled_socket_thread::run_socket(::sockets::base_socket * psocket)
   {

      try
      {

         on_socket_thread_attach(psocket);

         while (true)
         {

            if (!task_get_run())
            {

               break;

            }

            if (!m_psockethandler || m_psockethandler->get_count() <= 0)
            {

               break;

            }

            try
            {

               m_psockethandler->select(0, 100'000);

            }
            catch (...)
            {

               break;

            }

            task_iteration();

         }

      }
      catch (...)
      {

         information() << "pooled_socket_thread::run_socket exception";

      }

      try
      {

         on_socket_thread_detach(psocket);

      }
      catch (...)
      {

         information() << "pooled_socket_thread::on_socket_thread_detach exception";

      }

   }


   void pooled_socket_thread::initialize_socket_thread(::sockets::base_socket * psocket)
   {

      if (register_and_dispatch_socket(psocket, this))
      {

         return;

      }

      ::sockets::socket_thread::initialize_socket_thread(psocket);

   }


   void pooled_socket_thread::run()
   {

      if (!m_psocketthreadpool)
      {

         ::sockets::socket_thread::run();

         return;

      }

      on_socket_thread_start();

      try
      {

         while (true)
         {

            ::pointer < ::sockets::base_socket > psocket;

            if (!m_psocketthreadpool->acquire_next_socket(this, psocket))
            {

               break;

            }

            run_socket(psocket);

            psocket.defer_destroy_and_release();

         }

      }
      catch (...)
      {

         information() << "pooled_socket_thread::run exception";

      }

      if (m_psocketthreadpool)
      {

         m_psocketthreadpool->unregister_worker(this);

      }

      set_finish();

      destroy();

   }


   void pooled_socket_thread::destroy()
   {

      m_psocketAssigned.release();

      m_psocketthreadpool.release();

      m_phappeningWork.release();

      ::sockets::socket_thread::destroy();

   }


} // namespace sockets
