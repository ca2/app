#include "platform.h"
#include "core/user/userex/dialog.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "berg/user/form/document.h"
#include "berg/user/form/impact.h"
#include "berg/user/simple/frame_window.h"
#include "berg/user/experience/frame.h"
#include "berg/user/experience/control_box.h"
#include "berg/user/experience/button.h"
#include "acme/filesystem/file/folder_importer.h"
#include "acme/filesystem/file/file.h"
#include "acme/user/interface/message_box.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/parallelization/synchronous_lock.h"
#include "apex/filesystem/fs/set.h"
#include "aura/user/user/check_box.h"
#include "impact_base.h"
#include "paste_conflict.h"
#include "document.h"
#include "tab_impact.h"
#include "data.h"
#include "operation/document.h"
#include "operation/thread.h"
#include "operation/operation.h"
#include "acme/constant/id.h"
#include "acme/filesystem/file/item.h"
#include "acme/handler/extended_topic.h"
#include "acme/handler/topic.h"
#include "acme/platform/application.h"
#include "acme/platform/session.h"
#include "acme/platform/system.h"
#include "aura/user/user/copydesk.h"
#include "aura/message/user.h"
#include "aura/user/user/frame_interaction.h"
#include "core/platform/application.h"
#if defined(LINUX) || defined(__LINUX__)
#include <pthread.h>
#include <sched.h>
#endif


