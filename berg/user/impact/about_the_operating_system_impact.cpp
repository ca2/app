// From app_simple_application/impact.cpp to app_simple_about_the_operationg_system/main_impact.cpp by
//    camilo on 2026-03-30 17:49 <3ThomasBorregaardSørensen!!
#include "platform.h"
//#include "application.h"
//#include "document.h"
#include "about_the_operating_system_impact.h"
//#include "imaging_freeimage/image_context.h"
#include "acme/platform/_referencing_debugging.h"
#include "acme/user/simple/dialog_box_line.h"
#include "acme/constant/user_message.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/platform/node.h"
#include "acme/prototype/mathematics/mathematics.h"
#include "acme/user/simple/dialog_box_line.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/domain.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/load_image.h"
#include "aura/graphics/write_text/write_text.h"
#include "aura/message/user.h"
#include "berg/platform/application.h"


CLASS_DECL_AURA ::color::color dk_red(); // <3 tbs


namespace berg
{


   about_the_operating_system_impact::about_the_operating_system_impact()
   {

      m_enonclient -= ::user::e_non_client_background;
      m_iSequence = 0;
      m_bNeedFullRedrawOnResize = true;

      m_bDefaultClickHandling = true;

      m_bEmptyAreaIsClientArea = true;

      m_bExtendOnParent = true;
   }


   about_the_operating_system_impact::~about_the_operating_system_impact() {}


#ifdef _DEBUG


   ::i64 about_the_operating_system_impact::increment_reference_count() { return ::user::impact::increment_reference_count(); }


   ::i64 about_the_operating_system_impact::decrement_reference_count() { return ::user::impact::decrement_reference_count(); }


#endif


   void about_the_operating_system_impact::install_message_routing(::channel *psender)
   {

      ::user::impact::install_message_routing(psender);

      USER_MESSAGE_LINK(::user::e_message_create, psender, this, &about_the_operating_system_impact::on_message_create);
      USER_MESSAGE_LINK(::user::e_message_destroy, psender, this,
                        &about_the_operating_system_impact::on_message_destroy);
   }


   void about_the_operating_system_impact::on_message_create(::message::message *pmessage)
   {

      ::pointer<::message::create> pcreate(pmessage);

      // display();

      pcreate->previous();

      if (pcreate->m_bRet)
      {

         return;
      }
      
      ::cast < ::apex::system > papexsystem = system();
      
      auto loadOptionalIcon = [this](const ::string &url, int kind)
      {
         if (url.is_empty()) return;
         ::pointer<about_the_operating_system_impact> self = this;
         fork([self, url, kind]()
         {
            try
            {
               auto image = self->image()->load_image(url, {.draw2d_domain = self->draw2d_domain()});
               if (image.nok()) return;
               self->user_post([self, image, kind]()
               {
                  if (!self->is_window()) return;
                  if (kind == 0) self->m_pimageOperatingSystem = image;
                  else if (kind == 1) self->m_pimageOperatingSystemKernel = image;
                  else self->m_pimageOperatingAmbient = image;
                  self->set_need_redraw();
                  self->post_redraw();
               });
            }
            catch (...)
            {
               self->warning() << "Operating System Information: optional icon unavailable: " << url;
            }
         });
      };
      loadOptionalIcon(papexsystem->operating_system_icon_url({128, 128}), 0);
      loadOptionalIcon(papexsystem->operating_system_kernel_icon_url({64, 64}), 1);
      loadOptionalIcon(papexsystem->operating_ambient_icon_url({64, 64}), 2);
   }

   void about_the_operating_system_impact::on_message_destroy(::message::message *pmessage) {}


   void about_the_operating_system_impact::handle(::topic *ptopic, ::handler_context *phandlercontext)
   {

      ::user::impact::handle(ptopic, phandlercontext);
   }


   //document *about_the_operating_system_impact::get_document() { return dynamic_cast<document *>(::user::impact::get_document()); }


   //void about_the_operating_system_impact::_001OnClip(::draw2d::graphics_pointer &pdraw2dgraphics) {}


