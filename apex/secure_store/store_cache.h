#pragma once

#include "store.h"
#include "acme/parallelization/task.h"

namespace secure_store
{
   // The application supplies the publication location and the cache provider.
   class CLASS_DECL_APEX store_cache : public ::task
   {
   public:
      ::pointer<store> m_store;
      ::file::path m_root;
      ::file::path m_state;
      string m_packageUrl;
      string m_origin;
      string m_cacheKey;
      ::file::path m_storeRoot;
      ::file::path m_publicRoot;
      ::file::path m_publicStoreRoot;

      void run() override;
      virtual bool authorize() = 0;
      virtual bool purge(const string_array_base & urls) = 0;
      virtual void log_event(const ::scoped_string & scopedstrMessage);

   protected:
      string marker();
      bool inventory(string_array_base & entries, const ::scoped_string & phase, const ::file::path & targetRoot = {});
      string_array_base metadata_inventory(const ::file::path & targetRoot);
      bool sync_to_public(const ::file::path & sourceRoot, const ::file::path & publicRoot);
      bool request(const string & path, bool direct, string & output, ::i32 & httpStatus);
      bool verify(const string_array_base & entries, bool direct);
      bool commit(const ::file::path & path, const string & value);
      bool changed_urls(string_array_base & urls, const string_array_base & entries, const string & receipt);
      bool publish();
      bool publish_target(const ::file::path & root, const ::file::path & state, const string & packageUrl, const ::file::path & publicRoot = {});
   };
}
