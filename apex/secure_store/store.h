#pragma once

namespace secure_store
{
   class CLASS_DECL_APEX store : virtual public ::object
   {
   public:
      // A null account selects a token-only entry. Named accounts carry a login pair.
      virtual bool read(const string & target, string & secret, string * account = nullptr);
      virtual bool write(const string & target, const string & secret, const string * account = nullptr);
      virtual void erase(const string & target);
      virtual bool confirm(const string & title, const string & message);
      virtual bool prompt(const string & target, const string & title, const string & message,
                          string & account, string & secret);
      virtual void random_bytes(memory & bytes);
      virtual ::file::path local_folder();
      virtual bool replace(const ::file::path & destination, const ::file::path & temporary);
   };

   CLASS_DECL_APEX ::pointer<store> open_store(::particle * context);
}