   ::write_text::font * about_the_operating_system_impact::get_font(::simple_dialog_box_line * psimpledialogboxline)
   {

      auto & pwritetextfont = m_mapFontThomasBS_[psimpledialogboxline->m_esimpledialogstyle];

      if (pwritetextfont)
      {

         return pwritetextfont;

      }

      auto rectangleX = this->rectangle();

      if (rectangleX.is_empty())
      {

         return nullptr;

      }

      auto psystem = system();

      auto pnode = psystem->draw2d();

      auto pwritetext = pnode->write_text();

      //auto fontsizeHeading1 = ::write_text::font_size(psimpledialogboxline->m_dFontSizeEm * 36.0 * rectangleX.height() / 1'080, e_unit_pixel);

      auto dFontSizeEm = psimpledialogboxline->get_font_size_em();

      auto iFontWeight = psimpledialogboxline->get_font_weight();

      auto fontsize = ::write_text::font_size(dFontSizeEm * 36.0 * rectangleX.height() / 1'080, e_unit_pixel);

//      m_pfontThomasBSHeading1 =

      pwritetextfont = pwritetext->font(e_font_sans_ui, fontsize, iFontWeight);

      return pwritetextfont;

   }


   void about_the_operating_system_impact::_001OnDraw(::draw2d::graphics_pointer &pdraw2dgraphics)
   {

      auto rectangleX = this->rectangle();

      if (rectangleX.is_empty())
      {

         return;
      }

      //      if (pdraw2dgraphics->payload("set_transparent") == "set_transparent")
      //      {
      //
      //         information() << "set_transparent called";
      //
      //      }
      //      else
      //      {
      //
      //         information() << "set_transparent NOT called!!";
      //
      //      }

      ::f64_rectangle rectangleClipBox;

      // pdraw2dgraphics->reset_clip();

      // pdraw2dgraphics->get_clip_box(rectangleClipBox);

      auto matrix = pdraw2dgraphics->m_matrix;

      // auto origin = pdraw2dgraphics->origin();

      auto opacity = ::opacity(48);
      (void) opacity;

      pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);

      pdraw2dgraphics->fill_rectangle(rectangleX, argb(208, 0, 0, 0));

      ::color::color color_dk(dk_red());

#ifdef DEBUG_WORK

      ::i32_rectangle rectangleDryProWithLove_Work(5, 5, 1915, 1075);

      pdraw2dgraphics->fill_rectangle(rectangleDryProWithLove_Work, argb(255, 150, 200, 255));

#endif

      pdraw2dgraphics->set_solid_color(color_dk);


      // if (!m_pfontThomasBSHeading1)
      // {
      //
      //    auto psystem = system();
      //
      //    auto pnode = psystem->draw2d();
      //
      //    auto pwritetext = pnode->write_text();
      //
      //    auto fontsizeHeading1 = ::write_text::font_size(72.0 * rectangleX.height() / 1'080, e_unit_pixel);
      //
      //    m_pfontThomasBSHeading1 = pwritetext->font("Fira Code", fontsizeHeading1, 900);
      //
      // }
      //
      // if (!m_pfontThomasBS_)
      // {
      //
      //    auto psystem = system();
      //
      //    auto pnode = psystem->draw2d();
      //
      //    auto pwritetext = pnode->write_text();
      //
      //    auto fontsize = ::write_text::font_size(36.0 * rectangleX.height() / 1'080, e_unit_pixel);
      //
      //    m_pfontThomasBS_ = pwritetext->font("Fira Code", fontsize);
      //
      // }
      //
      // if (!m_pfontThomasBSDetail)
      // {
      //
      //    auto psystem = system();
      //
      //    auto pnode = psystem->draw2d();
      //
      //    auto pwritetext = pnode->write_text();
      //
      //    auto fontsizeHeading1 = ::write_text::font_size(24.0 * rectangleX.height() / 1'080, e_unit_pixel);
      //
      //    m_pfontThomasBSDetail = pwritetext->font("Fira Code", fontsizeHeading1, 200);
      //
      // }


      _synchronous_lock synchronouslockDocument(get_document()->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      auto stra = m_papp->get_operating_system_information_lines();

      ::f64 x = 0.;
      (void) x;

      ::f64 y = 0.;

      ::i32_point point;

      string strText;

      m_iSequence++;

      strText.formatf("psimpleapplication->m_pimpact->_001OnDraw(pdraw2dgraphics); %d", m_iSequence);

      auto size = pdraw2dgraphics->get_text_extent(strText);

      bool bFixedPosition = true;

      if (bFixedPosition)
      {

         point = {10, 10};
      }
      else
      {

         point.x = mathematics()->random(0, (::i32)(rectangleX.width() - size.cx - 128 - 11));
         point.y = mathematics()->random(0, (::i32)(rectangleX.height() - size.cy * 2));
      }

      if (::is_ok(m_pimageOperatingSystem))
      {

//         pdraw2dgraphicsImage->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);

         ::image::image_source imagesource(m_pimageOperatingSystem);

         ::image::image_drawing_options imagedrawingoptions(::i32_rectangle_dimension(point.x, point.y, m_pimageOperatingSystem->width(), m_pimageOperatingSystem->height()));

         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

         pdraw2dgraphics->draw(imagedrawing);


      }

      if (::is_ok(m_pimageOperatingSystemKernel))
      {
         ::image::image_source imagesource(m_pimageOperatingSystemKernel);
         ::image::image_drawing_options options(::i32_rectangle_dimension(point.x + 64, point.y + 139, 64, 64));
         ::image::image_drawing drawing(options, imagesource);
         pdraw2dgraphics->draw(drawing);
      }

      if (::is_ok(m_pimageOperatingAmbient))
      {

         //         pdraw2dgraphicsImage->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);

         ::image::image_source imagesource(m_pimageOperatingAmbient);

         ::image::image_drawing_options imagedrawingoptions(::i32_rectangle_dimension(point.x + 64, point.y + (::is_ok(m_pimageOperatingSystemKernel) ? 214 : 139), 64, 64));

         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);

         pdraw2dgraphics->draw(imagedrawing);


      }


      point.x += 128 + 11;
      ::color::color color;

      //::i32 iFont = -1024;

             pdraw2dgraphics->set_text_rendering_hint(write_text::e_rendering_anti_alias);
      //
             pdraw2dgraphics->set_alpha_mode(draw2d::e_alpha_mode_blend);


      for (auto &strItem: stra)
      {

         auto psimpledialogboxline = create_newø < ::simple_dialog_box_line > ();

         psimpledialogboxline->_001Parse(strItem);

         auto pwritetextfont = get_font(psimpledialogboxline);

//         ::string strLine = strItem;


         // if (strLine.begins_eat("#"))
         // {
         //
         //    strLine.trim();
         //
         //    if (iFont != 1)
         //    {
         //
         //       iFont = 1;
         //
         //       pdraw2dgraphics->set(m_pfontThomasBSHeading1);
         //
         //       pdraw2dgraphics->set_text_rendering_hint(write_text::e_rendering_anti_alias);
         //
         //       pdraw2dgraphics->set_alpha_mode(draw2d::e_alpha_mode_blend);
         //       opacity = ::opacity(218);
         //       color = color::white;
         //
         //       color &= opacity;
         //
         //       pdraw2dgraphics->set_solid_color(color);
         //    }
         // }
         // else if (strLine.begins_eat("-#"))
         // {
         //
         //    strLine.trim();
         //
         //    if (iFont != -1)
         //    {
         //
         //       iFont = -1;
         //
         //       pdraw2dgraphics->set(m_pfontThomasBSDetail);
         //
         //       pdraw2dgraphics->set_text_rendering_hint(write_text::e_rendering_anti_alias);
         //
         //       pdraw2dgraphics->set_alpha_mode(draw2d::e_alpha_mode_blend);
         //       opacity = ::opacity(160);
         //       color = color::white;
         //
         //       color &= opacity;
         //
         //       pdraw2dgraphics->set_solid_color(color);
         //    }
         // }
         // else
         // {
         //    if (iFont != 10)
         //    {
         //
         //       iFont = 10;
         //       pdraw2dgraphics->set(m_pfontThomasBS_);
         //
         //       pdraw2dgraphics->set_text_rendering_hint(write_text::e_rendering_anti_alias);
         //
         //       pdraw2dgraphics->set_alpha_mode(draw2d::e_alpha_mode_blend);
         //       color = color::white;
         //       opacity = ::opacity(160);
         //       color &= opacity;
         //
         //       pdraw2dgraphics->set_solid_color(color);
         //    }
         // }

         pdraw2dgraphics->set(pwritetextfont);

         color = color::white;

         auto opacity = ::opacity(psimpledialogboxline->get_byte_text_color_strength());

         color &= opacity;

         pdraw2dgraphics->set_solid_color(color);

         if (psimpledialogboxline->m_str.has_character())
         {
         
            pdraw2dgraphics->text_out(point.x, point.y + y, psimpledialogboxline->m_str);

         }

         auto s = pdraw2dgraphics->get_text_extent(psimpledialogboxline->get_line_height_text());

         y += s.cy;

      }

      pdraw2dgraphics->set_smooth_mode(::draw2d::e_smooth_mode_none);

   }


