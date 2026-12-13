// Created by camilo on 2023-02-17 03:45 BRT <3ThomasBorregaardSørensen!!
#pragma once


#include "acme/platform/application.h"


namespace launch
{


   class CLASS_DECL_LAUNCH application :
      virtual public ::platform::application
   {
   public:

      ::string m_strLaunchAppId;

      ::pointer < launch > m_plaunch;

      bool m_bRunAsLaunch = true;

      bool m_bInlineProgressActive = false;

      ::collection::count m_iLastInlineProgressLength = 0;

     
      application();
      ~application() override;


      virtual void do_launch();

      void run() override;

      void end_inline_progress();


      virtual void on_launch_main_status(const ::scoped_string& scopedstr);
      virtual void on_launch_detail_status(const ::scoped_string& scopedstr);
      virtual void on_launch_progress_status(const ::scoped_string& scopedstr);
      virtual void on_launch_error_status(const ::scoped_string& scopedstr);
      virtual void on_going_to_launch();
      virtual void on_launched();


   };



} // namespace launch



