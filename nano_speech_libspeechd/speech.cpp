#include "platform.h"
#include "speech.h"

#include <libspeechd.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <map>
#include <mutex>
#include <poll.h>
#include <set>
#include <string>
#include <vector>


namespace libspeechd::nano::speech
{

   namespace
   {

      struct notification_state
      {

         std::mutex mutex;

         std::condition_variable changed;

         std::set<size_t> pending;

         std::set<size_t> early;

         bool submitting = false;

      };

      std::mutex notifications_mutex;

      std::map<size_t, std::weak_ptr<notification_state>> notifications;

      void completed(size_t message, size_t client, SPDNotificationType)
      {

         try
         {

            std::shared_ptr<notification_state> state;

            {

               std::lock_guard lock(notifications_mutex);

               auto iterator = notifications.find(client);

               if (iterator != notifications.end())
                  state = iterator->second.lock();

            }

            if (!state)
               return;

            std::lock_guard lock(state->mutex);

            if (state->pending.erase(message))
               state->changed.notify_all();
            else if (state->submitting)
               state->early.insert(message);

         }
         catch (...)
         {
         }

      }

      class connection
      {
      public:

         explicit connection(const std::string & language)
         {

            m_connection.reset(spd_open("ca2", "speech", nullptr, SPD_MODE_THREADED));

            if (!m_connection)
               throw ::exception(error_resource, "Could not connect to Speech Dispatcher");

            m_client = spd_get_client_id(m_connection.get());

            if (m_client < 0)
               throw ::exception(error_failed, "Speech Dispatcher did not provide a client ID");

            m_connection->callback_end = completed;

            m_connection->callback_cancel = completed;

            if (spd_set_notification_on(m_connection.get(), SPD_END) < 0
               || spd_set_notification_on(m_connection.get(), SPD_CANCEL) < 0)
               throw ::exception(error_failed, "Could not enable Speech Dispatcher notifications");

            if (!language.empty() && spd_set_language(m_connection.get(), language.c_str()) < 0)
               throw ::exception(error_failed, "Speech Dispatcher rejected the requested language");

            m_defaultVoice = spd_get_voice_type(m_connection.get());

            std::lock_guard lock(notifications_mutex);

            notifications[static_cast<size_t>(m_client)] = m_state;

         }

         ~connection()
         {

            m_connection.reset();

            std::lock_guard lock(notifications_mutex);

            auto iterator = notifications.find(static_cast<size_t>(m_client));

            if (iterator != notifications.end() && iterator->second.lock() == m_state)
               notifications.erase(iterator);

         }

         bool connected() const
         {

            struct pollfd socket{spd_fd(m_connection.get()), 0, 0};

            return socket.fd >= 0 && (::poll(&socket, 1, 0) <= 0
               || !(socket.revents & (POLLERR | POLLHUP | POLLNVAL)));

         }

         void speak(const char * text, enum_gender gender, bool synchronous)
         {

            int message;

            {

               std::lock_guard command(m_commands);

               auto voice = m_defaultVoice;

               if (gender == e_gender_female)
                  voice = SPD_FEMALE1;
               else if (gender == e_gender_male)
                  voice = SPD_MALE1;

               if (voice > 0 && spd_set_voice_type(m_connection.get(), voice) < 0)
                  throw ::exception(error_failed, "Speech Dispatcher rejected the requested voice");

               {

                  std::lock_guard lock(m_state->mutex);

                  m_state->submitting = true;

               }

               message = spd_say(m_connection.get(), SPD_MESSAGE, text);

               {

                  std::lock_guard lock(m_state->mutex);

                  m_state->submitting = false;

                  if (message >= 0 && !m_state->early.contains(static_cast<size_t>(message)))
                     m_state->pending.insert(static_cast<size_t>(message));

                  m_state->early.clear();

               }

            }

            if (message < 0)
               throw ::exception(error_failed, "Speech Dispatcher rejected the speech request");

            if (synchronous)
            {

               std::unique_lock lock(m_state->mutex);

               while (m_state->pending.contains(static_cast<size_t>(message)))
               {

                  m_state->changed.wait_for(lock, std::chrono::milliseconds(250));

                  if (!connected())
                     throw ::exception(error_io, "Speech Dispatcher disconnected during speech");

               }

            }

         }

         bool is_speaking()
         {

            std::lock_guard lock(m_state->mutex);

            return connected() && !m_state->pending.empty();

         }

