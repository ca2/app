// Created by camilo on 2025-03-09 01:27 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "component.h"
#include "component_implementation.h"
#include "acme/exception/interface_only.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/listing.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"


component::component()
{

}


component::~component()
{


}


void component::on_initialize_particle()
{

   ::particle::on_initialize_particle();

   defer_create_synchronization();

   add_handler(this);

}


void component::update()
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   m_straImplementationAll.clear();
   m_straImplementationOnShelf.clear();
   m_straImplementationInstalled.clear();
   m_straImplementationEnabled.clear();

   _update_implementations_on_shelf();

   _update_installed_implementations();

   _update_enabled_implementations();

   m_straImplementationAll.append_unique(m_straImplementationOnShelf);
   m_straImplementationAll.append_unique(m_straImplementationInstalled);

}


void component::_update_implementations_on_shelf()
{

   auto pplatformapplication = platform_application();

   if (!pplatformapplication->m_bFetchFromNetnode)
   {

      return;

   }

   if (!pplatformapplication->payload("update_implementations_on_shelf_from_ca2.site").is_true())
   {

      return;

   }

   ::file::path pathUrl = "https://ca2.site/component_implementations?component_path=" + m_strComponentPath;

   pathUrl.flags() += ::file::e_flag_bypass_cache;

   printf_line("Going to fetch component implementations for component \"%s\".\nFetching URL is \"%s\".",
      m_strComponent.c_str(), pathUrl.c_str());

   auto straImplementationOnShelf = file()->lines(pathUrl);

   for (auto & str : straImplementationOnShelf)
   {

      ::string_array_base stra;

      stra.explode("=", str);

      if (stra.size() == 2)
      {

         ::string strImplementation = stra[0];

         ::string strPath = stra[1];

         m_straImplementationOnShelf.add(strImplementation);

         m_straImplementationOnShelfPath.add(strPath);

      }

   }

}


void component::_update_installed_implementations()
{

   auto module_folder_files = directory_system()->files(directory_system()->module());

   ::string strPrefix = node()->dynamic_library_prefix() + m_strComponent + "_";
   
   ::string strSuffix = node()->dynamic_library_suffix();
   
   auto pszPrefix = strPrefix.c_str();
   
   auto pszSuffix = strSuffix.c_str();

   for (auto file : module_folder_files)
   {

      ::string strImplementation = file.name();
      
      auto pszImplementation = strImplementation.c_str();
      
      if (strImplementation.case_insensitive_begins_eat(strPrefix)
         && strImplementation.case_insensitive_ends_eat(strSuffix))
      {

         m_straImplementationInstalled.add(strImplementation);

      }

   }

}


void component::_update_enabled_implementations()
{

   throw ::interface_only();

}


void component::_001CreateForm(::user::interaction * puserinteractionParent)
{

   throw ::interface_only();

}


//void component::update_components()
//{
//
//
//   ::string_array_base straImplementationOnShelf;
//   ::string_array_base straImplementationInstalled;
//   ::string_array_base straImplementationEnabled;
//   ::string_array_base straImplementationAll;
//
//
//   auto module_folder_files = directory_system()->files(directory_system()->module());
//
//   for (auto file : module_folder_files)
//      if (file.case_insensitive_begins(m_strComponent + "_"))
//         if (file.case_insensitive_ends_eat(node()->dynamic_library_suffix()))
//            straWallpaperImplementationInstalled.add(file);
//
//   straImplementationOnShelf.make_lower();
//   straImplementationInstalled.make_lower();
//
//   straImplementationAll.add_unique(straImplementationOnShelf);
//   straImplementationAll.add_unique(straImplementationInstalled);
//
//   update_installed();
//
//   m_straImplementationOnShelf = straImplementationOnShelf;
//   m_straImplementationInstalled = straImplementationInstalled;
//   m_straImplementationEnabled = straImplementationEnabled;
//   m_straImplementationAll = straImplementationAll;
//
//}


bool component::is_implementation(const ::scoped_string & scopedstrImplementation)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto strImplementation = scopedstrImplementation.lowered();

   return m_straImplementationAll.contains(strImplementation);

}


bool component::is_implementation_installed(const ::scoped_string & scopedstrImplementation)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto strImplementation = scopedstrImplementation.lowered();

   return m_straImplementationInstalled.contains(strImplementation);

}



bool component::is_implementation_on_shelf(const ::scoped_string & scopedstrImplementation)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto strImplementation = scopedstrImplementation.lowered();
   
   return m_straImplementationOnShelf.contains(strImplementation);

}


bool component::is_implementation_enabled(const ::scoped_string & scopedstrImplementation)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto strImplementation = scopedstrImplementation.lowered();

   return m_straImplementationEnabled.contains(strImplementation);

}


::string component::implementation_path(const ::scoped_string & scopedstrImplementation)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto strImplementation = scopedstrImplementation.lowered();

   auto iFind = m_straImplementationOnShelf.find_first(strImplementation);

   if (iFind < 0 || iFind >= m_straImplementationOnShelfPath.size())
   {

      return {};

   }

   auto strPath = m_straImplementationOnShelfPath[iFind];

   return strPath;

}


::component_implementation * component::implementation(const ::scoped_string & scopedstrImplementation)
{

   auto & pimplementation = m_mapImplementation[scopedstrImplementation];

   if (pimplementation.is_null())
   {

      pimplementation = create_implementation(scopedstrImplementation);

   }

   return pimplementation;

}


::pointer < ::component_implementation > component::create_implementation(const ::scoped_string & scopedstrImplementation)
{

   ::factory::factory_pointer pfactory;

   try
   {

      ::string strImplementation = scopedstrImplementation;

      printf_line("Trying to create component implementation for component \"%s\" and for implementation \"%s\".",
         m_strComponent.c_str(), strImplementation.c_str());

      pfactory = system()->factory(m_strComponent, strImplementation);

      if (pfactory.is_null())
      {

         return nullptr;

      }

   }
   catch (...)
   {

      return nullptr;

   }

   ::pointer < ::component_implementation > pimplementation;

   constructø(pimplementation, pfactory);

   if (pimplementation.is_null())
   {

      return nullptr;

   }

   return pimplementation;

}


::pointer_array < ::component_implementation > component::enabled_implementations()
{

   ::pointer_array < ::component_implementation > implementationa;

   for (auto & strImplementation : m_straImplementationEnabled)
   {

      auto pimplementation = implementation(strImplementation);

      if (::is_set(pimplementation))
      {

         implementationa.add(pimplementation);

      }

   }

   return ::transfer(implementationa);

}
