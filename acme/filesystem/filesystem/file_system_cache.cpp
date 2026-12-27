// Created by camilo on 2025-10-19 16:54 <3ThomasBorregaardSørensen!!
// From programming by camilo on 2025-10-19 17:27 <3ThomasBorregaardSørensen!! ThomasKanGodLideTalFem.
#include "platform.h"
#include "file_system_cache.h"
#include "file_system_cache_item.h"
#include "acme/platform/node.h"


file_system_cache::file_system_cache()
{


   m_mapFileSystemCacheItem.InitHashTable(256 * 1024 - 1);



   m_mapFileSystemItem.InitHashTable(256 * 1024 - 1);
   //m_mapIncludeMatchesFileExists2.InitHashTable(256 * 1024 - 1);
   //m_mapIncludeMatchesIsDir2.InitHashTable(256 * 1024 - 1);
   //m_mapIncludeHasScript2.InitHashTable(256 * 1024 - 1);
   //m_mapIncludeExpandMd5.InitHashTable(256 * 1024 - 1);

}

file_system_cache::~file_system_cache()
{


}


void file_system_cache::on_initialize_particle()
{

   defer_create_synchronization();

   ::particle::on_initialize_particle();

   //m_pmutexRealPath = create_newø<::parallelization::mutex>();
   //m_pmutexIncludeHasScript = create_newø<::parallelization::mutex>();
   //m_pmutexRealPath = create_newø<::parallelization::mutex>();
   m_pmutexFileSystemItem = create_newø<::parallelization::mutex>();



}


static ::string normalize_file_system_cache_key(const ::scoped_string & scopedstrName)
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


