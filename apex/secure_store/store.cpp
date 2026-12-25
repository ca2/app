#include "platform.h"
#include "store.h"
#include "acme/platform/node.h"
#include "acme/user/interface/message_box.h"
#include "acme/filesystem/file/file.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "apex/platform/system.h"

namespace secure_store
{
   ::pointer<store> open_store(::particle * context)
   {
      auto implementation = context->node()->default_component_implementation("secure_store");
      if (implementation.is_empty())
         return context->create_newø<store>();

      auto & factory = context->system()->factory("secure_store", implementation);
      if (!factory) throw ::exception(error_resource, "Secure store component unavailable");
      auto backend = context->createø<store>(factory);
      if (!backend) throw ::exception(error_resource);
      return backend;
   }

   // Platforms without a credential vault can still use in-memory OAuth sessions.
   bool store::read(const string &, string &, string *) { return false; }
   bool store::write(const string &, const string &, const string *) { return false; }
   void store::erase(const string &) { throw ::interface_only(); }
   bool store::prompt(const string &, const string &, const string &, string &, string &) { return false; }

   bool store::confirm(const string & title, const string & message)
   {
      auto dialog = message_box(message, title, ::user::e_message_box_yes_no | ::user::e_message_box_default_button_2);
      if (!dialog) return false;
      dialog->display(e_display_normal, {});
      dialog->wait_for_dialog_response();
      return dialog->get_dialog_response() == e_dialog_result_yes;
   }

   void store::random_bytes(memory & bytes)
   {
      auto source = file()->get_file("/dev/urandom", ::file::e_open_read | ::file::e_open_binary | ::file::e_open_share_deny_none);
      if (!source || source->read(bytes.data(), bytes.size()) != bytes.size())
         throw ::exception(error_failed, "Secure random generator unavailable");
   }

   ::file::path store::local_folder()
   {
      return application()->appdata();
   }

   bool store::replace(const ::file::path & destination, const ::file::path & temporary)
   {
      file()->rename(destination, temporary);
      return file()->exists(destination) && !file()->exists(temporary);
   }
}
