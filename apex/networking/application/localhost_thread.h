#pragma once


#include "application_incoming_socket_thread.h"


namespace networking
{


   class CLASS_DECL_APEX localhost_thread :
      virtual public ::networking::application_incoming_socket_thread
   {
   public:


      localhost_thread();
      ~localhost_thread() override;


      ::pointer < ::httpd::incoming_socket > create_incoming_socket() override;

      void run() override;


   };


} // namespace networking
