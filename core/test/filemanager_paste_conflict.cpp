#include "core/filesystem/filemanager/paste_conflict.h"
#include <string>
#include <vector>

int main()
{
   using ::filemanager::enum_paste_conflict_action;
   using ::filemanager::paste_conflict_choice;
   using ::filemanager::paste_conflict_state;

   // 1. Single-file replace/skip without apply-to-next prompts every time.
   {
      paste_conflict_state state;
      std::vector<std::string> prompted;
      int call = 0;
      auto first = state.resolve(std::string("a.png"), [&](const std::string & name)
      {
         prompted.push_back(name);
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_replace, false};
      });
      auto second = state.resolve(std::string("b.png"), [&](const std::string & name)
      {
         prompted.push_back(name);
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_skip, false};
      });
      if (first != enum_paste_conflict_action::e_replace) return 1;
      if (second != enum_paste_conflict_action::e_skip) return 2;
      if (call != 2 || prompted.size() != 2 || prompted[0] != "a.png" || prompted[1] != "b.png") return 3;
   }

   // 2. Replace with apply-to-next remembers Replace for all subsequent conflicts.
   {
      paste_conflict_state state;
      int call = 0;
      auto first = state.resolve(std::string("a.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_replace, true};
      });
      auto second = state.resolve(std::string("b.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_cancel, false};
      });
      auto third = state.resolve(std::string("c.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_skip, false};
      });
      if (first != enum_paste_conflict_action::e_replace) return 4;
      if (second != enum_paste_conflict_action::e_replace) return 5;
      if (third != enum_paste_conflict_action::e_replace) return 6;
      if (call != 1) return 7;
   }

   // 3. Skip with apply-to-next remembers Skip for all subsequent conflicts.
   {
      paste_conflict_state state;
      int call = 0;
      auto first = state.resolve(std::string("a.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_skip, true};
      });
      auto second = state.resolve(std::string("b.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_replace, false};
      });
      if (first != enum_paste_conflict_action::e_skip) return 8;
      if (second != enum_paste_conflict_action::e_skip) return 9;
      if (call != 1) return 10;
   }

   // 4. Cancel never becomes a persisted default, even if checkbox was ticked.
   {
      paste_conflict_state state;
      int call = 0;
      auto first = state.resolve(std::string("a.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_cancel, true};
      });
      if (first != enum_paste_conflict_action::e_cancel) return 11;
      if (state.m_bHasDefault) return 12;
      auto second = state.resolve(std::string("b.png"), [&](const std::string &)
      {
         ++call;
         return paste_conflict_choice{enum_paste_conflict_action::e_replace, false};
      });
      if (second != enum_paste_conflict_action::e_replace || call != 2) return 13;
   }

   return 0;
}
