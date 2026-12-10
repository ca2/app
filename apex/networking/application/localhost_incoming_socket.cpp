#include "platform.h"
#include "localhost_incoming_socket.h"
#include "localhost_socket.h"


namespace networking
{


   localhost_incoming_socket::localhost_incoming_socket()
   {

   }


   localhost_incoming_socket::~localhost_incoming_socket()
   {

   }


   void localhost_incoming_socket::on_initialize_particle()
   {

      ::networking::application_incoming_socket::on_initialize_particle();

      m_typeAttendSocket = ::type<::networking::localhost_socket>();

   }


} // namespace networking
