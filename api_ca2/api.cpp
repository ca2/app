// Created by camilo on 2021-11-05 16:34 PM <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "api.h"
#include "html_page.h"
#include "acme/filesystem/file/memory_file.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/prototype/mathematics/mathematics.h"
#include "acme/prototype/prototype/memory.h"
#include "acme/prototype/prototype/url.h"
#include "acme/platform/hyperlink.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/system.h"
#include "acme/prototype/datetime/datetime.h"
#include "apex/networking/application/application.h"
#include "apex/networking/application/application_socket.h"
#include "apex/networking/http/context.h"
#include "axis/platform/application.h"


#define DEBUG_THROTTLE 0
#define PARALLEL_UPDATE_USER 1

#ifdef WINDOWS_DESKTOP
#define timegm _mkgmtime
#endif
CLASS_DECL_ACME void generate_random_alphanumeric(void * p, memsize s);

namespace api_ca2
{


   api::api()
   {

      defer_create_synchronization();
      m_uAuthenticationAttempt = 0;
      m_bProbingProviders = false;
      m_bLandingTabOpen = false;
      m_bLandingNavigatedToProvider = false;
      m_bLandingTabClosed = false;

   }


   api::~api()
   {

   }


   string api::get_name_for_profile()
   {

      return "ca2";

   }

   void api::load_configuration()
   {
      // ca2 obtains its redirect identity from the application and credentials
      // from the saved login profile; no OAuth provider configuration is needed.
      m_setConfiguration.erase_all();
      ::pointer<::apex::application> papplication = get_app();
      papplication->m_papiCa2Authentication = this;
   }


   void api::clear_profile()
   {
      _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      // Invalidate waiters and callbacks from the previous browser attempt.
      ++m_uAuthenticationAttempt;
      m_bAuthenticated = false;
      m_bAuthenticating = false;
      m_bWaitingResponseFromUser = false;
      m_bProbingProviders = false;
      m_bLandingTabOpen = false;
      m_bLandingNavigatedToProvider = false;
      m_bLandingTabClosed = false;
      m_strState.empty();
      m_strAppLogin.empty();
      m_strAccountFallbackUrl.empty();
      m_strProvidersState.empty();
      m_strProvidersMessage.empty();
      m_payloadProviders.unset();
      m_strToken.empty();
      m_happeningResponse.set_happening();
      // Clear the saved token as well as appstate/applogin credentials.
      ::api::clear_profile();
   }


   bool api::user_seems_to_be_on_pre_login_screen() const
   {

      return m_timeLastNotifyOnPreLoginScreen.elapsed() < 1_min;

   }


   void api::ensure_authenticated()
   {
      // Login owns synchronization and profile loading is done once by the client.
      api_login();
   }


   void api::api_login()
   {
      if (!::task_get_run())
      {
         throw_exit_exception();
      }
      bool bOwner = false;
      ::u64 uAttempt;
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         if (m_bAuthenticated)
         {
            return;
         }
         if (!m_bWaitingResponseFromUser)
         {
            // Publish the attempt and arm its event before opening the browser.
            m_happeningResponse.reset_happening();
            m_bWaitingResponseFromUser = true;
            m_bAuthenticating = true;
            m_timeAuthenticationStarted.Now();
            m_timeLastActivity.Now();
            m_bLandingTabOpen = false;
            m_bLandingNavigatedToProvider = false;
            m_bLandingTabClosed = false;
            m_bProbingProviders = false;
            m_strProvidersState = "checking";
            m_strProvidersMessage = "Connecting to ca2.site to prepare sign-in options.";
            m_payloadProviders.unset();
            ++m_uAuthenticationAttempt;
            bOwner = true;
         }
         uAttempt = m_uAuthenticationAttempt;
      }

