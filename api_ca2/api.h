// Created by camilo on 2021-11-05 16:34 PM <3ThomasBorregaardSorensen!!
#pragma once


#include "apex/networking/application/application_handler.h"
#include "apex/platform/api.h"


class hyperlink;


namespace api_ca2
{


   class CLASS_DECL_API_CA2 api :
      virtual public ::api,
      virtual public ::networking::application_handler
   {
   public:


      string                           m_strApiProfile;
      class ::time                     m_timeApiSleep;
      ::earth::time                    m_timeYoutubeTinyQuotaOkAgain;
      bool                             m_bYoutubeTinyQuotaExceeded;
      string                           m_strRedirectUri;
      string                           m_strScriptLogin;
      string                           m_strScriptAuthStatus;
      string                           m_strScriptAuthClosed;
      string                           m_strScriptNotifyOnPreLoginScreen;
      class ::time                     m_timeLastNotifyOnPreLoginScreen;
      class ::time                     m_timeLastLandingHeartbeat;
      class ::time                     m_timeLastActivity;
      class ::time                     m_timeLastProviderProbe;
      ::u64                            m_uAuthenticationAttempt;
      class ::time                     m_timeAuthenticationStarted;
      string                           m_strAppLogin;
      string                           m_strAccountFallbackUrl;
      string                           m_strProvidersState;
      string                           m_strProvidersMessage;
      ::payload                        m_payloadProviders;
      bool                             m_bProbingProviders;
      bool                             m_bLandingTabOpen;
      bool                             m_bLandingNavigatedToProvider;
      bool                             m_bLandingTabClosed;
      ::pointer < ::hyperlink >        m_phyperlinkPreLoginScreen;


      api();
      ~api() override;


      string get_name_for_profile() override;
      void load_configuration() override;
      void clear_profile() override;
      

      //void api_login(const ::scoped_string & scopedstrConfig, const ::scoped_string & scopedstrProfile) override;

      void api_login() override;
      void ensure_authenticated() override;


      virtual bool user_seems_to_be_on_pre_login_screen() const;

      void _api_get(string & strNetworkPayload, const ::scoped_string & scopedstrUrl, ::property_set & set) override;


      ::memory api_memory(const ::scoped_string & scopedstrUrl, ::property_set & set) override;


      ::e_status on_html_response(::networking::application_socket * psocket, ::string & strHtml, const ::scoped_string & scopedstrUrl, const ::property_set& setPost) override;

      virtual bool check_authenticated(const ::scoped_string & scopedstrAppState, const ::scoped_string & scopedstrAppCode);
      
      virtual string get_app_login();

      virtual void start_provider_probe(::u64 uAttempt);
      virtual void probe_providers_once(::u64 uAttempt);


   };


} // namespace CLASS_DECL_APP_CORE_API_CA2



