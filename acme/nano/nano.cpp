//
//  nano.cpp
//  acme
//
//  Created by Camilo Sasuke Thomas Borregaard Sørensen on 12/05/24.
//  Copyright © 2024 Camilo Sasuke Tsumanuma. All rights reserved.
//
// Added compress and shell on 2024-05-27 02:16 <3ThomasBorregaardSorensen!!
// Added idn by camilo on 2024-06-02 16:59 <3ThomasBorregaardSorensen!!
// Added account and dynamic library and shell on 2024-06-02 19:11 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "nano.h"
#include "acme/nano/account/account.h"
#include "acme/nano/archive/archive.h"
#include "acme/nano/audio/audio.h"
#include "acme/nano/compress/compress.h"
//#include "acme/nano/dynamic_library/dynamic_library.h"
#include "acme/nano/graphics/graphics.h"
#include "acme/nano/http/http.h"
#include "acme/nano/idn/idn.h"
#include "acme/nano/shell/shell.h"
#include "acme/nano/speech/speech.h"
#include "acme/user/micro/user.h"
//#include "acme/windowing/windowing.h"
#include "acme/platform/system.h"
#include "acme/platform/system_factory.h"


namespace nano
{


   nano::nano()
   {
      
   }


   nano::~nano()
   {
      
   }

   ::nano::account::account*nano::account()
   {
      return system()->system_factory()->__factory(m_paccount);
   }

   ::nano::archive::archive*nano::archive()
   {
      return system()->system_factory()->__factory(m_parchive);
   }
   ::nano::audio::audio*nano::audio()
   {
      return system()->system_factory()->__factory(m_paudio);
   }
   ::nano::compress::compress*nano::compress()
   {
      return system()->system_factory()->__factory(m_pcompress);
   }
   //::nano::dynamic_library::dynamic_library*nano::dynamic_library()
   //{
   //   return system()->system_factory()->__factory(m_pdynamiclibrary);
   //}


   ::nano::graphics::graphics*nano::graphics()
   {

      auto psystem = system();

      auto pfactory = psystem->system_factory();

      auto pdraw2dgraphics = pfactory->__factory(m_pgraphics);

      return pdraw2dgraphics;

   }


   ::nano::http::http*nano::http()
   {
      return system()->system_factory()->__factory(m_phttp);
   }
   ::nano::idn::idn*nano::idn()
   {
      return system()->system_factory()->__factory(m_pidn);
   }
   ::nano::shell::shell*nano::shell()
   {
      return system()->system_factory()->__factory(m_pshell);
   }
   ::nano::speech::speech*nano::speech()
   {
      return system()->system_factory()->__factory(m_pspeech);
   }
   //::micro::user*micro()
   //{
   //   return system()->system_factory()->__factory(m_puser);
   //}
   //::acme::windowing::windowing * acme::windowing()
   //{
   //   return system()->system_factory()->__factory(m_pwindowing);
   //}

}//namespace nano
