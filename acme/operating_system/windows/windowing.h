//
// Created by camilo on 2024-12-05 17:05 <3ThomasBorregaardSorensen!!
//
#pragma once


#include "acme/windowing/windowing.h"
#include "acme/_operating_system.h"


namespace windows
{



   struct os_window_handle
   {

      HWND m_hwnd;

   };

   class window;


   class CLASS_DECL_ACME windowing :
      virtual public ::acme::windowing::windowing
   {
   protected:

      ::map < HWND, ::pointer < ::windows::window > > m_hwndwindowmap;


   public:


      static ::pointer< ::windows::windowing > g_pwindowswindowing;

      
      windowing();
      ~windowing() override;


      virtual void _set_hwnd_window(HWND hwnd, ::windows::window* pwindow);
      virtual ::windows::window* _get_hwnd_window(HWND hwnd);

      ::acme::windowing::window *
      acme_windowing_window(const ::operating_system::window &operatingsystemwindow) override;
   
      void add_window(::acme::windowing::window * pacmewindowingwindow);

      void each_window(const ::function < void(::acme::windowing::window * pacmewindowingwindow) > & function) override;

      ::operating_system::window operating_system_window(const ::wparam &wparam) override;

      ::operating_system::window operating_system_window(const ::lparam &lparam) override;

      void run_loop2(::task *ptask);

      void destroy() override;

   };


   void dump_child_window_hierarchy(const ::operating_system::window & operatingsystemwindow);


} // namespace windows


CLASS_DECL_ACME HWND get_task_main_hwnd(::task *ptask);
CLASS_DECL_ACME HWND get_main_hwnd();



