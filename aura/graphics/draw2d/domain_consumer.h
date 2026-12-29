//
//  domain_consumer.h
//  aura
//
//  Created by camilo on 2026-09-24 04:50 <3ThomasBorregaardSørense!! Mummi!! bilbo!!
//  Copyright © 2026 ca2 Software Development. All rights reserved.
//
#pragma once


#include "acme/graphics/draw2d/domain_consumer.h"


namespace draw2d
{


class CLASS_DECL_AURA domain_container :
   virtual public ::acme::draw2d::domain_container
{
public:
   
   
   domain_container();
   ~domain_container() override;
   
   virtual ::draw2d::domain * draw2d_domain();
   
   
};

   
   class CLASS_DECL_AURA domain_consumer :
      virtual public ::acme::draw2d::domain_consumer,
      virtual public ::draw2d::domain_container
   {
   public:
      
      
      //::pointer < ::draw2d::domain >      m_pdraw2ddomain;
      
      
      domain_consumer();
      ~domain_consumer() override;
      
      
//      virtual void set_draw2d_domain(::draw2d::domain * pdraw2domain).
      
      
      ::draw2d::domain * draw2d_domain() override;


      virtual void post_loaded_image(const ::payload& payloadFile, const ::function <void(::image::load_image*)> functionLoaded);

      
   };


} // namespace draw2d