namespace
{
   class paste_progress_bar : public ::user::interaction
   {
   public:
      ::f64 m_rate = 0.0;
      ::f64_size get_preferred_size(::draw2d::graphics_pointer &) override { return {420, 18}; }
      void resize_to_fit(::draw2d::graphics_pointer &) override { set_size({420, 18}); }
      void _001OnDraw(::draw2d::graphics_pointer & graphics) override
      {
         auto bounds = rectangle();
         graphics->fill_rectangle(bounds, argb(255, 220, 220, 220));
         bounds.right = bounds.left + bounds.width() * m_rate;
         graphics->fill_rectangle(bounds, argb(255, 40, 130, 220));
      }
   };
   class paste_progress_dialog : public ::userex::dialog
   {
   public:
      ::pointer<::user::still> m_status;
      ::pointer<::user::button> m_cancel;
      ::pointer<paste_progress_bar> m_progress;
      bool m_bCancelled = false;
      bool m_bFinished = false;
      paste_progress_dialog() { m_bResizable = false; defer_create_synchronization(); }
      void set_close_button_enabled(bool bEnable)
      {
         if (m_pframe && m_pframe->m_pframe)
         {
            if (auto pcontrolbox = m_pframe->m_pframe->get_control_box())
            {
               if (auto pclose = pcontrolbox->get_box_button(::experience::e_button_close))
               {
                  pclose->enable_window(bEnable);
                  pclose->set_need_redraw();
               }
            }
         }
      }
      void request_cancel_or_close()
      {
         ::pointer<paste_progress_dialog> keepAlive = this;
         bool finished;
         bool alreadyCancelled;
         {
            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            finished = m_bFinished;
            alreadyCancelled = m_bCancelled;
            if (!finished) m_bCancelled = true;
         }
         if (finished)
         {
            EndModalLoop("close");
         }
         else if (!alreadyCancelled)
         {
            m_status->set_window_text("Stopping transfer...");
            m_cancel->enable_window(false);
            set_close_button_enabled(false);
            m_status->set_need_redraw();
            m_pform->post_redraw();
         }
      }
      void on_frame_close(::message::message * pmessage)
      {
         if (pmessage) pmessage->m_bRet = true;
         request_cancel_or_close();
      }
      ::i32_bool on_init_dialog() override
      {
         if (!::userex::dialog::on_init_dialog()) return false;
         m_pformdocument->set_title("Paste files");
         USER_MESSAGE_LINK(::user::e_message_close, m_pframe, this, &paste_progress_dialog::on_frame_close);
         auto column = create_line_layout(m_pform, ::e_orientation_vertical);
         column->set_position({16, 16});
         m_status = create_label<::user::still>(column, "Preparing to paste files into the selected folder...");
         m_progress = create_newø<paste_progress_bar>();
         m_progress->create_child(column);
         m_progress->display();
         m_cancel = create_button(column, "Cancel");
         m_cancel->m_callbackOnAction = [this](::user::interaction *, ::item *, ::user::activation_token *)
         {
            request_cancel_or_close();
            return true;
         };
         return true;
      }
      bool cancelled()
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         return m_bCancelled;
      }
      void update(const ::string & text, ::f64 rate)
      {
         ::pointer<paste_progress_dialog> dialog = this;
         m_pform->user_post([dialog, text, rate]()
         {
            if (dialog->cancelled()) return;
            dialog->m_progress->m_rate = rate;
            dialog->m_progress->set_need_redraw();
            dialog->m_status->set_window_text(text);
            dialog->m_status->set_need_redraw();
            dialog->m_pform->post_redraw();
         });
      }
      void dismiss(const ::atom & idResult)
      {
         ::pointer<paste_progress_dialog> dialog = this;
         m_pform->user_post([dialog, idResult]()
         {
            {
               _synchronous_lock lock(dialog->synchronization());
               dialog->m_bFinished = true;
            }
            dialog->EndModalLoop(idResult);
         });
      }
      void finish(const ::string & text)
      {
         ::pointer<paste_progress_dialog> dialog = this;
         m_pform->user_post([dialog, text]()
         {
            {
               _synchronous_lock lock(dialog->synchronization());
               dialog->m_bFinished = true;
            }
            dialog->m_status->set_window_text(text);
            dialog->m_status->set_need_redraw();
            dialog->m_cancel->set_window_text("Close");
            dialog->m_cancel->enable_window(true);
            dialog->set_close_button_enabled(true);
            dialog->m_pform->post_redraw();
         });
      }
   };

   class paste_conflict_dialog : public ::userex::dialog
   {
   public:
      ::string m_strName;
      ::pointer<::user::check_box> m_pcheckboxApplyToNext;
      ::pointer<::user::button> m_pbuttonReplace;
      ::pointer<::user::button> m_pbuttonSkip;
      ::pointer<::user::button> m_pbuttonCancel;
      ::filemanager::paste_conflict_choice m_choice;
      bool m_bAnswered = false;
      manual_reset_happening m_happeningAnswered;

      paste_conflict_dialog() { m_bResizable = false; defer_create_synchronization(); }

      void resolve_choice(::filemanager::enum_paste_conflict_action eaction)
      {
         ::pointer<paste_conflict_dialog> keepAlive = this;
         bool bApplyToNext = (eaction == ::filemanager::enum_paste_conflict_action::e_replace
            || eaction == ::filemanager::enum_paste_conflict_action::e_skip)
            && m_pcheckboxApplyToNext && m_pcheckboxApplyToNext->is_checked();
         {
            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            if (m_bAnswered) return;
            m_choice = {eaction, bApplyToNext};
            m_bAnswered = true;
         }
         ::atom idResult = eaction == ::filemanager::enum_paste_conflict_action::e_replace ? ::atom("replace")
            : eaction == ::filemanager::enum_paste_conflict_action::e_skip ? ::atom("skip") : ::atom("cancel");
         EndModalLoop(idResult);
         m_happeningAnswered.set_happening();
      }

      void cancel_from_outside()
      {
         ::pointer<paste_conflict_dialog> dialog = this;
         if (m_pform)
         {
            m_pform->user_post([dialog]()
            {
               dialog->resolve_choice(::filemanager::enum_paste_conflict_action::e_cancel);
            });
         }
         else
         {
            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            if (!m_bAnswered)
            {
               m_choice = {::filemanager::enum_paste_conflict_action::e_cancel, false};
               m_bAnswered = true;
            }
            m_happeningAnswered.set_happening();
         }
      }

      void on_frame_close(::message::message * pmessage)
      {
         if (pmessage) pmessage->m_bRet = true;
         resolve_choice(::filemanager::enum_paste_conflict_action::e_cancel);
      }

      void OnCancel() override
      {
         resolve_choice(::filemanager::enum_paste_conflict_action::e_cancel);
      }

      ::i32_bool on_init_dialog() override
      {
         if (!::userex::dialog::on_init_dialog()) return false;
         m_pformdocument->set_title("File already exists");
         USER_MESSAGE_LINK(::user::e_message_close, m_pframe, this, &paste_conflict_dialog::on_frame_close);
         auto column = create_line_layout(m_pform, ::e_orientation_vertical);
         column->set_position({16, 16});
         create_label<::user::still>(column, "\"" + m_strName + "\" already exists in the destination folder.");
         create_label<::user::still>(column, "Do you want to replace it or skip it?");

         auto checkRow = create_line_layout(column, ::e_orientation_horizontal);
         m_pcheckboxApplyToNext = create_check_box<::user::check_box>(checkRow, "");
         m_pcheckboxApplyToNext->set_check(false, ::e_source_initialize);
         create_label<::user::still>(checkRow, "Apply this choice to next similar cases");

         auto buttonRow = create_line_layout(column, ::e_orientation_horizontal);
         m_pbuttonReplace = create_button(buttonRow, "Replace");
         m_pbuttonSkip = create_button(buttonRow, "Skip");
         m_pbuttonCancel = create_button(buttonRow, "Cancel");

         m_pbuttonReplace->m_callbackOnAction = [this](::user::interaction *, ::item *, ::user::activation_token *)
         {
            resolve_choice(::filemanager::enum_paste_conflict_action::e_replace);
            return true;
         };
         m_pbuttonSkip->m_callbackOnAction = [this](::user::interaction *, ::item *, ::user::activation_token *)
         {
            resolve_choice(::filemanager::enum_paste_conflict_action::e_skip);
            return true;
         };
         m_pbuttonCancel->m_callbackOnAction = [this](::user::interaction *, ::item *, ::user::activation_token *)
         {
            resolve_choice(::filemanager::enum_paste_conflict_action::e_cancel);
            return true;
         };
         return true;
      }

      bool answered()
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         return m_bAnswered;
      }

      ::filemanager::paste_conflict_choice choice()
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         return m_choice;
      }

      void wait_step(const class ::time & duration)
      {
         m_happeningAnswered.wait(duration);
      }
   };
}