         void stop()
         {

            std::lock_guard command(m_commands);

            if (connected() && spd_cancel(m_connection.get()) < 0)
               throw ::exception(error_failed, "Could not cancel Speech Dispatcher speech");

            std::lock_guard lock(m_state->mutex);

            m_state->pending.clear();

            m_state->changed.notify_all();

         }

      private:

         std::mutex m_commands;

         std::shared_ptr<notification_state> m_state = std::make_shared<notification_state>();

         std::unique_ptr<SPDConnection, decltype(&spd_close)> m_connection{nullptr, spd_close};

         int m_client = -1;

         SPDVoiceType m_defaultVoice{};

      };

      std::string language_key(const ::scoped_string & language)
      {

         ::string text(language);

         std::string key(text.c_str());

         std::replace(key.begin(), key.end(), '_', '-');

         return key;

      }

   } // namespace

   struct speech::implementation
   {

      std::mutex mutex;

      std::map<std::string, std::shared_ptr<connection>> connections;

      std::vector<std::shared_ptr<connection>> matching(const ::scoped_string & language)
      {

         auto key = language_key(language);

         std::lock_guard lock(mutex);

         std::vector<std::shared_ptr<connection>> matches;

         for (auto & [name, session] : connections)
         {

            if (session && (key.empty() || key == name))
               matches.push_back(session);

         }

         return matches;

      }

   };

   speech::speech() : m_implementation(std::make_unique<implementation>())
   {

   }

   speech::~speech() = default;

   void speech::speak(const ::scoped_string & text, const ::scoped_string & language, enum_gender gender)
   {

      speak_text(text, language, gender, false);

   }

   void speech::speak_text(const ::scoped_string & text, const ::scoped_string & language, enum_gender gender, bool synchronous)
   {

      if (text.is_empty())
         return;

      auto key = language_key(language);

      std::shared_ptr<connection> session;

      {

         std::lock_guard lock(m_implementation->mutex);

         auto & entry = m_implementation->connections[key];

         if (!entry || !entry->connected())
            entry = std::make_shared<connection>(key);

         session = entry;

      }

      ::string message(text);

      session->speak(message.c_str(), gender, synchronous);

   }

   bool speech::is_speaking(const ::scoped_string & language)
   {

      auto matches = m_implementation->matching(language);

      return std::any_of(matches.begin(), matches.end(), [](const auto & session)
      {

         return session->is_speaking();

      });

   }

   void speech::stop(const ::scoped_string & language)
   {

      for (const auto & session : m_implementation->matching(language))
      {

         session->stop();

      }

   }

} // namespace libspeechd::nano::speech

#if 0 // Original SAPI source for reference.
// From acme_windows node::speak to
// nano_speech_sapi nano speech component implementation by
// by camilo on 2024-05-15 01:59 <3ThomasBorregaardSorensen!
#include "platform.h"
#include "speech.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/node.h"
#include "acme/_operating_system.h"
#include "acme/operating_system/windows_common/com/cotaskptr.h"
#include <sapi.h>


namespace sapi
{


   namespace nano
   {


      namespace speech
      {


         speech::speech()
         {



         }


         speech::~speech()
         {


         }



         void speech::speak(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrLang, enum_gender egender)
         {


            if (FAILED(::CoInitialize(NULL)))
            {

               return;

            }

            ISpVoice* pVoice = NULL;

            HRESULT hr = CoCreateInstance(CLSID_SpVoice, NULL, CLSCTX_ALL, IID_ISpVoice, (void**)&pVoice);

            if (SUCCEEDED(hr))
            {

               wstring wstr = scopedstr;

               hr = pVoice->Speak((LPCWSTR)wstr, NULL, NULL);

               pVoice->Release();

               pVoice = NULL;

            }

            ::CoUninitialize();


         }


         comptr < ISpVoice > speech::SpGetVoiceByLangAndGender(const ::scoped_string& scopedstrLang, enum_gender egender)
         {

            node()->defer_co_initialize_ex(false);

            if (egender == e_gender_none)
            {

               egender = e_gender_male;

            }

            _synchronous_lock synchronouslock(this->synchronization());

            comptr < ISpVoice >& pvoice = m_voicemap[scopedstrLang][egender];

            HRESULT hr = S_OK;

            if (pvoice.is_set())
            {

               return pvoice;

            }

            pvoice.CoCreateInstance(CLSID_SpVoice);

            auto ptoken = SpGetTokenByLangAndGender(scopedstrLang, egender);

            if (ptoken)
            {

               hr = pvoice->SetVoice(ptoken);

               if (FAILED(hr))
               {

                  throw ::exception(error_failed);

               }

            }

            return pvoice;

         }


