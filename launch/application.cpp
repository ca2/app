// From application_build_helper to implement.cpp by camilo on 2021-12-17 21:04 BRT <3ThomasBorregaardSørensen!!
#include "platform.h"
#include "application.h"
#include "launch.h"
#include <stdio.h>


IMPLEMENT_APPLICATION_FACTORY(launch);

namespace launch
{


   application::application()
   {

      m_iExitCode = 0;

   }


   application::~application()
   {

      end_inline_progress();

   }


   void application::end_inline_progress()
   {

      if (m_bInlineProgressActive)
      {

         ::fputc('\n', stdout);

         ::fflush(stdout);

         m_bInlineProgressActive = false;

         m_iLastInlineProgressLength = 0;

      }

   }


   void application::do_launch()
   {
   
      construct_newø(m_plaunch);

      m_plaunch->m_plaunchapplication = this;

      m_plaunch->m_strLaunchAppId = m_strLaunchAppId;

      m_plaunch->do_launch();

   }


   void application::on_launch_main_status(const ::scoped_string& scopedstrMain)
   {

      end_inline_progress();

      print_line(scopedstrMain);

   }


   void application::on_launch_detail_status(const ::scoped_string& scopedstrDetail)
   {

      end_inline_progress();

      information() << scopedstrDetail;

   }


   void application::on_launch_progress_status(const ::scoped_string& scopedstrProgress)
   {

      ::string str(scopedstrProgress);

      ::collection::count iLen = str.length();

      ::printf("\r%s", str.c_str());

      for (::collection::count i = iLen; i < m_iLastInlineProgressLength; i++)
      {

         ::fputc(' ', stdout);

      }

      ::fflush(stdout);

      m_bInlineProgressActive = true;

      m_iLastInlineProgressLength = iLen;

   }


   void application::on_launch_error_status(const ::scoped_string& scopedstrDetail)
   {

      end_inline_progress();

      error() << scopedstrDetail;

   }


   void application::on_going_to_launch()
   {


   }


   void application::on_launched()
   {
   
   
   } 


   void application::run()
   {


      if (m_bRunAsLaunch)
      {

         do_launch();

      }
      else
      {

         ::platform::application::run();


      }


   }


} // namespace launch