filemanager_impact_base::filemanager_impact_base()
{

   m_bEditConnectInit = false;
   //m_pfsdata = nullptr;
   //m_pfilemanagerdocument = nullptr;

}


filemanager_impact_base::~filemanager_impact_base()
{

}


// ::core::application* filemanager_impact_base::get_app()
// {
//
//    auto papplication = application();
//
//    return ::is_set(papplication) ? papplication : nullptr;
//
// }
//
//
// ::core::session* filemanager_impact_base::get_session()
// {
//
//    auto pacmesession = session();
//
//    return ::is_set(pacmesession) ? pacmesession : nullptr;
//
// }
//
//
// ::core::system* filemanager_impact_base::get_system()
// {
//
//    auto pacmesystem = system();
//
//    return ::is_set(pacmesystem) ? pacmesystem : nullptr;
//
// }


::filemanager::document * filemanager_impact_base::get_document()
{

   return filemanager_document();

}


::filemanager::data * filemanager_impact_base::filemanager_data()
{

   return filemanager_document()->filemanager_data();

}


//void filemanager_impact_base::initialize_impact(::user::document * pdocument)
//{
//
//   ::user::impact::initialize_impact(pdocument);
//
//   //m_pfilemanagerdocument = pdocument;
//
//   //m_pfsdata = filemanager_data()->fs_data();
//
//}


void filemanager_impact_base::install_message_routing(::channel * pchannel)
{

   ::user::impact::install_message_routing(pchannel);

   add_command_prober("edit_paste", { this,  &filemanager_impact_base::_001OnUpdateEditPaste });

   add_command_handler("edit_paste", { this,  &filemanager_impact_base::_001OnEditPaste });

   USER_MESSAGE_LINK(WM_APP + 1024,pchannel,this,&filemanager_impact_base::_001OnOperationDocMessage);

}


::file::item * filemanager_impact_base::filemanager_item()
{

   auto pdocument = filemanager_document();

   if (!pdocument)
   {

      return nullptr;

   }

   return pdocument->filemanager_item();

}


//::pointer<::fs::data>filemanager_impact_base::fs_data()
//{
//
//   return filemanager_document()->fs_data();
//
//}


::file::path filemanager_impact_base::filemanager_path()
{

   return filemanager_item()->user_path();

}


::filemanager::document * filemanager_impact_base::filemanager_document()
{
   
   return dynamic_cast < ::filemanager::document *>(::user::impact::get_document()); 

}


