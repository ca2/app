// Created by camilo on 2021-11-17 01:29 PM <3ThomasBorregaardSorensen!! & Mummi!!
#include "platform.h"
#include "api.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/filesystem/filesystem/directory_context.h"
///#include "acme/exception/exception.h"
#include "apex/platform/application.h"
#include "apex/platform/context.h"
#include "apex/platform/system.h"
#include "acme/prototype/prototype/memory.h"


api_client::api_client()
{

   defer_create_synchronization();

}


api_client::~api_client()
{


}



void api_client::initialize_api_client(const ::scoped_string & scopedstrImplementation, const ::scoped_string & scopedstrService, const ::scoped_string & scopedstrBrowserAccount, const ::file::path & pathProfileFolder)
{

   m_strImplementation = scopedstrImplementation;
   m_strService = scopedstrService;
   m_strBrowserAccount = scopedstrBrowserAccount;
   m_pathProfileFolder = pathProfileFolder;

}


void api_client::defer_api()
{
   if (m_strImplementation == "ca2")
   {
      ::pointer < ::api > papi;
      {
         // Publish one initialized API per client before any caller starts login.
         _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         if (!m_papi)
         {
            papi = create_api(m_strImplementation, m_strService);
            if (m_pathProfileFolder.is_empty())
            {
               m_pathProfileFolder = application()->appdata() / "api" / m_strImplementation;
            }
            papi->initialize_api(m_pparticleContext, m_pathProfileFolder, m_strBrowserAccount);
            m_papi = papi;
         }
         papi = m_papi;
      }
      // ca2 joins the pending attempt with cancellable, bounded waits.
      // Keep the same API on failure so registered callbacks retain one identity.
      papi->api_login();
      return;
   }

   if (m_papi && m_papi->m_bAuthenticated)
   {
      return;
   }

   ::pointer < ::api > papi;
   {
      _synchronous_lock lock(synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      if (m_papi && m_papi->m_bAuthenticated)
      {
         return;
      }
      if (!m_papi)
      {
         m_papi = create_api(m_strImplementation, m_strService);
      }
      if (m_pathProfileFolder.is_empty())
      {
         auto pathAppData = application()->appdata();
         m_pathProfileFolder = pathAppData / "api" / m_strImplementation;
      }
      papi = m_papi;
      if (!papi->m_bAuthenticated && !papi->m_bAuthenticating && papi->m_pathProfileFolder.is_empty())
      {
         papi->initialize_api(m_pparticleContext, m_pathProfileFolder, m_strBrowserAccount);
      }
   }

   if (!papi->m_bAuthenticated)
   {
      // Keep the same API instance on failure so in-flight callers never dangle
      // and provider-configured scopes (such as Drive read/write) are preserved.
      papi->api_login();
   }

}


//::pointer < ::api > api_client::create_api()
//{
//
//   return create_api(m_strImplementation);
//
//}



//void api_client::_api_get(::string & str, const ::scoped_string & scopedstrUrl, ::property_set & set)
//{
//
//   ::i32 iTryCount = 3;
//
//   for (::i32 iTry = 0; iTry < iTryCount; iTry++)
//   {
//
//      defer_api();
//
//      if (!m_papi)
//      {
//
//         throw ::exception(error_resource);
//
//      }
//
//      m_papi->_api_get(str, strUrl, set);
//
//      ::i32 iHttpStatusCode = set["http_status_code"];
//
//      ::string strStatus = set["http_status"];
//
//      if (iHttpStatusCode == 200 || iHttpStatusCode == 400)
//      {
//
//         break;
//
//      }
//
//      m_papi->clear_profile();
//
//   }
//
//}


::payload api_client::api_get(const ::scoped_string & scopedstrUrl, ::property_set & set)
{

   defer_api();

   if (!m_papi)
   {

      throw ::exception(error_resource);

   }

   return m_papi->api_get(scopedstrUrl, set);

}


::memory api_client::api_memory(const ::scoped_string & scopedstrUrl, ::property_set & set)
{

   defer_api();

   if (!m_papi)
   {

      throw ::exception(error_resource);

   }

   return m_papi->api_memory(scopedstrUrl, set);

}