         comptr < ISpObjectToken > speech::SpGetTokenByLangAndGender(const ::scoped_string& scopedstrLang, enum_gender egender)
         {

            comptr < ISpObjectToken >& ptoken = m_tokenmap[scopedstrLang][egender];

            if (ptoken.is_set())
            {

               return ptoken;

            }

            HRESULT hr = E_FAIL;

            if (scopedstrLang.is_empty() && egender == e_gender_none)
            {

               hr = SpGetDefaultTokenFromCategoryId(SPCAT_VOICES, &ptoken, false);

               if (SUCCEEDED(hr))
               {

                  return ptoken;

               }

            }

#if !defined(__REACTOS__)
            if (SpGetDefaultTokenFromCategoryId__LangAndGender(L"HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Speech_OneCore\\Voices", &ptoken, scopedstrLang, egender, "", false))
            {
               return ptoken;
            }
#endif
            // The helper returns bool, not HRESULT. Classic SAPI also works on XP.
            if (SpGetDefaultTokenFromCategoryId__LangAndGender(SPCAT_VOICES, &ptoken, scopedstrLang, egender, "", false))
            {

               return ptoken;

            }

            return nullptr;

         }

         // Declare local identifiers:

         HRESULT speech::SpGetCategoryFromId(const WCHAR* pszCategoryId, ISpObjectTokenCategory** ppCategory, BOOL fCreateIfNotExist)
         {
            HRESULT hr;

            comptr < ISpObjectTokenCategory > pcategory;
            hr = pcategory.CoCreateInstance(CLSID_SpObjectTokenCategory);

            if (SUCCEEDED(hr))
            {
               hr = pcategory->SetId(pszCategoryId, fCreateIfNotExist);
            }

            if (SUCCEEDED(hr))
            {
               *ppCategory = pcategory.detach();
            }

            return hr;
         }


         HRESULT speech::SpGetTokenFromId(const WCHAR* pszTokenId, ISpObjectToken** ppToken, BOOL fCreateIfNotExist)
         {
            HRESULT hr;

            comptr < ISpObjectToken > ptoken;
            hr = ptoken.CoCreateInstance(CLSID_SpObjectToken);

            if (SUCCEEDED(hr))
            {
               hr = ptoken->SetId(nullptr, pszTokenId, fCreateIfNotExist);
            }

            if (SUCCEEDED(hr))
            {
               *ppToken = ptoken.detach();
            }


            return hr;

         }

         HRESULT speech::SpGetDefaultTokenFromCategoryId(
            const WCHAR* pszCategoryId,
            ISpObjectToken** ppToken,
            BOOL fCreateCategoryIfNotExist)
         {
            HRESULT hr;

            comptr<ISpObjectTokenCategory> pcategory;
            hr = SpGetCategoryFromId(pszCategoryId, &pcategory, fCreateCategoryIfNotExist);

            if (SUCCEEDED(hr))
            {
               cotaskptr < LPWSTR > pszTokenId;
               hr = pcategory->GetDefaultTokenId(&pszTokenId);
               if (SUCCEEDED(hr))
               {
                  hr = SpGetTokenFromId(pszTokenId, ppToken);

               }
            }

            return hr;
         }


         bool speech::SpGetDefaultTokenFromCategoryId__LangAndGender(
            const WCHAR* pszCategoryId,
            ISpObjectToken** ppToken,
            const ::scoped_string& scopedstrLang,
            enum_gender egender,
            const_char_pointer pszAttributes,
            BOOL fCreateCategoryIfNotExist)
         {

            HRESULT hr = _SpGetDefaultTokenFromCategoryId__LangAndGender
            (pszCategoryId,
               ppToken,
               scopedstrLang,
               egender,
               pszAttributes,
               fCreateCategoryIfNotExist);

            if (SUCCEEDED(hr))
            {

               return true;

            }

            if (egender != e_gender_none)
            {

               hr = _SpGetDefaultTokenFromCategoryId__LangAndGender
               (pszCategoryId,
                  ppToken,
                  scopedstrLang,
                  e_gender_none,
                  pszAttributes,
                  fCreateCategoryIfNotExist);

               if (SUCCEEDED(hr))
               {

                  return true;

               }

            }

            if (scopedstrLang.has_character())
            {

               hr = _SpGetDefaultTokenFromCategoryId__LangAndGender
               (pszCategoryId,
                  ppToken,
                  "en-us",
                  egender,
                  pszAttributes,
                  fCreateCategoryIfNotExist);

               if (SUCCEEDED(hr))
               {

                  return true;

               }


            }

            return false;

         }


