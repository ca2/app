#include "desktop_portal.h"

#include <algorithm>
#include <gio/gio.h>

namespace desktop_portal
{
   namespace
   {
      constexpr auto service = "org.freedesktop.portal.Desktop";
      constexpr auto object = "/org/freedesktop/portal/desktop";
      constexpr auto request_interface = "org.freedesktop.portal.Request";
      constexpr int dbus_timeout_ms = 10000;

      struct pending_request
      {
         GMainLoop * loop;
         std::string object_path;
         GVariant * response = nullptr;
      };

      void receive_response(GDBusConnection *, const gchar *, const gchar * path,
         const gchar *, const gchar *, GVariant * parameters, gpointer data)
      {
         auto & pending = *static_cast<pending_request *>(data);
         if (pending.object_path == path && !pending.response
            && g_variant_is_of_type(parameters, G_VARIANT_TYPE("(ua{sv})")))
         {
            pending.response = g_variant_ref(parameters);
            g_main_loop_quit(pending.loop);
         }
      }

      gboolean request_timeout(gpointer data)
      {
         g_main_loop_quit(static_cast<GMainLoop *>(data));
         return G_SOURCE_REMOVE;
      }

      GVariant * create_filters(const file_request & request)
      {
         GVariantBuilder filters;
         g_variant_builder_init(&filters, G_VARIANT_TYPE("a(sa(us))"));
         for (const auto & filter : request.filters)
         {
            GVariantBuilder patterns;
            g_variant_builder_init(&patterns, G_VARIANT_TYPE("a(us)"));
            for (const auto & pattern : filter.patterns)
               g_variant_builder_add(&patterns, "(us)", 0u, pattern.c_str());
            g_variant_builder_add(&filters, "(s@a(us))", filter.name.c_str(),
               g_variant_builder_end(&patterns));
         }
         return g_variant_ref_sink(g_variant_builder_end(&filters));
      }
   }

   file_response choose_files(const file_request & request)
   {
      file_response result;
      g_autoptr(GError) error = nullptr;
      g_autoptr(GDBusConnection) bus = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, &error);
      if (!bus)
      {
         result.error = error->message;
         return result;
      }

      g_autofree gchar * uuid = g_uuid_string_random();
      std::string token = "ca2_" + std::string(uuid);
      std::replace(token.begin(), token.end(), '-', '_');
      std::string sender = g_dbus_connection_get_unique_name(bus) + 1;
      std::replace(sender.begin(), sender.end(), '.', '_');

      g_autoptr(GMainContext) context = g_main_context_new();
      g_autoptr(GMainLoop) loop = g_main_loop_new(context, FALSE);
      pending_request pending{loop, std::string(object) + "/request/" + sender + "/" + token};

      GVariantBuilder options;
      g_variant_builder_init(&options, G_VARIANT_TYPE_VARDICT);
      g_variant_builder_add(&options, "{sv}", "handle_token", g_variant_new_string(token.c_str()));
      if (!request.save)
      {
         g_variant_builder_add(&options, "{sv}", "directory", g_variant_new_boolean(request.directory));
         g_variant_builder_add(&options, "{sv}", "multiple", g_variant_new_boolean(request.multiple));
      }
      if (!request.start_directory.empty())
         g_variant_builder_add(&options, "{sv}", "current_folder",
            g_variant_new_bytestring(request.start_directory.c_str()));
      g_autoptr(GVariant) filters = create_filters(request);
      if (!request.filters.empty())
         g_variant_builder_add(&options, "{sv}", "filters", filters);

      g_main_context_push_thread_default(context);
      // Subscribe before sending the request, including for an immediate portal reply.
      const auto subscription = g_dbus_connection_signal_subscribe(bus, service, request_interface,
         "Response", nullptr, nullptr, G_DBUS_SIGNAL_FLAGS_NONE, receive_response, &pending, nullptr);

      const char * title = request.directory ? "Select Folder" : request.save ? "Save File" : "Open File";
      g_autoptr(GVariant) handle = g_dbus_connection_call_sync(bus, service, object,
         "org.freedesktop.portal.FileChooser", request.save ? "SaveFile" : "OpenFile",
         g_variant_new("(ss@a{sv})", "", title, g_variant_builder_end(&options)),
         G_VARIANT_TYPE("(o)"), G_DBUS_CALL_FLAGS_NONE, dbus_timeout_ms, nullptr, &error);
      if (handle)
      {
         const gchar * path = nullptr;
         g_variant_get(handle, "(&o)", &path);
         pending.object_path = path;
         g_autoptr(GSource) timeout = g_timeout_source_new_seconds(15 * 60);
         g_source_set_callback(timeout, request_timeout, loop, nullptr);
         g_source_attach(timeout, context);
         if (!pending.response)
            g_main_loop_run(loop);
         g_source_destroy(timeout);
      }
      g_dbus_connection_signal_unsubscribe(bus, subscription);
      g_main_context_pop_thread_default(context);

      g_autoptr(GVariant) response = pending.response;
      if (!handle)
      {
         result.error = error->message;
         return result;
      }
      if (!response)
      {
         result.error = "File chooser request timed out";
         g_autoptr(GVariant) closed = g_dbus_connection_call_sync(bus, service, pending.object_path.c_str(),
            request_interface, "Close", nullptr, nullptr, G_DBUS_CALL_FLAGS_NONE,
            dbus_timeout_ms, nullptr, nullptr);
         return result;
      }

      guint status = 0;
      GVariant * values = nullptr;
      g_variant_get(response, "(u@a{sv})", &status, &values);
      g_autoptr(GVariant) results = values;
      if (status != 0)
      {
         if (status != 1)
            result.error = "The desktop portal could not complete the file chooser request";
         return result;
      }

      g_autoptr(GVariant) uris = g_variant_lookup_value(results, "uris", G_VARIANT_TYPE("as"));
      if (uris)
      {
         GVariantIter iterator;
         g_variant_iter_init(&iterator, uris);
         const gchar * uri = nullptr;
         while (g_variant_iter_next(&iterator, "&s", &uri))
         {
            gchar * hostname = nullptr;
            g_autofree gchar * local_path = g_filename_from_uri(uri, &hostname, nullptr);
            g_autofree gchar * uri_hostname = hostname;
            if (local_path && (!uri_hostname || !*uri_hostname
               || g_ascii_strcasecmp(uri_hostname, "localhost") == 0))
               result.paths.emplace_back(local_path);
         }
      }

      g_autoptr(GVariant) selected = g_variant_lookup_value(results, "current_filter", G_VARIANT_TYPE("(sa(us))"));
      if (selected)
      {
         for (gsize index = 0; index < request.filters.size(); ++index)
         {
            g_autoptr(GVariant) filter = g_variant_get_child_value(filters, index);
            if (g_variant_equal(selected, filter))
            {
               result.selected_filter = static_cast<int>(index);
               break;
            }
         }
      }
      else if (request.filters.size() == 1)
      {
         result.selected_filter = 0;
      }
      return result;
   }
}
