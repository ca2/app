// Copyright (C) 2009,2010,2011,2012 GlavSoft LLC.
// All rights reserved.
//
//-------------------------------------------------------------------------
// This file is part of the T i g h t V N C software.  Please visit our Web site:
//
//                       http://www.t i g h t v n c.com/
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, w_rite to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//-------------------------------------------------------------------------
//
#include "platform.h"
#include "acme/_operating_system.h"
#include "Registry.h"
#include "acme/filesystem/filesystem/directory_context.h"


namespace subsystem
{
   
   
   Registry::Registry()
   {
   
   
   }


   Registry::~Registry()
   {


   }


   ::platform::registry* Registry::registry()
   {

      if (!m_pregistry)
      {

         auto pplatformapplication = platform_application();

         auto pathRegistry = pplatformapplication->appdata() / "registry.network_payload";

         m_pregistry = ::platform::registry::create_from_file(pathRegistry);

      }

      return m_pregistry;

   }


   ::subsystem::RegistryKey *Registry::getCurrentUserKey()
   {

      if (!m_pregistrykeyCurrentUser)
      {

         m_pregistrykeyCurrentUser = openKey(REGX_HKCU);

      }

      return m_pregistrykeyCurrentUser;
      //return HKEY_CURRENT_USER;
   }


   ::subsystem::RegistryKey *Registry::getLocalMachineKey()
   {

      if (!m_pregistrykeyLocalMachine)
      {

         m_pregistrykeyLocalMachine = openKey(REGX_HKLM);

      }
      return m_pregistrykeyLocalMachine;
      //return HKEY_LOCAL_MACHINE;
   }


   ::pointer<::subsystem::RegistryKey>  Registry::openKey(const ::scoped_string& scopedstrPath)
   {

      auto pregistrykey = this->registry()->create_key(scopedstrPath);

      auto pRegistryKey = allocateø ::subsystem::RegistryKey(pregistrykey);

      return pRegistryKey;

   }

} // namespace subsystem


