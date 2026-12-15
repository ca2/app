// Created by camilo on 2021-11-05 16:10 PM <3ThomasBorregaardSorensen!!
#pragma once


//#include "acme/filesystem/filesystem/path.h"
#include "acme/parallelization/manual_reset_happening.h"
//#include "acme/prototype/prototype/payload.h"
////#include "acme/prototype/prototype/object.h"


class api_client;


class CLASS_DECL_APEX api :
   virtual public ::object
{
protected:

   
   using ::object::initialize;


public:


   ::string                         m_strScope;
   bool                             m_bAuthenticated;
   bool                             m_bAuthenticating;
   //string                         m_strConfig;
   ::string                         m_strImplementation;
   ::string                         m_strService;
   string                           m_strBrowserAccount;
   string                           m_strToken;
   string                           m_strState;
   ::file::path                     m_pathProfileFolder;
   ::payload                        m_payloadProfile;
   bool                             m_bWaitingResponseFromUser;
   ::pointer<::api_client>          m_papiclient;
   ::manual_reset_happening             m_happeningResponse;
   //;; ::property_set                m_setConfig;
   ::property_set                   m_setProfile;
   ::property_set                   m_setConfiguration;


   api();
   ~api() override;

   
   virtual void initialize_api(::particle * pparticle, const ::file::path & pathProfileFolder, const ::scoped_string & scopedstrBrowserAccount);

   virtual void load_api(::particle* pparticle, const ::file::path& pathProfileFolder, const ::scoped_string& scopedstrBrowserAccount);

   virtual void initialization_api_call();


   virtual void load_configuration();

   virtual void load_profile();
   virtual void save_profile();
   virtual void clear_profile();


   virtual void ensure_authenticated();


   virtual void on_login_response();


   virtual ::string get_name_for_profile() = 0;

   virtual void switch_profile_folder(const ::file::path & pathFolder);

   //virtual void api_login(const ::scoped_string & scopedstrConfig, const ::scoped_string & scopedstrProfile);

   virtual void api_login();


   virtual void _api_get(::string & str, const ::scoped_string& scopedstrUrl, ::property_set & set);

   virtual ::payload api_get(const ::scoped_string & scopedstrUrl, ::property_set & set);

   virtual ::memory api_memory(const ::scoped_string & scopedstrUrl, ::property_set & set);

   virtual string api_token(bool bForce);

   virtual bool is_api_get_ok(const ::scoped_string& scopedstrUrl, const ::scoped_string & scopedstr, const ::payload & payload, ::property_set & set);

   virtual bool is_http_status_ok(const ::scoped_string& scopedstrUrl, const ::scoped_string& scopedstr, const ::payload& payload, ::property_set & set, ::i32 iHttpStatusCode);


   virtual void on_login_authentication_failed();

   virtual string randomDataBase64url(::u32 length);
   virtual memory sha256(const ::scoped_string & scopedstrInput);
   virtual string base64urlencodeNoPadding(memory m);

   // RFC 7636, section 4.2. Callers supply a cryptographically random verifier.
   string pkce_s256_challenge(const ::scoped_string & verifier);

   // User-bound secrets must never be serialized by save_profile().
   string read_user_secret(const ::string & target);
   bool write_user_secret(const ::string & target, const ::string & secret);
   void erase_user_secret(const ::string & target);



};


#include "api_client.h"