//virtual ::filemanager::data *                   filemanager_data();
::fs::set * filemanager_impact_base::fs_data() 
{
   
   return filemanager_data()->fs_data(); 

}


::filemanager::filemanager * filemanager_impact_base::filemanager()
{
   return get_app()->filemanager(); 
}
//
//::filemanager::document * filemanager_impact_base::filemanager_document()
//{
//
//   return dynamic_cast <::filemanager::document * > (get_document());
//
//}


//::filemanager::data * filemanager_impact_base::get_document()
//{
//
//   return  filemanager_document()->get_document();
//
//}


void filemanager_impact_base::_001Refresh()
{

   filemanager_document()->_001Refresh();

}


void filemanager_impact_base::browse_sync(const ::action_context & context)
{

   __UNREFERENCED_PARAMETER(context);

}


void filemanager_impact_base::knowledge(const ::file::path & pathUser, const ::action_context & context)
{

   __UNREFERENCED_PARAMETER(pathUser);
   __UNREFERENCED_PARAMETER(context);

}


void filemanager_impact_base::_001OnUpdateEditPaste(::message::message * pmessage)
{

   ::pointer<::message::command>pcommand(pmessage);

   auto pcopydesk = copydesk();

   bool bHasFile = false;

   if (::is_set(pcopydesk))
   {

      try
      {

         bHasFile = pcopydesk->has_filea();

      }
      catch (...)
      {

         bHasFile = false;

      }

   }

   pcommand->enable(bHasFile);

   pmessage->m_bRet = true;

}


