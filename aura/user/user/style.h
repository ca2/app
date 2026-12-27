#pragma once


#include "acme/user/user/_style.h"
#include "aura/user/user/style_base.h"


namespace user
{


   class CLASS_DECL_AURA style :
      virtual public style_base
   {
   public:


      ::collection::index                          m_iUpdate;
      ::pointer<::factory::factory>                m_pfactory;
      map_base < ::user::enum_control_type, ::pointer<control_style >>m_controlstyle;
      //::pointer<::user::plain_edit_style>   m_pplaineditstyel;

      ::write_text::font_pointer                   m_pwritetextfontUserStyle;
      ::write_text::font_pointer                   m_pfontMenu;
      ::write_text::font_pointer                   m_pfontButton;
      ::write_text::font_pointer                   m_pfontList;
      ::write_text::font_pointer                   m_pfontTree;
      ::write_text::font_pointer                   m_pfontStill;
      ::write_text::font_pointer                   m_pfontEdit;
      ::write_text::font_pointer                   m_pfontCombo;
      ::write_text::font_pointer                   m_pfontTab;
      enum_translucency                            m_etranslucency;
      enum_translucency                            m_etranslucencyButton;
      //::color::color                             m_colorBackground;
      //::color::color                             m_colorText;
      //::pointer<color_map>                       m_mapColor;
      //::pointer<font_map>                        m_mapFont;
      //::pointer<translucency_map>                m_mapTranslucency;
      //::pointer<flag_map>                        m_mapFlag;
      //::pointer<rect_map>                        m_mapRect;
      //::pointer<::user::i32_map>                 m_mapInt;
      //::pointer<::user::f64_map>                 m_mapDouble;

      ::pointer<::user::style>                     m_puserstyleComposite;
      ::pointer < ::draw2d::stock_icon >           m_pstockicon;
      //::pointer<::aura::node>                    m_pnode;

      ::draw2d::graphics *                         m_pgraphics;

      ::draw2d::pen_pointer                        m_ppenFocusRect;
      ::draw2d::pen_pointer                        m_ppenFocusRect0;
      ::draw2d::pen_pointer                        m_ppenFocusRect1;
      ::draw2d::pen_pointer                        m_ppenFocusRect2;
      ::draw2d::pen_pointer                        m_ppenFocusRect3;
      ::draw2d::pen_pointer                        m_ppenFocusRect4;
      ::draw2d::pen_pointer                        m_ppenFocusRect5;
      ::draw2d::pen_pointer                        m_ppenFocusRect6;
      ::draw2d::pen_pointer                        m_ppenFocusRect7;
      ::draw2d::pen_pointer                        m_ppenFocusRect8;
      ::draw2d::pen_pointer                        m_ppenFocusRect9;



      style();
      //style(::particle * pparticle);
      ~style() override;


      //inline auto node() const { return m_pnode; }


      void initialize(::particle * pparticle) override;

      void destroy() override;

      void default_style_construct();

      //virtual ::pointer<::user::menu_interaction>create_menu_button(::user::style_pointer & pstyle, ::menu::item * pitem) override;
      //virtual bool prepare_menu(::draw2d::graphics_pointer& pdraw2dgraphics, ::menu::item * pitem) override;
      //virtual bool prepare_menu_button(::draw2d::graphics_pointer& pdraw2dgraphics, ::menu::item * pitem) override;

      virtual bool _001DrawCheckBox(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::check_box * pcheckbox);

      void handle(::topic * ptopic, ::handler_context * phandlercontext) override;

      void increment_update_sequence() override;

      virtual void initialize_style();

      //virtual ::user::plain_edit_internal * get_plain_edit_internal();

      virtual ::color::color get_style_moveable_border_color(enum_style estyle);

      template < typename CONTROL_STYLE >
      void get(::pointer<CONTROL_STYLE>& pcontrolstyleImpl, ::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * pinteraction);

      virtual bool _001OnDrawMainFrameBackground(::draw2d::graphics_pointer & pdraw2dgraphics,::user::interaction * pinteraction) override;

      virtual bool draw_check(::user::interaction * pinteraction, ::enum_check echeck, const ::i32_rectangle & rectangle, ::draw2d::graphics_pointer & pdraw2dgraphics) override;

      virtual bool draw_item(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::interaction * pinteraction, ::user::item & useritem, const ::user::e_state & estate);

      ::i32_rectangle simple_ui_focus_rect_extra_margin(::user::interaction * pinteraction) override;
      bool simple_ui_draw_focus_rect(::user::interaction * pinteraction,::draw2d::graphics_pointer & pdraw2dgraphics) override;
      bool simple_ui_draw_border(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics) override;

      //virtual bool on_ui_event(enum_happening ehappening, e_object eobject, ::user::interaction * pinteraction) override;

      //virtual bool _001OnDrawMen::u32eraction(::draw2d::graphics_pointer & pdraw2dgraphics, menu_interaction * pbutton) override;

      //virtual bool _001OnTabLayout(::draw2d::graphics_pointer& pdraw2dgraphics, ::user::tab * ptab) override;

      //virtual bool _001TabOnDrawSchema01(::draw2d::graphics_pointer & pdraw2dgraphics, tab * ptab) override;

      //virtual void _001OnTabPaneDrawTitle(::user::tab_pane & pane, ::user::tab * ptab, ::draw2d::graphics_pointer & pdraw2dgraphics, const ::i32_rectangle & rectangle, ::draw2d::brush_pointer & pbrushText) override;


      //      virtual bool _001GetMainFrameTranslucency(::user::enum_translucency & etranslucency) override;

      //virtual bool _001DrawCheckBox(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::check_box * pcheckbox) override;

      virtual bool _001DrawToolbarItem(::draw2d::graphics_pointer & pdraw2dgraphics, ::collection::index iItem, ::user::toolbar * ptoolbar) override;

      virtual bool _001DrawSimpleScrollBar(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::scroll_bar * pbar) override;

      virtual bool _001DrawScrollBar(::draw2d::graphics_pointer & pdraw2dgraphics, ::user::scroll_bar * pbar) override;


      // these are utility functions
      // the utility functions should be based on this class functions
      // specially the style_base pure function overrides
      // that way, if some styled class overriding any style_base pure function
      // will affect the return of the utility function.
      // so, it should be very avoided using the m_pstylebase compositor
      // to implement the utility functions
      //virtual bool _001GetMainFrameTranslucency(::user::enum_translucency & etranslucency);

      //virtual bool select_text_color(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics, e_color ecolor = color_text);
      //virtual bool select_solid_brush(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics, e_color ecolor);
      //virtual bool set(::user::interaction * pinteraction, ::draw2d::graphics_pointer & pdraw2dgraphics, e_font efont = font_default);



      //virtual bool select_text_color(::user::interaction * pinteraction, e_color ecolor = color_text);
      //virtual bool select_solid_brush(::user::interaction * pinteraction, e_color ecolor);
      //virtual bool set(::user::interaction * pinteraction, e_font efont = font_default);


      //virtual ::color::color           _001GetColor(e_color ecolor, ::color::color crDefault = 0);
      //virtual ::write_text::font_pointer  _001GetFont(e_font efont, ::write_text::font * pwritetextfont = nullptr);
      //virtual enum_translucency     _001GetTranslucency(const ::e_element & eelement = e_element_none, enum_translucency etranslucencyDefault = e_translucency_undefined);
      //virtual bool               _001GetFlag(::user::enum_flag eflag, bool bDefault = false);
      //virtual ::i32_rectangle             _001GetRect(::user::e_rect erect, ::i32_rectangle rectangleDefault = nullptr);
      //virtual ::i32                _001GetInt(::user::e_int eint, ::i32 iDefault = 0);
      //virtual ::f64             _001GetDouble(::user::e_f64 ef64, ::f64 dDefault = 0.0);


      //virtual bool _001IsBackgroundBypass(const ::e_element & eelement = e_element_none);
      //virtual bool _001IsTransparent(const ::e_element & eelement = e_element_none);
      //virtual bool _001IsTranslucent(const ::e_element & eelement = e_element_none);
      //virtual bool _001HasTranslucency(const ::e_element & eelement = e_element_none);


      ::color::color get_color(::user::interaction* pinteraction, const ::e_element & eelement, const ::user::e_state & estate = ::user::e_state_none) override;
      bool get_int(::user::interaction* pinteraction, ::i32 & i, ::user::enum_int eint, const ::user::e_state & estate = ::user::e_state_none) override;
      bool get_f64(::user::interaction* pinteraction, ::f64 & d, ::user::enum_f64 eint, const ::user::e_state & estate = ::user::e_state_none) override;
      ::write_text::font_pointer get_font(::user::interaction* pinteraction, const ::e_element & eelement, const ::user::e_state & estate = ::user::e_state_none) override;
      //bool get_font(::write_text::font_pointer & sp, e_font efont, style_context * pcontext) override;
      //virtual bool get_translucency(enum_translucency & etranslucency, enum_element matter, style_context * pcontext) override;
      //virtual bool get_flag(bool & bSet, enum_flag eflag, style_context * pcontext) override;
      //virtual bool get_rect(style_rect & rectangle, e_rect erect, style_context * pcontext) override;
      //virtual bool get_int(::i32 & i, e_int eint, style_context * pcontext) override;
      //virtual bool get_f64(::f64 & d, e_f64 ef64, style_context * pcontext) override;


      virtual void select(::draw2d::graphics_pointer & pdraw2dgraphics);

      virtual enum_control_type get_control_type() const override;

      virtual ::draw2d::graphics * style_get_graphics();

      virtual style * userstyle();


   };




} // namespace user




