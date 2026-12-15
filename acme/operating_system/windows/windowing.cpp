//
// Created by camilo on 2024-12-05 17:07 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "windowing.h"
#include "window.h"
#include "acme/platform/application.h"
#include "acme/user/user/interaction.h"
#include "acme/windowing/window.h"
#include "acme/_operating_system.h"
#include "acme/operating_system/windows/windows.h"
#include "acme/platform/user_interaction_sink.h"

BOOL CALLBACK windows_dump_child_window_hierarchy_EnumChildProc(HWND hwnd, LPARAM);


namespace windows
{


   
   //windowing * g_pwindowing = nullptr;

   ::pointer< ::windows::windowing > windowing::g_pwindowswindowing;


   windowing::windowing()
   {

      if (g_pwindowswindowing)
      {

         throw ::exception(error_failed, "windows::windowing already exists");

      }

      g_pwindowswindowing = this;

   }


   windowing::~windowing()
   {



   }

   
   void windowing::_set_hwnd_window(HWND hwnd, ::windows::window* pwindow)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      if (::is_set(pwindow))
      {

         pwindow->m_windowswindow = hwnd;

         m_hwndwindowmap[hwnd] = pwindow;

      }
      else
      {

         m_hwndwindowmap.erase(hwnd);

      }

   }
   
   
   ::windows::window* windowing::_get_hwnd_window(HWND hwnd)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      auto p = m_hwndwindowmap.find(hwnd);

      if (!p)
      {

         return nullptr;

      }

      return p->element2();

   }



   ::acme::windowing::window * windowing::acme_windowing_window(const ::operating_system::window & operatingsystemwindow)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      auto hwnd = ::as_HWND(operatingsystemwindow);

      auto pacmewindowingwindow = _get_hwnd_window(hwnd);

      return pacmewindowingwindow;

   }


   void windowing::add_window(::acme::windowing::window *pacmewindowingwindow) 
   {

      _synchronous_lock synchronouslock(this->synchronization()); 

      auto operatingsystemwindow = pacmewindowingwindow->operating_system_window();

      auto hwnd = ::as_HWND(operatingsystemwindow);

      ::cast < ::windows::window > pwindowswindow = pacmewindowingwindow;
      
      _set_hwnd_window(hwnd, pwindowswindow);
   
   }



   
   void windowing::each_window(const ::function<void(::acme::windowing::window *)> &function)
   {

      _synchronous_lock synchronouslock(this->synchronization());

      for (auto &pair: m_hwndwindowmap)
      {

         auto pacmewindowingwindow = pair.element2();

         if (::is_set(pacmewindowingwindow))
         {

            function(pacmewindowingwindow);

         }
      }

   }


   ::operating_system::window windowing::operating_system_window(const ::wparam &wparam)
   {

      ::operating_system::windows_window windowswindow(wparam.raw_cast<HWND>());

      return windowswindow.as_operating_system_window();
   
   }


   ::operating_system::window windowing::operating_system_window(const ::lparam &lparam)
   {

      ::operating_system::windows_window windowswindow(lparam.raw_cast<HWND>());

      return windowswindow.as_operating_system_window();

   }


   void windowing::run_loop2(::task* ptask)
   {

      MSG msg;

      while (GetMessage(&msg, nullptr, 0, 0))
      {

         BOOL handled = ptask->msg_translator_handlers(&msg);

         if (msg.message == ::user::e_message_kick_idle)
         {

            information("::user::e_message_kick_idle");

        }

         //m_pmainwindow->m_pclientsite->m_pinplacesite->m_pinplaceframe->m_pinplaceactiveobject->TranslateAccelerator(&msg);
         //
         //    handled = (hr == S_OK);
         //
         // }

         if (!handled)
         {

            TranslateMessage(&msg);
            DispatchMessage(&msg);

         }
         //next:

         if (!PeekMessage(&msg, nullptr, 0, 0, PM_NOREMOVE))
         {

            ptask->task_iteration();

         }

      }


   }


   void windowing::destroy()
   {

      ::acme::windowing::windowing::destroy();

      if (g_pwindowswindowing == this)
      {
         
         g_pwindowswindowing.release();

      }
      else
      {

         throw ::exception(error_failed, "windows::windowing is not the current instance");

      }

   }



   void _dump_child_window_hierarchy(HWND hwnd)
   {

      OutputDebugString(L"\n=== WINDOW HIERARCHY ===\n");

      EnumChildWindows(
          hwnd,
          &::windows_dump_child_window_hierarchy_EnumChildProc,
          0);

      OutputDebugString(L"========================\n");

   }


   void dump_child_window_hierarchy(const ::operating_system::window & operatingsystemwindow)
   {

      auto hwnd = ::as_HWND(operatingsystemwindow);

      _dump_child_window_hierarchy(hwnd);

   }


} // namespace windows