void filemanager_impact_base::_001OnEditPaste(::message::message * pmessage)
{

   __UNREFERENCED_PARAMETER(pmessage);

   ::file::listing_base listing;

   ::user::copydesk::enum_op eop = ::user::copydesk::e_op_copy;

   auto pcopydesk = copydesk();
   
   bool bOk = pcopydesk->get_filea(listing, eop);
   information() << "File Manager Paste: clipboard read " << bOk << ", files " << listing.size();

   if(!bOk || listing.is_empty())
   {

      ::pointer<filemanager_impact_base> impact = this;
      user_post([impact]()
      {
            REFDBG_POINTER(impact);
         auto message = impact->create_newø<::user_interface::message_box>();
         message->initialize_message_box("The clipboard contains no files to paste. Select files and use Copy first.", "Paste files");
         message->display(e_display_normal, {});
      });
      pmessage->m_bRet = true;

      return;

   }

   string strDir;

   strDir = filemanager_item()->user_path();

   auto provider = fs_data()->path_data(strDir);
   ::cast<::file::folder_importer> importer = provider;
   {
      pmessage->m_bRet = true;
      ::pointer<filemanager_impact_base> impact = this;
      ::pointer<::user::interaction> powner = parent_frame();
      // Dialog creation uses user_send -> main_send; run off the GTK main thread to avoid deadlocking.
      user_post([this, impact, powner, importer, listing, strDir, eop]()
      {
         ::pointer<paste_progress_dialog> dialog;
         try
         {
            dialog = create_newø<paste_progress_dialog>();
            dialog->m_pdialogOwner = powner;
            if (!dialog->show()) throw ::exception(error_failed, "Could not display paste progress");
         }
         catch (const ::exception & exception)
         {
            auto message = create_newø<::user_interface::message_box>();
            message->initialize_message_box(exception.get_message(), "Paste files");
            message->display(e_display_normal, {});
            return;
         }
         catch (...)
         {
            auto message = create_newø<::user_interface::message_box>();
            message->initialize_message_box("Could not display paste progress.", "Paste files");
            message->display(e_display_normal, {});
            return;
         }
         impact->get_document()->fork([impact, powner, dialog, importer, listing, strDir, eop]()
         {
            ::task_set_name("filemanager:paste");
            ::parallelization::set_priority(::e_priority_idle);
#if defined(LINUX) || defined(__LINUX__)
            {
               sched_param sp{};
               pthread_setschedparam(pthread_self(), SCHED_IDLE, &sp);
            }
#endif
            struct watch_suppress_guard
            {
               ::pointer<::filemanager::document> doc;
               explicit watch_suppress_guard(::filemanager::document * d) : doc(d)
               {
                  if (doc) doc->m_iWatchRefreshSuppress.fetch_add(1, std::memory_order_relaxed);
               }
               ~watch_suppress_guard()
               {
                  if (doc) doc->m_iWatchRefreshSuppress.fetch_sub(1, std::memory_order_relaxed);
               }
            } watchGuard(impact->get_document());
            ::collection::count completed = 0;
            ::collection::count skipped = 0;
            ::collection::count processed = 0;
            ::filemanager::paste_conflict_state conflictState;
            class ::time timeLastProgressUpdate;
            auto promptConflict = [&](const ::string & conflictName) -> ::filemanager::paste_conflict_choice
            {
               dialog->update("Waiting for confirmation: " + conflictName,
                  processed / (::f64)listing.size());
               REFDBG_POINTER(impact);
               auto conflictDialog = impact->create_newø<paste_conflict_dialog>();
               conflictDialog->m_strName = conflictName;
               conflictDialog->m_pdialogOwner = dialog->m_pframe
                  ? ::pointer<::user::interaction>(dialog->m_pframe) : powner;
               impact->user_post([conflictDialog]()
               {
                  try
                  {
                     if (!conflictDialog->show())
                        conflictDialog->cancel_from_outside();
                  }
                  catch (...)
                  {
                     conflictDialog->cancel_from_outside();
                  }
               });
               while (::task_get_run() && !dialog->cancelled() && !conflictDialog->answered())
               {
                  conflictDialog->wait_step(200_ms);
               }
               if (!conflictDialog->answered())
               {
                  conflictDialog->cancel_from_outside();
                  return {::filemanager::enum_paste_conflict_action::e_cancel, false};
               }
               return conflictDialog->choice();
            };
            try
            {
               auto filesystem = impact->fs_data();
               for (const auto & source : listing)
               {
                  if (dialog->cancelled()) throw ::exception(error_cancelled, "Paste cancelled");
                  if (processed > 0) preempt(15_ms);
                  ::file::image_info info;
                  auto displayName = source.name();
                  if (filesystem && filesystem->get_file_image_info(source, info) && info.m_strName.has_character())
                     displayName = info.m_strName;
                  int lastPercent = -1;
                  auto progress = [&](::f64 rate)
                  {
                     if (dialog->cancelled()) return false;
                     int percent = (int)(rate * 100.0);
                     if (percent != lastPercent
                        && (timeLastProgressUpdate == 0_s || timeLastProgressUpdate.elapsed() >= 200_ms))
                     {
                        lastPercent = percent;
                        timeLastProgressUpdate.Now();
                        dialog->update("File " + ::as_string(processed + 1) + " of " + ::as_string(listing.size())
                           + ": " + displayName + " (" + ::as_string(percent) + "%)",
                           (processed + rate) / (::f64)listing.size());
                     }
                     return true;
                  };
                  if (importer)
                  {
                     importer->import_file(strDir, source, progress);
                  }
                  else
                  {
                     auto name = displayName;
                     // Provider display names must remain a single destination filename.
                     if (name.is_empty() || name == "." || name == ".."
                        || name.contains("/") || name.contains("\\") || name.contains(":"))
                        throw ::exception(error_bad_argument, "Invalid source filename");
                     auto destination = impact->application()->defer_process_path(::file::path(strDir) / name);
                     if (destination.contains("://"))
                        throw ::exception(error_not_supported, "This destination does not support pasting files.");
                     bool bDestIsFile = impact->file()->exists(destination);
                     bool bDestIsDir = impact->directory()->is(destination);
                     bool bReplace = false;
                     if (bDestIsFile || bDestIsDir)
                     {
                        auto action = conflictState.resolve(name, promptConflict);
                        if (action == ::filemanager::enum_paste_conflict_action::e_cancel)
                           throw ::exception(error_cancelled, "Paste cancelled");
                        if (action == ::filemanager::enum_paste_conflict_action::e_skip)
                        {
                           ++skipped;
                           ++processed;
                           continue;
                        }
                        bReplace = true;
                     }
                     bool bSourceIsDir = filesystem->is_dir(source) > 0;
                     if (bReplace)
                     {
                        if (!bSourceIsDir && bDestIsDir)
                           throw ::exception(error_failed, "Cannot replace existing folder with file: " + name);
                        if (bSourceIsDir && bDestIsFile)
                           throw ::exception(error_failed, "Cannot replace existing file with folder: " + name);
                     }
                     progress(0.0);
                     if (bSourceIsDir)
                     {
                        auto localSource = impact->application()->defer_process_path(source);
                        if (localSource.contains("://"))
                           throw ::exception(error_not_supported, "Copying virtual folders is not supported; select files instead.");
                        if (localSource == destination)
                           throw ::exception(error_failed, "Source and destination are the same folder: " + name);
                        impact->file()->copy(destination, localSource, !bReplace);
                     }
                     else
                     {
                        if (!source.contains("://") && impact->application()->defer_process_path(source) == destination)
                           throw ::exception(error_failed, "Source and destination are the same file: " + name);
                        // Open through the owning provider so virtual URIs download correctly.
                        auto input = filesystem->get_file(source, ::file::e_open_read | ::file::e_open_binary);
                        if (!input) throw ::exception(error_failed, "Could not open source file");
                        if (dialog->cancelled()) throw ::exception(error_cancelled, "Paste cancelled");
                        impact->file()->copy(destination, input, !bReplace);
                     }
                     progress(1.0);
                  }
                  ++completed;
                  ++processed;
                  // Never delete a cut source until the destination copy succeeds.
                  if (eop == ::user::copydesk::e_op_cut) impact->file()->erase(source);
               }
               dialog->dismiss("ok");
            }
            catch (const ::exception & exception)
            {
               if (dialog->cancelled() || exception.m_estatus == error_cancelled)
               {
                  dialog->dismiss("cancel");
               }
               else
               {
                  ::string strSummary = ::as_string(completed) + " file(s) completed";
                  if (skipped > 0) strSummary += ", " + ::as_string(skipped) + " skipped";
                  dialog->finish(exception.get_message() + " (" + strSummary + ")");
               }
            }
            catch (...)
            {
               if (dialog->cancelled())
               {
                  dialog->dismiss("cancel");
               }
               else
               {
                  ::string strSummary = ::as_string(completed) + " file(s) completed";
                  if (skipped > 0) strSummary += ", " + ::as_string(skipped) + " skipped";
                  dialog->finish("Paste failed. " + strSummary + ".");
               }
            }
            impact->user_post([impact]() { impact->_001Refresh(); });
         });
      });
      return;
   }


}


