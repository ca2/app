#pragma once


#include "application_socket.h"


namespace networking
{


   class CLASS_DECL_APEX localhost_socket :
      virtual public ::networking::application_socket
   {
   public:


      localhost_socket();
      ~localhost_socket() override;


   };


} // namespace networking