HWND get_task_main_hwnd(::task * ptask)
{

   if (::is_set(ptask))
   {

      auto pacmeuserinteractionMain = ptask->main_acme_user_interaction();

      if (::is_set(pacmeuserinteractionMain))
      {

         auto pacmewindowingwindowMain = pacmeuserinteractionMain->acme_windowing_window();

         if (::is_set(pacmewindowingwindowMain))
         {

            ::windows::os_window_handle oswindowhandle{};

            pacmewindowingwindowMain->get_os_window_handle(&oswindowhandle, sizeof(oswindowhandle));

            if (oswindowhandle.m_hwnd)
            {

               return oswindowhandle.m_hwnd;
            }
         }
      }
   }

   return nullptr;

}


HWND get_main_hwnd()
{

   auto ptask = ::get_task();

   HWND hwndMain = get_task_main_hwnd(ptask);

   if (::is_set(hwndMain))
   {

      return hwndMain;

   }

   auto papplication = ::system()->application();

   if (::is_set(papplication) && papplication != ptask)
   {

      hwndMain = get_task_main_hwnd(ptask);

      if (::is_set(hwndMain))
      {

         return hwndMain;
      }
   }

   return nullptr;


}




CLASS_DECL_ACME enum_dialog_result simple_ui_message_box(
   const ::user_interaction_sink& userinteractionsink,
   const ::scoped_string& scopedstrMessage,
   const ::scoped_string& scopedstrCaption,
   const ::user::e_message_box& emessagebox)
{

   ::u32 uType = 0;
   
   uType = ::windows::message_box_to_windows_message_box(emessagebox);

   auto operatingsystemwindow = userinteractionsink.best_effort_operating_system_window();

   auto hwnd = ::as_HWND(operatingsystemwindow);

   auto iResult = ::MessageBox(hwnd, ::wstring(scopedstrMessage), ::wstring(scopedstrCaption), uType);

   auto edialogresult = ::windows::windows_message_box_result_to_dialog_result(iResult);

   return edialogresult;

}


BOOL CALLBACK windows_dump_child_window_hierarchy_EnumChildProc(HWND hwnd, LPARAM)
{
   wchar_t className[256] = {};
   wchar_t windowText[256] = {};

   GetClassName(hwnd, className, 256);
   GetWindowText(hwnd, windowText, 256);

   RECT rc;
   GetWindowRect(hwnd, &rc);

   wchar_t buffer[1024] = {};

#if defined(__REACTOS__)
   _snwprintf(buffer, 1023,
#else
   swprintf_s(buffer,
#endif
       L"HWND=%p\nClass=%s\nText=%s\nRect=(%ld,%ld)-(%ld,%ld)\nVisible=%d\n\n",
       hwnd,
       className,
       windowText,
       rc.left,
       rc.top,
       rc.right,
       rc.bottom,
       IsWindowVisible(hwnd));

   buffer[1023] = 0;
   OutputDebugString(buffer);

   ::windows::_dump_child_window_hierarchy(hwnd);

   return TRUE;
}

