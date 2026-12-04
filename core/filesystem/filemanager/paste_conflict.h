#pragma once


namespace filemanager
{


   enum class enum_paste_conflict_action
   {

      e_replace,
      e_skip,
      e_cancel,

   };


   struct paste_conflict_choice
   {

      enum_paste_conflict_action m_eaction = enum_paste_conflict_action::e_cancel;
      bool m_bApplyToNext = false;

   };


   struct paste_conflict_state
   {

      bool m_bHasDefault = false;
      enum_paste_conflict_action m_edefaultAction = enum_paste_conflict_action::e_cancel;

      template < typename NAME, typename PROMPTER >
      enum_paste_conflict_action resolve(const NAME & name, PROMPTER && prompt)
      {

         if (m_bHasDefault)
         {

            return m_edefaultAction;

         }

         paste_conflict_choice choice = prompt(name);

         if (choice.m_bApplyToNext
            && (choice.m_eaction == enum_paste_conflict_action::e_replace
               || choice.m_eaction == enum_paste_conflict_action::e_skip))
         {

            m_bHasDefault = true;
            m_edefaultAction = choice.m_eaction;

         }

         return choice.m_eaction;

      }

   };


} // namespace filemanager
