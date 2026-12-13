#include "platform.h"
#include "localhost_thread.h"
#include "localhost_incoming_socket.h"
#include "apex/networking/netserver/incoming_socket.h"


namespace networking
{


   localhost_thread::localhost_thread()
   {

      m_strIp = "127.0.0.1";
      m_iPortMinimum = 0;
      m_iPortMaximum = 0;
      m_iCurrentPort = 0;
      m_iConnectPort = -1;

   }


   localhost_thread::~localhost_thread()
   {

   }


   ::pointer < ::httpd::incoming_socket > localhost_thread::create_incoming_socket()
   {

      auto pincomingsocket = ::networking::application_incoming_socket_thread::create_incoming_socket();

      return pincomingsocket;

   }


   void localhost_thread::run()
   {

      if (m_iPortMinimum > 0 && m_iPortMaximum >= m_iPortMinimum)
      {

         ::networking::application_incoming_socket_thread::run();

         return;

      }

      ::string strTaskName;

      strTaskName.formatf("networking::localhost_thread : typeid = %s", typeid(*this).name());

      ::task_set_name(strTaskName);

      while (task_get_run())
      {

         try
         {

            m_psockethandlerIncoming = create_socket_handler();

            m_psockethandlerIncoming->initialize(this);

            m_psockethandlerIncoming->EnablePool();

            m_pincomingsocket = create_incoming_socket();

            initialize_listen_socket();

            m_iConnectPort = -1;

            ::i32 iError = m_pincomingsocket->Bind(m_strIp, 0);

            if (iError == 0)
            {

               ::i32 iAssignedPort = (::i32)m_pincomingsocket->GetPort();

               if (iAssignedPort > 0)
               {

                  m_iCurrentPort = iAssignedPort;

                  m_iConnectPort = iAssignedPort;

                  information() << "localhost_thread bound to " << m_strIp << ":" << iAssignedPort;

                  m_pincomingsocket->set_keep_connection_after_last_io_time(0_s);

                  m_psockethandlerIncoming->add(m_pincomingsocket);

                  while (m_psockethandlerIncoming->get_count() > 0 && task_get_run())
                  {

                     m_psockethandlerIncoming->select(0, 200000);

                  }

                  m_iConnectPort = -1;

                  continue;

               }

            }

            // Fallback: scan a non-privileged localhost range if ephemeral port 0 was unavailable.
            m_iPortMinimum = 20000;
            m_iPortMaximum = 29999;

            ::networking::application_incoming_socket_thread::run();

            return;

         }
         catch (...)
         {

         }

         if (task_get_run())
         {

            sleep(1000_ms);

         }

      }

      m_psockethandlerIncoming.release();

      m_pincomingsocket.release();

      information() << "exiting networking::localhost_thread";

   }


} // namespace networking