void filemanager_impact_base::_001OnOperationDocMessage(::message::message * pmessage)
{

   ::pointer<::user::message>pusermessage(pmessage);

   if(pusermessage->m_wparam == 4096)
   {

      if(pusermessage->m_lparam == 0)
      {

         _001Refresh();

      }

   }

}



void filemanager_impact_base::handle(::topic * ptopic, ::handler_context * phandlercontext)
{

   ::user::impact::handle(ptopic, phandlercontext);

   if (ptopic->id() == id_initialize)
   {

      //if (filemanager_document() == ptopic->cast < ::user::document >(id_document))
      //{

      //   //::pointer<::database::client>pclient = parent_frame();

      //   //if (pclient != nullptr && !::string(pclient->id()).contains("::frame"))
      //   //{

      //   //   string str;

      //   //   str.formatf("frame(%s)", ::string(get_document()->id()).c_str());

      //   //   pclient->set_data_key_modifier(str);

      //   //}

      //}

   }
   else if (ptopic->id() == id_synchronize_path)
   {

      ::pointer<::core::application>papp = get_app();

      auto pfileitemTopic = ptopic->_extended_topic()->m_pfileitem;

      if (pfileitemTopic)
      {

         bool bSameFilePath = false;

         if (::is_set(filemanager_item()))
         {

            ::file::path pathTopicFinal = ptopic->_extended_topic()->m_pfileitem->final_path();

            ::file::path pathItemFinal = filemanager_item()->final_path();

            bSameFilePath = papp->is_equal_file_path(pathTopicFinal, pathItemFinal);

         }

         if (bSameFilePath)
         {

#define DBG_LOOP  1
            for (::collection::index i = 0; i < DBG_LOOP; i++)
            {

               browse_sync(ptopic->m_actioncontext + ::e_source_sync);

            }

         }
         else
         {

            ::file::path pathUser;

            pathUser = pfileitemTopic->user_path();

            knowledge(pathUser, ptopic->m_actioncontext + ::e_source_sync);

         }

         set_need_redraw();

      }

   }

}




