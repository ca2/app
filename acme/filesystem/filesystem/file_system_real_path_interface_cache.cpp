// Created by camilo on 2025-10-19 16:54 <3ThomasBorregaardSørensen!!
// From programming by camilo on 2025-10-19 17:27 <3ThomasBorregaardSørensen!! ThomasKanGodLideTalFem.
// From programming by camilo on 2025-10-19 22:50 <3ThomasBorregaardSørensen!! ThomasKanGodLideTalFem.
#include "platform.h"
#include "file_system_real_path_interface.h"
#include "file_system_real_path_interface_cache.h"
#include "acme/platform/node.h"


file_system_real_path_interface_cache::file_system_real_path_interface_cache()
{

   class ::time timeStart;

   timeStart.Now();

   m_mapRealPath.InitHashTable(256 * 1024 - 1);

   m_timeRealPathMapAllocationElapsed = timeStart.elapsed();

}


file_system_real_path_interface_cache::~file_system_real_path_interface_cache()
{


}


void file_system_real_path_interface_cache::on_initialize_particle()
{

   ::particle::on_initialize_particle();

}


static ::string normalize_real_path_cache_key(const ::scoped_string & scopedstrName)
{

   ::string strKey(scopedstrName);

   strKey.find_replace("\\", "/");

   while (strKey.length() > 1 && strKey.ends("/"))
   {

      strKey.erase_count_end(1);

   }

#ifdef WINDOWS

   strKey.make_lower();

#endif

   return strKey;

}


void file_system_real_path_interface_cache::clear_real_path_cache_item(const ::scoped_string & scopedstrName)
{

   auto strKey = normalize_real_path_cache_key(scopedstrName);

   if (strKey.is_empty())
   {

      return;

   }

   auto strPrefix = strKey + "/";

   ::string strParent;

   auto iLastSlash = strKey.rear_find_index('/');

   if (iLastSlash > 0)
   {

      strParent = strKey.left(iLastSlash);

   }

   critical_section_lock criticalsectionlock(&m_criticalsection);

   m_mapRealPath.erase(strKey);

   if (strParent.has_character())
   {

      m_mapRealPath.erase(strParent);

   }

   ::string_array_base straErase;

   for (auto & pair : m_mapRealPath)
   {

      if (pair.element1().begins(strPrefix))
      {

         straErase.add(pair.element1());

      }

   }

   for (auto & strErase : straErase)
   {

      m_mapRealPath.erase(strErase);

   }

}


void file_system_real_path_interface_cache::clear_real_path_cache()
{

   critical_section_lock criticalsectionlock(&m_criticalsection);

   m_mapRealPath.erase_all();

}


::file::real_and_logical_path file_system_real_path_interface_cache::_real_path1(const ::scoped_string& scopedstrName, file_system_real_path_interface* prealpathinterface)
{

   auto strKey = normalize_real_path_cache_key(scopedstrName);

   critical_section_lock criticalsectionlock(&m_criticalsection);

   auto& realandlogicalpath = m_mapRealPath[strKey];

   if (realandlogicalpath.m_pathReal1.type() == ::file::e_type_unknown)
   {

      criticalsectionlock.unlock();

      auto realandlogicalpathNew = prealpathinterface->_real_path1(scopedstrName);

      criticalsectionlock.lock();

      auto& realandlogicalpathCurrent = m_mapRealPath[strKey];

      realandlogicalpathCurrent = realandlogicalpathNew;

      return realandlogicalpathCurrent;

   }

   return realandlogicalpath;

}