void file_system_cache::clear_file_system_cache_item(const ::scoped_string & scopedstrName)
{

   auto strKey = normalize_file_system_cache_key(scopedstrName);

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

   try
   {

      _synchronous_lock synchronouslock(m_pmutexFileSystemItem, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      try
      {

         m_mapFileSystemItem.erase(strKey);

         if (strParent.has_character())
         {

            m_mapFileSystemItem.erase(strParent);

         }

         ::string_array_base straErase;

         for (auto & pair : m_mapFileSystemItem)
         {

            if (pair.element1().begins(strPrefix))
            {

               straErase.add(pair.element1());

            }

         }

         for (auto & strErase : straErase)
         {

            m_mapFileSystemItem.erase(strErase);

         }

      }
      catch (...)
      {

      }

   }
   catch (...)
   {

   }

   try
   {

      critical_section_lock criticalsectionlock(&m_criticalsectionFileSystemCacheItem);

      ::index_array iaErase;

      for (auto & pair : m_mapFileSystemCacheItem)
      {

         auto & item = pair.element2();

         auto strItemKey = normalize_file_system_cache_key(item.m_strName2);

         if (strItemKey == strKey
            || strItemKey.begins(strPrefix)
            || (strParent.has_character() && strItemKey == strParent))
         {

            iaErase.add(pair.element1());

            continue;

         }

         if (item.m_p)
         {

            auto strPathKey = normalize_file_system_cache_key(item.path());

            if (strPathKey == strKey
               || strPathKey.begins(strPrefix)
               || (strParent.has_character() && strPathKey == strParent))
            {

               iaErase.add(pair.element1());

            }

         }

      }

      for (auto iErase : iaErase)
      {

         m_mapFileSystemCacheItem.erase(iErase);

      }

   }
   catch (...)
   {

   }

}


void file_system_cache::clear_file_system_cache()
{

   critical_section_lock criticalsectionlock(&m_criticalsectionFileSystemCacheItem);

   try
   {

      _synchronous_lock synchronouslock(m_pmutexFileSystemItem, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      try
      {

         m_mapFileSystemItem.erase_all();
         m_mapFileSystemCacheItem.erase_all();

      }
      catch (...)
      {

      }

   }
   catch (...)
   {


   }

}


//bool file_system_cache::file_system_file_exists(const ::file_system_cache_item& pfilesystemcacheitem)
//{
//
//   _synchronous_lock synchronouslock(m_pmutexRealPath, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   auto& pfilesystemcacheitem = m_mapRealPath[pfilesystemcacheitem.path()];
//
//   if (!pfilesystemcacheitem.m_bFileExists2.is_set())
//   {
//
//      pfilesystemcacheitem.m_bFileExists2 = m_pfilesysteminterface->file_system_file_exists(pfilesystemcacheitem);
//
//   }
//
//   return pfilesystemcacheitem.m_bFileExists2;
//
//}
//
//
//void file_system_cache::set_include_matches_file_exists(const ::file_system_cache_item& pfilesystemcacheitem, bool bFileExists)
//{
//
//   _synchronous_lock synchronouslock(m_pmutexRealPath, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   m_mapIncludeMatchesFileExists2.set_at(pfilesystemcacheitem.m_pathReal, bFileExists);
//
//}
//
//
//bool file_system_cache::file_system_is_folder(const ::file_system_cache_item& pfilesystemcacheitem)
//{
//
//   _synchronous_lock synchronouslock(m_pmutexRealPath, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   auto& bIsDir = m_mapIncludeMatchesIsDir2[pfilesystemcacheitem.m_pathReal];
//
//   if (!bIsDir.is_set())
//   {
//
//      bIsDir = m_pfilesysteminterface->file_system_is_folder(pfilesystemcacheitem);
//
//   }
//
//   return bIsDir;
//
//}
//
//
//bool file_system_cache::file_system_has_script(const ::file_system_cache_item& pfilesystemcacheitem)
//{
//
//   if (!pfilesystemcacheitem.is_ok())
//   {
//
//      return false;
//
//   }
//
//   _synchronous_lock synchronouslock(m_pmutexIncludeHasScript, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   auto& bHasScript = m_mapIncludeHasScript2[pfilesystemcacheitem.m_pathReal];
//
//   if (!bHasScript.is_set())
//   {
//
//      bHasScript = m_pfilesysteminterface->file_system_has_script(pfilesystemcacheitem);
//
//   }
//
//   return bHasScript;
//
//}
//
//
//string file_system_cache::file_system_expanded_md5(const ::file_system_cache_item& pfilesystemcacheitem)
//{
//
//   _synchronous_lock synchronouslock(m_pmutexRealPath, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   return m_mapIncludeExpandMd5[pfilesystemcacheitem.m_pathReal];
//
//}
//
//
//void file_system_cache::set_include_expand_md5(const ::file_system_cache_item& pfilesystemcacheitem, const ::scoped_string& scopedstrMd5)
//{
//
//   _synchronous_lock synchronouslock(m_pmutexRealPath, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
//
//   m_mapIncludeExpandMd5[pfilesystemcacheitem.m_pathReal] = scopedstrMd5;
//
//}


file_system_cache_item file_system_cache::file_system_item(
   const ::scoped_string & scopedstrName, 
   ::file_system_real_path_interface* pfilesystemrealpathinterface,
   ::file_system_interface* pfilesysteminterface)
{

   auto strKey = normalize_file_system_cache_key(scopedstrName);

   _synchronous_lock synchronouslock(m_pmutexFileSystemItem, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   auto & pfilesystemitem = m_mapFileSystemItem[strKey];

   if (pfilesystemitem.m_estatus != success_already_set)
   {

      synchronouslock.unlock();

      auto pfilesystemitemNew = pfilesysteminterface->file_system_item(scopedstrName, pfilesystemrealpathinterface);

      synchronouslock._lock();

      auto & pfilesystemitemCurrent = m_mapFileSystemItem[strKey];

      pfilesystemitemCurrent = pfilesystemitemNew;

      pfilesystemitemCurrent.m_estatus = success_already_set;

      return { scopedstrName, pfilesystemitemCurrent };

   }

   return { scopedstrName, pfilesystemitem };

}



