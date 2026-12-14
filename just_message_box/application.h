#pragma once



#include "acme/platform/application.h"


namespace just_message_box
{


   class CLASS_DECL_JUST_MESSAGE_BOX_APP application :
      virtual public ::platform::application
   {
   public:


      bool m_bMessageBoxShown;   


      application();

      __DECLARE_APPLICATION_RELEASE_TIME();



      void on_request(::request * prequest) override;


      virtual void show_message_box();


   };


} // namespace just_acme_message_box



