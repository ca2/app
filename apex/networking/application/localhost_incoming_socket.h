#pragma once


#include "application_incoming_socket.h"


namespace networking
{


   class CLASS_DECL_APEX localhost_incoming_socket :
      virtual public ::networking::application_incoming_socket
   {
   public:


      localhost_incoming_socket();
      ~localhost_incoming_socket() override;


      void on_initialize_particle() override;


   };


} // namespace networking
