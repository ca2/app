#include "platform.h"

#include "app-graphics/gcom/gcom/gcom_slide.h"


namespace browser
{


   pane_impact::pane_impact(::particle * pparticle) :
      object(pparticle),
      ::user::tab_impact(pparticle),
      ::userex::pane_tab_impact(pparticle),
      place_holder_container(pparticle)
   {

      m_pimpactLast = nullptr;
      m_pimpactLastBilbo = nullptr;
      m_prollfps = nullptr;
      m_pimpactdataTopic = nullptr;

      papp->m_ppaneimpact = this;

   }


   pane_impact::~pane_impact()
   {

   }


   void pane_impact::assert_ok() const
   {

      ::user::impact::assert_ok();

   }


   void pane_impact::dump(dump_context & dumpcontext) const
   {

      ::user::impact::dump(dumpcontext);

   }


   void pane_impact::install_message_routing(::channel * pchannel)
   {

      ::userex::pane_tab_impact::install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_create, pchannel, this, &pane_impact::on_message_create);

   }


   void pane_impact::on_message_create(::message::message * pmessage)
   {
      if(pmessage->previous())
         return;

      set_tab("Menu",MENU_IMPACT);
      set_tab("gcom", GCOM_IMPACT);
      set_tab("browser", MAIN_IMPACT);
      set_tab("switcher",MAIN_SWITCHER_IMPACT);
      set_tab("Font","font_selection_impact");
      set_tab("Color", "color_selection_impact");
#if 1
      set_tab("Open", "file_manager_impact");
#endif

      set_current_tab_by_id(MAIN_IMPACT);

   }


   void pane_impact::_001OnNcDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::userex::pane_tab_impact::_001OnNcDraw(pdraw2dgraphics);

   }


   void pane_impact::_001OnDraw(::draw2d::graphics_pointer & pdraw2dgraphics)
   {

      ::userex::pane_tab_impact::_001OnDraw(pdraw2dgraphics);

   }


   void pane_impact::on_change_cur_sel()
   {

      ::userex::pane_tab_impact::on_change_cur_sel();
      string strId = get_impact_id();
      string_array_base stra;
      m_prollfps = nullptr;
      m_checkptraBilbo.erase_all();

      stra.explode("->:<-",strId);

      auto ptabpaneMenu = get_tab_by_id(MENU_IMPACT);

      if (ptabpaneMenu != nullptr && ptabpaneMenu->m_pholder != nullptr)
      {

         ptabpaneMenu->m_pholder->hide();

      }

      if(get_impact_id() == MENU_IMPACT
            || get_impact_id() == MAIN_IMPACT
            || get_impact_id() == MAIN_SWITCHER_IMPACT
            || stra.contains(as_string((::i32)MENU_IMPACT))
            || stra.contains(as_string((::i32)MAIN_IMPACT))
            || stra.contains(as_string((::i32)MAIN_SWITCHER_IMPACT)))
      {



         if(ptabpaneFileManager != nullptr && ptabpaneFileManager->m_pholder != nullptr)
         {

            ptabpaneFileManager->m_pholder->hide();

         }

         if (ptabpaneFontSel != nullptr && ptabpaneFontSel->m_pholder != nullptr)
         {

            ptabpaneFontSel->m_pholder->hide();

         }

         if (ptabpaneColorSel != nullptr && ptabpaneColorSel->m_pholder != nullptr)
         {

            ptabpaneColorSel->m_pholder->hide();

         }

         if(get_impact_id() == MENU_IMPACT)
         {
            
            auto ptabpaneMenu = get_tab_by_id(MENU_IMPACT);
            
            m_pimpactLast = dynamic_cast < impact_base * > (ptabpaneMenu->m_pholder->get_child_by_id("browser_gcom"));
            m_pimpactdataTopic = m_pimpactdata;
            m_strTopicTitle = ptabpaneMenu->m_straTitle.implode(" ");

         }
         else if(get_impact_id() == MAIN_IMPACT)
         {

            m_pimpactLast = dynamic_cast < impact_base * > (get_pane_by_id(MAIN_IMPACT)->m_pholder->get_child_by_id("browser_impact"));
            m_pimpactLastBilbo = dynamic_cast < impact * > (get_pane_by_id(MAIN_IMPACT)->m_pholder->get_child_by_id("browser_impact"));
            m_pimpactLast->set_need_layout();
            m_pimpactdataTopic = m_pimpactdata;
            m_strTopicTitle = get_pane_by_id(MAIN_IMPACT)->m_straTitle.implode(" ");

         }
         else if (get_impact_id() == MAIN_SWITCHER_IMPACT)
         {

            m_pimpactLast = dynamic_cast < impact_base * > (get_pane_by_id(MAIN_SWITCHER_IMPACT)->m_pholder->get_child_by_id("browser_switcher_impact"));
            m_pimpactLastBilbo = dynamic_cast < impact * > (get_pane_by_id(MAIN_SWITCHER_IMPACT)->m_pholder->get_child_by_id("browser_switcher_impact"));
            m_pimpactLast->set_need_layout();
            m_pimpactdataTopic = m_pimpactdata;
            m_strTopicTitle = get_pane_by_id(MAIN_SWITCHER_IMPACT)->m_straTitle.implode(" ");

         }
         else if (stra.contains(as_string((::i32)MAIN_IMPACT))
                  && stra.contains(as_string((::i32)MAIN_SWITCHER_IMPACT)))
         {

            {

               auto pviewLast = dynamic_cast <impact_base *> (get_child_by_id("browser_impact"));
               //m_pimpactLastBilbo = dynamic_cast <impact *> (get_pane_by_id(MAIN_IMPACT)->m_pholder->get_child_by_id("browser_impact"));
               pviewLast->set_need_layout();
               //m_pimpactdataTopic = m_pimpactdata;
               //m_strTopicTitle = get_pane_by_id(MAIN_IMPACT)->m_straTitle.implode(" ");

            }
            {
               auto pviewLast = dynamic_cast <impact_base *> (get_child_by_id("browser_switcher_impact"));
               //m_pimpactLastBilbo = dynamic_cast <impact *> (get_pane_by_id(MAIN_SWITCHER_IMPACT)->m_pholder->get_child_by_id("browser_switcher_impact"));
               pviewLast->set_need_layout();
               //m_pimpactdataTopic = m_pimpactdata;
               //m_strTopicTitle = get_pane_by_id(MAIN_SWITCHER_IMPACT)->m_straTitle.implode(" ");
            }

         }


      }
      else if (get_impact_id() == MENU_IMPACT)
      {

         ::file::path path = prepare_menu_impact();

         if (!m_pdocMenu->open_document(path))
         {

            message_box(get_parent_frame(), "Failed to open the menu.", ::user::e_message_box_ok);

            return;

         }

         string str;

         ::user::impact * pimpact = m_pdocMenu->get_impact(0);

         m_prollfps = dynamic_cast <::user::plain_edit_impact *> (pimpact->get_child_by_id("roll_per_second"));

         m_pimpactLast->datastream()->get("cur_fps_text", str);

         if (m_prollfps != nullptr)
         {

            m_prollfps->set_text(str, ::e_source_database);

         }

         if (m_pimpactLastBilbo == m_pimpactLast)
         {

            ::i32 i = 1;

            for (auto & pslide : m_pimpactLastBilbo->m_prender->slideshow())
            {

               ::pointer<::user::check_box>pcheck = pimpact->get_child_by_id("slide" + as_string(i));

               m_checkptraBilbo.add(pcheck);

               m_checkptraBilbo.last()->set_check(pslide->m_bDatabase ? ::e_check_checked : ::e_check_unchecked, ::e_source_sync);

               i++;

            }

         }

      }
      else if (get_impact_id() == "font_selection_impact")
      {

         ::pointer<::user::font_list_impact>pfontview = ptabpaneFontSel->m_pholder->get_child_by_id("font_list_impact");

         if (m_pimpactLastBilbo != nullptr && pfontview.is_set())
         {

            pfontview->set_sel_by_name(m_pimpactLastBilbo->m_prender->m_strFont);

         }

      }
      else if (get_impact_id() == "color_selection_impact")
      {

         if (m_pimpactLastBilbo != nullptr && m_pcolorimpact != nullptr)
         {

            m_pcolorimpact->set_color(m_pimpactLastBilbo->m_prender->m_hlsForeground);

         }

      }

      if (m_pimpactdataOld != nullptr && m_pimpactdataOld->id() == "font_selection_impact")
      {

         ::pointer<::user::font_list_impact>pfontview = ptabpaneFontSel->m_pholder->get_child_by_id("font_list_impact");

         if (m_pimpactLastBilbo != nullptr && pfontview.is_set())
         {

            m_pimpactLastBilbo->m_prender->m_strFontHover.empty();

            m_pimpactLastBilbo->set_need_layout();

         }

      }


   }



   void pane_impact::on_create_impact(::user::impact_data * pimpactdata)
   {

      switch(pimpactdata->id())
      {
      case MENU_IMPACT:
      {

         m_pdocMenu = papp->create_child_form(this,pimpactdata->m_pplaceholder);

         ::user::impact * pimpact = m_pdocMenu->get_impact(0);

         m_pimpactdata->m_puserinteraction = pimpact->get_parent_frame();

      }
      break;
      case GCOM_IMPACT:
      {
         create_impact < gcom >(pimpactdata);


      }

      break;
      case MAIN_IMPACT:
      {

         papp->m_ptemplateHelloBrowserView->create_subdocument(pimpactdata);

      }
      break;
      case MAIN_SWITCHER_IMPACT:
      {

         papp->m_ptemplateHelloBrowserSwitcher->create_subdocument(pimpactdata);

      }
      break;
      }

      ::userex::pane_tab_impact::on_create_impact(pimpactdata);

   }


   void pane_impact::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {

      if(m_pdocMenu != nullptr && ptopic->is_about(m_pdocMenu->get_impact(0)))
      {

         if(ptopic->id() == ::id_after_change_text)
         {

            if(m_prollfps != nullptr && ptopic->user_interaction_id() == "roll_per_second" && !ptopic->m_context.is(::e_source_initialize)
                  && !ptopic->m_context.is(::e_source_database))
            {

               try
               {
                  string str;
                  ::f64 d = m_prollfps->get_ex_value()["real"];
                  if(m_pimpactLast != nullptr)
                  {


                     {

                        string str;

                        m_prollfps->get_text(str);

                        m_pimpactLast->datastream()->set("cur_fps_text",str);

                     }

                     {

                        ::payload v;

                        v = d;

                        m_pimpactLast->datastream()->set("cur_per_second",v);

                     }
                     m_pimpactLast->m_frequencyFramesPerSecond = d;
                     m_pimpactLast->m_timeRoll.Now();
                  }
                  //if(fabs(d) < 0.0000000001)
                  //{
                  //   m_prollspf->set_text("",::e_source_initialize);
                  //}
                  //else
                  //{
                  //   m_prollspf->set_text(as_string(1.0/d),::e_source_initialize);
                  //}
               }
               catch(...)
               {
               }

               ptopic->m_bRet = true;
               return;


            }
            //else if(ptopic->user_interaction_id() == "roll_spf" && !ptopic->m_context.is_source(::e_source_initialize))
            //{

            //   try
            //   {
            //      string str;
            //      m_prollspf->get_text(str);
            //      ::f64 d = atof(str);
            //      if(fabs(d) < 0.0000000001)
            //      {
            //         m_prollfps->set_text("",::e_source_initialize);
            //      }
            //      else
            //      {
            //         m_pflagview->m_frequencyFramesPerSecond = 1.0/ d;
            //         m_pflagview->m_dwRoll= ::time::now();
            //         m_prollfps->set_text(as_string(1.0 / d),::e_source_initialize);
            //      }
            //   }
            //   catch(...)
            //   {
            //   }

            //}


         }
         else if (ptopic->id() == ::id_set_check && ptopic->user_interaction() != nullptr)
         {

            string strCheck = ptopic->user_interaction_id();


            if (strCheck.case_insensitive_begins_eat("slide"))
            {

               if (ptopic->user_interaction() != nullptr && !ptopic->m_context.is(::e_source_initialize)
                     && !ptopic->m_context.is(::e_source_sync))
               {

                  ::i32 iCheck = atoi(strCheck);

                  ::pointer<::user::check>pcheck = ptopic->user_interaction();

                  if (m_pimpactLastBilbo != nullptr && pcheck.is_set())
                  {

                     auto pslide = m_pimpactLastBilbo->m_prender->slideshow()[iCheck - 1];

                     pslide->enable(pcheck->echeck() == ::e_check_checked);

                     m_pimpactLastBilbo->datastream()->set("slide." + pslide->m_strPath, pslide->m_bDatabase);

                     //m_pimpactLastBilbo->m_prender->defer_update_slide_show();

                  }

                  ptopic->m_bRet = true;
                  return;


               }

            }
         }

      }
      else
      {

         if (m_pfontimpact != nullptr && ptopic->user_interaction() == m_pfontimpact->m_pimpact)
         {

            if (ptopic->id() == ::id_after_change_cur_sel)
            {

               string strFont = m_pfontimpact->m_pimpact->get_cur_sel_face_name();

               if (strFont.has_character())
               {

                  m_pimpactLastBilbo->m_prender->m_strFontHover.empty();

                  m_pimpactLastBilbo->m_prender->m_strFontSel = strFont;

                  m_pimpactLastBilbo->datastream()->set("cur_font", strFont);

                  m_pimpactLastBilbo->set_need_layout();

               }

            }
            else if (ptopic->id() == ::id_after_change_cur_hover)
            {

               string strFont = m_pfontimpact->m_pimpact->get_cur_hover_face_name();

               if (strFont.has_character())
               {

                  m_pimpactLastBilbo->m_prender->m_strFontHover = strFont;

                  m_pimpactLastBilbo->set_need_layout();

               }

            }

         }
         else if (ptopic->user_interaction() == m_pcolorimpact)
         {


            if (ptopic->id() == ::id_after_change_cur_sel
                  || ptopic->id() == ::id_after_change_cur_hover)
            {

               m_pcolorimpact->get_color().get_hls(m_pimpactLastBilbo->m_prender->m_hlsForeground);

               if (ptopic->id() == ::id_after_change_cur_sel)
               {

                  m_pimpactLastBilbo->datastream()->set("cur_color", m_pimpactLastBilbo->m_prender->m_hlsForeground);

               }

               m_pimpactLastBilbo->set_need_redraw();

            }

         }


      }


      ::userex::pane_tab_impact::handle(ptopic, phandlercontext);

   }


   ::file::path pane_impact::prepare_menu_impact()
   {

      string str;

      string strBilbo;

      if (m_pimpactLast == nullptr && m_pimpactLastBilbo == nullptr)
      {

         str = file()->as_string("matter://home.html");

      }
      else
      {

         str = file()->as_string("matter://menu.html");

      }

      if (m_pimpactLastBilbo == m_pimpactLast)
      {

         ::i32 i = 1;

         for (auto & pslide : m_pimpactLastBilbo->m_prender->slideshow())
         {

            ::file::path path = pslide->m_strPath;

            string strName = path.title();

            strBilbo += "<input type=\"checkbox\" id=\"slide" + ::str::from(i) + "\" />slide &quot;" + strName + "&quot;<br/>\n<br/>";

            i++;

         }

      }

      if (m_strTopicTitle.has_character())
      {

         str.replace("Hellomultiverse!!", m_strTopicTitle);

      }
      else
      {

         str.replace("Hellomultiverse!!", "");

      }

      str.replace("***bilbo***", strBilbo);

      ::file::path path;

      auto pplatformapplication = platform_application();

      path = pplatformapplication->appdata() / "browser_menu.html";

      file()->put_contents(path, str);

      return path;

   }


   void pane_impact::handle(::topic * ptopic, ::handler_context * phandlercontext)
   {



      ::userex::pane_tab_impact::handle(ptopic, phandlercontext);

   }


} // namespace browser