         bool speech::_SpGetDefaultTokenFromCategoryId__LangAndGender(
            const WCHAR* pszCategoryId,
            ISpObjectToken** ppToken,
            const ::scoped_string& scopedstrLang,
            enum_gender egender,
            const_char_pointer pszAttributes,
            BOOL fCreateCategoryIfNotExist)
         {

            HRESULT hr;

            comptr<ISpObjectTokenCategory> pcategory;

            hr = SpGetCategoryFromId(pszCategoryId, &pcategory, fCreateCategoryIfNotExist);

            string str(scopedstrLang);

            str.make_lower();

            string strLang;

            if (str == "en" || str == "us" || str == "english")
            {

               strLang = "409";

            }
            else if (str == "pt" || str == "br" || str == "portugues" || str == "português")
            {

               strLang = "416";

            }
            else
            {

               ::property_set set;

               string strNetworkPayload = file()->as_string("matter://speech/windows/lang.network_payload");

               try
               {

                  set.parse_network_payload(strNetworkPayload);

               }
               catch (...)
               {

               }

               if (set[str].has_character())
               {

                  strLang = set[str];

               }
               else
               {

                  strLang = "409";

               }

            }

            string strAttributes(pszAttributes);

            string_array_base straAttributes;

            straAttributes.add_smallest_tokens(strAttributes, { ";" });

            straAttributes.insert_at(0, "Language=" + strLang);

            if (egender == e_gender_male)
            {

               straAttributes.insert_at(1, "Gender=Male");

            }
            else if (egender == e_gender_female)
            {

               straAttributes.insert_at(1, "Gender=Female");

            }

            //auto pFind = straAttributes.find_first_begins_ci("voice=");

            //string strVoice;

            //if (::is_set(pFind))
            //{

            //   strVoice = straAttributes.erase_at(iFind);

            //}

            if (SUCCEEDED(hr))
            {
               //      WCHAR * pszTokenId;
               // Declare local identifiers:
               HRESULT                           hr = S_OK;
               comptr<IEnumSpObjectTokens>      cpSpEnumTokens;

               if (SUCCEEDED(hr))
               {

                  hr = pcategory->EnumTokens(nullptr, nullptr, &cpSpEnumTokens);

               }

               ULONG ulCount;

               if (SUCCEEDED(hr))
               {

                  cpSpEnumTokens->GetCount(&ulCount);

               }

               auto iAttributesToMatchCount = straAttributes.get_count();

               for (; iAttributesToMatchCount >= 0; iAttributesToMatchCount--)
               {

                  for (ULONG i = 0; i < ulCount; i++)
                  {

                     comptr<ISpObjectToken> ptoken;

                     hr = cpSpEnumTokens->Item(i, &ptoken);

                     if (SUCCEEDED(hr))
                     {

                        bool bAllMatch = true;

                        for (::i32 iAttribute = 0; iAttribute < iAttributesToMatchCount; iAttribute++)
                        {

                           wstring wstrAttribute = straAttributes[iAttribute];

                           BOOL bMatches;

                           hr = ptoken->MatchesAttributes(wstrAttribute, &bMatches);

                           if (FAILED(hr) || !bMatches)
                           {

                              bAllMatch = false;

                              break;

                           }

                        }

                        if (bAllMatch)
                        {

                           *ppToken = ptoken;

                           ptoken.m_p = nullptr;

                           return true;

                        }

                     }

                  }

               }

               //for (ULONG i = 0; i < ulCount; i++)
               //{

               //   comptr<ISpObjectToken> ptoken;

               //   hr = cpSpEnumTokens->Item(i, &ptoken);

               //   if (SUCCEEDED(hr))
               //   {

               //      wstring wstrLang;

               //      wstrLang = L"Language=";
               //      wstrLang += wstring(strLang);
               //      BOOL bMatches;

               //      hr = ptoken->MatchesAttributes(wstrLang, &bMatches);


               //      if (SUCCEEDED(hr) && bMatches)
               //      {
               //         *ppToken = ptoken;
               //         ptoken.m_p = nullptr;
               //         return true;
               //      }


               //   }

               //}

               return SUCCEEDED(SpGetDefaultTokenFromCategoryId(SPCAT_VOICES, ppToken, false));

            }

            return SUCCEEDED(hr);
         }


      } // namespace speech


   } // namespace nano


} // namespace sapi
#endif