      try
      {
         if (bOwner)
         {
            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            if (uAttempt != m_uAuthenticationAttempt || !m_bWaitingResponseFromUser)
            {
               throw ::exception(error_failed);
            }
            m_strAppLogin = get_app_login();
            if (m_strAppLogin.is_empty())
            {
               throw ::exception(error_failed);
            }
            m_strState = system()->mathematics()->random_alphanumeric(64);
            string strAccountUrl = ::string("https://ca2.site/account/?platform=" PLATFORM_STRING);
            strAccountUrl += "&applogin=" + ::url::encode(m_strAppLogin);
            strAccountUrl += "&appstate=" + ::url::encode(m_strState);
            m_strAccountFallbackUrl = strAccountUrl;
#ifdef APPLE_IOS
            string strUrl = strAccountUrl;
#else
            string strUrl = m_strAppLogin + "login?appstate=" + ::url::encode(m_strState);
#endif
            m_phyperlinkPreLoginScreen = create_newø <::hyperlink >();
            m_phyperlinkPreLoginScreen->m_strLink = strUrl;
            m_phyperlinkPreLoginScreen->m_strBrowserAccount = m_strBrowserAccount;
            m_timeLastNotifyOnPreLoginScreen.Now();
            m_timeLastActivity.Now();
            information() << "ca2_auth: browser_open app=" << get_app()->m_strAppId;
            auto phyperlink = m_phyperlinkPreLoginScreen;
            lock.unlock();
#ifndef APPLE_IOS
            start_provider_probe(uAttempt);
#endif
            phyperlink->run();
         }

         while (::task_get_run())
         {
            m_happeningResponse.wait(1_s);
            bool bShouldRetryProbe = false;
            {
               _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
               if (uAttempt != m_uAuthenticationAttempt)
               {
                  throw ::exception(error_failed);
               }
               if (!m_bWaitingResponseFromUser)
               {
                  if (m_bAuthenticated && m_strToken.has_character())
                  {
                     return;
                  }
                  throw ::exception(error_failed);
               }
               if (m_bLandingTabClosed && !m_bLandingNavigatedToProvider)
               {
                  information() << "ca2_auth: landing_tab_closed app=" << get_app()->m_strAppId;
                  throw ::exception(error_failed);
               }
               bool bLandingActive = m_bLandingTabOpen && m_timeLastLandingHeartbeat.elapsed() < 15_s;
               if (bLandingActive)
               {
                  m_timeLastActivity.Now();
                  class ::time timeProbeInterval = (m_strProvidersState == "ready") ? 15_s : 10_s;
                  if (!m_bProbingProviders && m_timeLastProviderProbe.elapsed() >= timeProbeInterval)
                  {
                     bShouldRetryProbe = true;
                  }
               }
               else
               {
                  // Timeout only when no local landing tab is actively open.
                  if (m_timeLastActivity.elapsed() >= 5_min)
                  {
                     information() << "ca2_auth: timeout app=" << get_app()->m_strAppId;
                     throw ::exception(error_timeout);
                  }
               }
            }
            if (bShouldRetryProbe)
            {
               start_provider_probe(uAttempt);
            }
         }
         throw_exit_exception();
      }
      catch (...)
      {
         if (bOwner)
         {
            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            if (uAttempt == m_uAuthenticationAttempt)
            {
               m_bWaitingResponseFromUser = false;
               m_bAuthenticating = false;
               m_bLandingTabOpen = false;
               m_bLandingNavigatedToProvider = false;
               m_bLandingTabClosed = false;
               m_strState.empty();
               m_happeningResponse.set_happening();
               information() << "ca2_auth: attempt_finished app=" << get_app()->m_strAppId;
            }
         }
         throw;
      }
   }


   void api::_api_get(::string & strNetworkPayload, const ::scoped_string & scopedstrUrl, ::property_set & set)
   {

      ::i32 iRetry = 0;

      while (iRetry++ < 3)
      {

         m_papiclient->defer_api();

         set["raw_http"] = true;

         set["disable_common_name_cert_check"] = true;

         set["headers"]["Authorization"] = "Bearer " + m_strToken;

         ::string strAppState = m_setProfile["appstate"];

         ::string strAppLogin = m_setProfile["applogin"];

         set["headers"]["appstate"] = strAppState;

         set["headers"]["applogin"] = strAppLogin;

         http()->get(strNetworkPayload, scopedstrUrl, set);

         ::i32 iStatusCode = set["http_status_code"].as_i32();

         if (iStatusCode >= 400 && iStatusCode <= 499)
         {

            m_bAuthenticated = false;

            m_strToken.empty();

            m_setProfile["appstate"] = e_type_new;

            m_setProfile["applogin"] = e_type_new;

            save_profile();

            continue;

         }

         break;

      }

   }


   ::e_status api::on_html_response(::networking::application_socket * psocket, ::string & strHtml, const ::scoped_string & scopedstrUrl, const ::property_set & setPost)
   {

      if (::is_set(psocket))
      {

         ::string strSecFetchMode = psocket->inheader("sec-fetch-mode");

         ::string strScript = ::url::get_request_path(scopedstrUrl);

         if (strSecFetchMode.case_insensitive_equals("cors"))
         {

            ::string strOrigin = psocket->inheader("origin");

            ::string strOriginHost = ::url::get_host(strOrigin);

            string_array_base straAllowedOrigin;

            straAllowedOrigin.add("ca2.site");
            straAllowedOrigin.add("ca2.site");
            straAllowedOrigin.add("ca2.site");

            bool bAllowedOrigin = false;

            for (auto & strAllowedOrigin : straAllowedOrigin)
            {

               if (strOriginHost.case_insensitive_ends("." + strAllowedOrigin) || strOriginHost.case_insensitive_order(strAllowedOrigin) == 0)
               {

                  bAllowedOrigin = true;

                  break;

               }

            }

            if (!bAllowedOrigin)
            {

               strHtml.formatf("Not allowed Origin: \"%s\"", strOrigin.c_str());

               return ::success;

            }

            psocket->outheader("access-control-allow-origin") = strOrigin;

         }

         if (strScript == m_strScriptLogin)
         {
            psocket->outheader("cache-control") = "private, no-store";
            psocket->outheader("connection") = "close";

            string strAppState = ::url::get_parameter(scopedstrUrl, "appstate");

            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            string strAppId = get_app()->m_strAppId;
            string strAppName = get_app()->application_title();
            string strAppIcon;
            try
            {
               auto memoryIcon = get_app()->file()->as_memory("matter://main/icon.png");
               strAppIcon = memoryIcon.to_base64();
            }
            catch (...)
            {
            }

            if (m_bAuthenticated && m_strToken.has_character())
            {
               strHtml = html_page::message_page(
                  "Login successful",
                  "ca2 account",
                  "Login successful",
                  "The login process has completed successfully.",
                  "You can return to the application.",
                  true, strAppId, strAppName, strAppIcon);
               return ::success;
            }

            if (!m_bWaitingResponseFromUser || strAppState != m_strState)
            {
               strHtml = html_page::message_page(
                  "Authentication expired",
                  "ca2 account",
                  "Sign-in link expired",
                  "This authentication attempt is no longer pending.",
                  "Return to the application and start sign-in again.",
                  false, strAppId, strAppName, strAppIcon);
               return ::success;
            }

            m_bLandingTabOpen = true;
            m_bLandingTabClosed = false;
            m_timeLastLandingHeartbeat.Now();
            m_timeLastActivity.Now();

            strHtml = html_page::landing_page(
               strAppId,
               strAppName,
               strAppIcon,
               strAppState,
               m_strScriptAuthStatus,
               m_strScriptAuthClosed,
               m_strAccountFallbackUrl);

            return ::success;
         }

         if (strScript == m_strScriptAuthStatus)
         {
            psocket->outheader("content-type") = "application/json; charset=UTF-8";
            psocket->outheader("cache-control") = "private, no-store";
            psocket->outheader("connection") = "close";

            string strAppState = ::url::get_parameter(scopedstrUrl, "appstate");
            string strRetry = ::url::get_parameter(scopedstrUrl, "retry");

            ::payload payloadStatus;
            bool bTriggerProbe = false;
            ::u64 uAttempt = 0;

            {
               _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
               if (m_bAuthenticated && m_strToken.has_character())
               {
                  payloadStatus["status"] = "authenticated";
               }
               else if (!m_bWaitingResponseFromUser || strAppState != m_strState)
               {
                  payloadStatus["status"] = "expired";
               }
               else
               {
                  m_bLandingTabOpen = true;
                  m_bLandingTabClosed = false;
                  m_timeLastLandingHeartbeat.Now();
                  m_timeLastActivity.Now();

                  if (strRetry == "1" && !m_bProbingProviders)
                  {
                     m_strProvidersState = "checking";
                     m_strProvidersMessage = "Retrying connection to ca2.site...";
                     bTriggerProbe = true;
                     uAttempt = m_uAuthenticationAttempt;
                  }

                  payloadStatus["status"] = m_strProvidersState.has_character() ? m_strProvidersState : ::string("checking");
                  payloadStatus["message"] = m_strProvidersMessage;
                  payloadStatus["account_url"] = m_strAccountFallbackUrl;
                  if (m_payloadProviders.get_type() == e_type_payload_array)
                  {
                     payloadStatus["providers"] = m_payloadProviders;
                  }
               }
            }

            if (bTriggerProbe)
            {
               start_provider_probe(uAttempt);
            }

            strHtml = payloadStatus.get_network_payload();
            return ::success;
         }

         if (strScript == m_strScriptAuthClosed)
         {
            psocket->outheader("cache-control") = "private, no-store";
            psocket->outheader("connection") = "close";

            string strAppState = ::url::get_parameter(scopedstrUrl, "appstate");
            string strNavigated = ::url::get_parameter(scopedstrUrl, "navigated");

            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            if (m_bWaitingResponseFromUser && strAppState == m_strState)
            {
               m_bLandingTabOpen = false;
               m_timeLastActivity.Now();
               if (strNavigated == "1")
               {
                  m_bLandingNavigatedToProvider = true;
               }
               else if (!m_bLandingNavigatedToProvider)
               {
                  m_bLandingTabClosed = true;
                  m_happeningResponse.set_happening();
               }
            }

            strHtml = "ok";
            return ::success;
         }

         if (strScript == m_strScriptNotifyOnPreLoginScreen)
         {

            _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
            m_timeLastNotifyOnPreLoginScreen.Now();

            html_page::append_document_start(strHtml, "Waiting for authentication");
            html_page::append_title(strHtml, "ca2 account", "Waiting for authentication");
            html_page::append_paragraph(strHtml, "Complete the sign-in flow in your browser. This page will refresh when authentication finishes.");
            html_page::append_footer(strHtml);
            html_page::append_document_end(strHtml);

            return ::success;

         }

      }

      string strAppState = ::url::get_parameter(scopedstrUrl, "appstate");

      string strAppCode = ::url::get_parameter(scopedstrUrl, "appcode");

      _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      string strAppId = get_app()->m_strAppId;
      string strAppName = get_app()->application_title();
      string strAppIcon;
      try
      {
         auto memoryIcon = get_app()->file()->as_memory("matter://main/icon.png");
         strAppIcon = memoryIcon.to_base64();
      }
      catch (...)
      {
         // An unavailable icon must not prevent completing authentication.
      }

      if (!m_bWaitingResponseFromUser || strAppState != m_strState
         || m_timeLastActivity.elapsed() >= 5_min)
      {
         strHtml = html_page::message_page(
            "Authentication expired",
            "ca2 account",
            "Sign-in link expired",
            "This authentication attempt is no longer pending.",
            "Return to the application and start sign-in again.",
            false, strAppId, strAppName, strAppIcon);
         information() << "ca2_auth: ignored_callback app=" << get_app()->m_strAppId;
         return ::success;
      }

      bool bAuthenticated = false;
      try
      {
         if (strAppCode.has_character())
         {
            bAuthenticated = check_authenticated(strAppState, strAppCode);
         }
         else
         {
            m_bAuthenticated = false;
            m_strToken.empty();
         }
      }
      catch (const ::exception & exception)
      {
         information() << "ca2_auth: token_exchange_exception app=" << get_app()->m_strAppId
            << " status=" << (::i64) exception.m_estatus
            << " stack=" << exception.m_strCallStackTrace;
         m_bAuthenticated = false;
         m_strToken.empty();
      }
      catch (...)
      {
         information() << "ca2_auth: token_exchange_exception app=" << get_app()->m_strAppId
            << " type=unknown";
         m_bAuthenticated = false;
         m_strToken.empty();
      }

      if (!bAuthenticated)
      {
         m_setProfile.unset("applogin");
         m_setProfile.unset("appstate");
      }

      if (bAuthenticated)
      {
         strHtml = html_page::message_page(
            "Login successful",
            "ca2 account",
            "Login successful",
            "The login process has completed successfully.",
            "You can return to the application.",
            true, strAppId, strAppName, strAppIcon);
      }
      else
      {
         strHtml = html_page::message_page(
            "Login failed",
            "ca2 account",
            "Login failed",
            "The login process could not be completed.",
            "Return to the application and try signing in again.",
            false, strAppId, strAppName, strAppIcon);
      }

      // Retain the API until its waiting caller has observed success/failure.
      // The caller owns failure recovery; the callback must not release it.
      m_bWaitingResponseFromUser = false;
      m_bAuthenticating = false;
      m_bLandingTabOpen = false;
      m_bLandingNavigatedToProvider = false;
      m_bLandingTabClosed = false;
      m_strState.empty();
      try
      {
         save_profile();
      }
      catch (...)
      {
         information() << "ca2_auth: profile_save_failed app=" << get_app()->m_strAppId;
      }
      m_happeningResponse.set_happening();
      information() << "ca2_auth: callback app=" << get_app()->m_strAppId
         << " authenticated=" << m_bAuthenticated;

      return ::success;

   }


   bool api::check_authenticated(const ::scoped_string & scopedstrAppState, const ::scoped_string & scopedstrAppCode)
   {

      string strAppLogin = m_strAppLogin;

      //string strClientId = m_setConfiguration["installed"]["client_id"];

      //string strClientSecret = m_setConfiguration["installed"]["client_secret"];

      string strRedirectUri = m_strRedirectUri;

      ::property_set set;

      set["headers"]["User-Agent"] = get_app()->m_strAppId;
      set["post"]["applogin"] = strAppLogin;
      set["post"]["appstate"] = scopedstrAppState;
      set["post"]["appcode"] = scopedstrAppCode;

      set["raw_http"] = true;
      set["disable_common_name_cert_check"] = true;

      set["timeout"] = 30_s;

      string strGet = "https://ca2.site/account/token";

      information() << "ca2_auth: token_exchange_started app=" << get_app()->m_strAppId;
      // Use the same HTTP entry point as _api_get so the POST fields, transport
      // status and response stay on the application's HTTP context.
      string strResponse;
      http()->get(strResponse, strGet, set);

      information() << "ca2_auth: token_exchange_response app=" << get_app()->m_strAppId
         << " http_status=" << set["http_status_code"].as_i32()
         << " transport_status=" << set["get_status"].as_i64()
         << " bytes=" << strResponse.length()
         << " token_format=" << strResponse.case_insensitive_begins("token://");

      if (!strResponse.case_insensitive_begins_eat("token://"))
      {

         m_setProfile.unset("applogin");

         m_setProfile.unset("appstate");

         m_strToken.empty();

         m_bAuthenticated = false;

         return false;

      }

      m_setProfile["applogin"] = strAppLogin;

      m_setProfile["appstate"] = scopedstrAppState;

      m_strToken = strResponse;

      m_bAuthenticated = true;

      return true;

   }


   ::memory api::api_memory(const ::scoped_string & scopedstrUrl, ::property_set & set)
   {

      set["raw_http"] = true;

      set["disable_common_name_cert_check"] = true;

      set["headers"]["Authorization"] = "Bearer " + m_strToken;

      auto pmemoryfile = create_memory_file();

      http()->download(pmemoryfile, scopedstrUrl, set);

      return pmemoryfile->memory();

   }


   string api::get_app_login()
   {

#ifdef APPLE_IOS

      auto papp = get_app();

      papp->networking_application()->add_handler("redirect", this);

      string strGuessedBundleIdentifier = papp->m_strAppId;

      strGuessedBundleIdentifier.find_replace("/", ".");

      return strGuessedBundleIdentifier + "://localhost/redirect";

#else


      ::i32 iCurrentPort = 0;

      auto papp = get_app();

      string strAppId = papp->m_strAppId;

      papp->networking_application()->add_handler(strAppId + "/login", this);

      papp->networking_application()->add_handler(strAppId + "/auth_status", this);

      papp->networking_application()->add_handler(strAppId + "/auth_closed", this);

      papp->networking_application()->add_handler(strAppId + "/redirect", this);

      papp->networking_application()->add_handler(strAppId + "/notify_on_pre_login_screen", this);

      m_strScriptLogin = "/" + strAppId + "/login";

      m_strScriptAuthStatus = "/" + strAppId + "/auth_status";

      m_strScriptAuthClosed = "/" + strAppId + "/auth_closed";

      m_strScriptNotifyOnPreLoginScreen = "/" + strAppId + "/notify_on_pre_login_screen";

      iCurrentPort = papp->networking_application()->wait_get_current_port(1_min);

      if (iCurrentPort < 0)
      {

         return "";

      }

      string strAppLogin;

      strAppLogin.formatf("http://127.0.0.1:%d/%s/", iCurrentPort, strAppId.c_str());

      return strAppLogin;

#endif

   }


   void api::start_provider_probe(::u64 uAttempt)
   {
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         if (uAttempt != m_uAuthenticationAttempt || !m_bWaitingResponseFromUser || m_bProbingProviders)
         {
            return;
         }
         m_bProbingProviders = true;
         m_timeLastProviderProbe.Now();
      }

      ::pointer<api> hold = this;
      fork([hold, uAttempt]()
      {
         hold->probe_providers_once(uAttempt);
      });
   }


   void api::probe_providers_once(::u64 uAttempt)
   {
      string strAppLogin;
      string strAppState;
      {
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         if (uAttempt != m_uAuthenticationAttempt || !m_bWaitingResponseFromUser)
         {
            m_bProbingProviders = false;
            return;
         }
         strAppLogin = m_strAppLogin;
         strAppState = m_strState;
      }

      string strProvidersUrl = ::string("https://ca2.site/account/providers?platform=" PLATFORM_STRING);
      strProvidersUrl += "&applogin=" + ::url::encode(strAppLogin);
      strProvidersUrl += "&appstate=" + ::url::encode(strAppState);

      ::property_set set;
      set["raw_http"] = true;
      set["disable_common_name_cert_check"] = true;
      set["timeout"] = 8_s;

      bool bReady = false;
      ::payload payloadProviders;
      string strAccountUrl;
      string strMessage;

      try
      {
         string strResponse;
         http()->get(strResponse, strProvidersUrl, set);
         ::i32 iStatus = set["http_status_code"].as_i32();
         if (iStatus == 200 && strResponse.has_character())
         {
            ::payload payloadParsed;
            payloadParsed.parse_network_payload(strResponse);
            if (payloadParsed["ok"].as_bool() && payloadParsed.has_property("providers"))
            {
               payloadProviders = payloadParsed["providers"];
               strAccountUrl = payloadParsed["account_url"];
               bReady = true;
            }
            else
            {
               strMessage = "ca2.site sign-in providers are currently unavailable. Retrying automatically...";
            }
         }
         else if (iStatus == 404)
         {
            // Older ca2.site deployment without /account/providers: fall back to direct /account/ link.
            bReady = true;
            strMessage = "Continue to ca2.site to sign in.";
         }
         else
         {
            strMessage = "ca2.site is currently unreachable or restarting. Retrying automatically...";
         }
      }
      catch (...)
      {
         strMessage = "ca2.site is currently unreachable or restarting. Retrying automatically...";
      }

      _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      m_bProbingProviders = false;
      m_timeLastProviderProbe.Now();
      if (uAttempt != m_uAuthenticationAttempt || !m_bWaitingResponseFromUser)
      {
         return;
      }

      if (bReady)
      {
         m_strProvidersState = "ready";
         m_strProvidersMessage = strMessage.has_character() ? strMessage : ::string("Choose a sign-in provider to continue.");
         m_payloadProviders = payloadProviders;
         if (strAccountUrl.has_character())
         {
            m_strAccountFallbackUrl = strAccountUrl;
         }
      }
      else
      {
         m_strProvidersState = "offline";
         m_strProvidersMessage = strMessage;
         m_payloadProviders.unset();
      }
   }


} // namespace api_ca2



