// Split into application_flags.h by camilo on 2022-11-29 23:06 <3ThomasBorregaardSorensen!!
// ReCreated/Merged (from acme_main_data) on 2021-11-01 12:24 BRT <3ThomasBorregaardSorensen!!
// Created by camilo 2021-03-12 12:08 BRT <3_ThomasBS, Mummi and bilbo!!
// ReCreated/Merged (from acme_main_data and apex_main_data) on 2022-09-25 01:35 BRT <3ThomasBorregaardSorensen!!
#pragma once


enum enum_main_user_interface
{

   e_main_user_interface_main_frame,
   e_main_user_interface_impact,

};


enum enum_user_experience
{

   e_user_experience_none,
   e_user_experience_desktop,
   e_user_experience_tiled,
   e_user_experience_focus,

};


struct CLASS_DECL_ACME APPLICATION_FLAGS // : public ::acme::reference
{

   bool                                   m_bFork;
   bool                                   m_bFetchFromNetnode = true;
   ::logic::boolean                       m_bResource;
   //::logic::boolean                       m_bCrypto;
   ::logic::boolean                       m_bLocalization;
   ::logic::boolean                       m_bNetworking;
   //::logic::boolean                       m_bConsole;
   ::logic::boolean                       m_bSession;
   ::logic::boolean                       m_bCreateAppShorcut;
   ::logic::boolean                       m_bDraw2d;
   ::logic::boolean                       m_bWriteText;
   ::logic::boolean                       m_bUser;
   ::logic::boolean                       m_bUserEx;
   ::logic::boolean                       m_bImaging;
   ::logic::boolean                       m_bAudio;
   ::logic::boolean                       m_bMidi;
   ::logic::boolean                       m_bGpu2;
   ::logic::boolean                       m_bInitializeDataCentral;
#ifdef WINDOWS_DESKTOP
   ::logic::boolean                       m_bGdiplus;
#elif defined(LINUX) || defined(__BSD__) || defined(__SUNOS__)
   ::logic::boolean                       m_bGtkApp;
#endif
   ::logic::boolean                       m_bShowApplicationInformation;
   ::logic::boolean                       m_bDataCentralRequired;
   //bool                                   m_bUseCloudStorageForAppData = true;
   //bool                                   m_bUseComputerNameInAppLocalConfigFolder = false;
   enum_main_user_interface               m_emainuserinterface;
   enum_user_experience                   m_euserexperience;
   ::logic::boolean                       m_bVerbose;
//   //PFN_NEW_MATTER                   m_pfnnewmatterApplication;
//   //PFN_NEW_LIBRARY                  m_pfnnewlibrary;
//   PFN_DEFER_TERM                      m_pfnDeferTerm;

   APPLICATION_FLAGS();


   void copy_application_flags(const APPLICATION_FLAGS& applicationflags)
   {

      memory_copy(this, &applicationflags, sizeof(APPLICATION_FLAGS));

   }


};


//#ifdef LINUX
//
//extern ::i8 _binary__matter_zip_start[] __attribute__((weak_import));
//extern ::i8 _binary__matter_zip_end[] __attribute__((weak_import));
//
//#endif



