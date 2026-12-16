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

      void run() override;
      virtual bool authorize() = 0;
      virtual bool purge() = 0;

   protected:
      string marker();
      string_array_base inventory();
      bool request(const string & path, bool direct, string & output);
      bool verify(const string_array_base & entries, bool direct);
      bool commit(const ::file::path & path, const string & value);
      bool publish();
   };
}