   void about_the_operating_system_impact::on_layout(::draw2d::graphics_pointer &pdraw2dgraphics)
   {

      auto rectangleX = this->rectangle();

      if (rectangleX.is_empty())
      {

         return;
      }

      ::user::impact::on_layout(pdraw2dgraphics);

      setup_default_client_area_user_item();
   }


   bool about_the_operating_system_impact::on_click(::item *pitem, ::user::mouse *pmouse)
   {

      //if (::is_set(pitem))
      //{

      //   if (pitem->m_item.m_eelement == ::e_element_client)
      //   {

      //      print_line("on_click : e_element_client");

      //      ::file::file_dialog_filter filter;

      //      filter.add({"application.txt", "application.txt"});

      //      pick_single_file_to_open(filter,
      //                               [this](::file::file_dialog *pdialog)
      //                               {
      //                                  try
      //                                  {

      //                                     if (pdialog->m_patha.has_element())
      //                                     {

      //                                        auto memory = file()->as_memory(pdialog->m_patha.first());

      //                                        auto size = memory.size();

      //                                        informationf("got file with %d bytes", size);

      //                                        file()->put_memory(m_papp->m_pathApplicationText, memory);
      //                                     }
      //                                  }
      //                                  catch (...)
      //                                  {

      //                                     auto pmessageboxpayload = message_box("No file loaded...");

      //                                     post(pmessageboxpayload);
      //                                  }
      //                               });

      //      return true;
      //   }
      //}

      return ::user::impact::on_click(pitem, pmouse);
   }


} // namespace app_simple_application
