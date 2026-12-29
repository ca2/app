//
//  domain_consumer.cpp
//  aura
//
//  Created by camilo on 2026-09-24 04:55 <3ThomasBorregaardSørense!! Mummi!! bilbo!!
//  Copyright © 2026 ca2 Software Development. All rights reserved.
//
#include "platform.h"
#include "domain.h"
#include "domain_consumer.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/load_options.h"


namespace draw2d
{


   domain_container::domain_container()
   {

   }
   domain_container::~domain_container()
   {


   }

   ::draw2d::domain* domain_container::draw2d_domain()
   {

      throw ::interface_only();

      return nullptr;

   }


   domain_consumer::domain_consumer()
   {


   }


   domain_consumer::~domain_consumer()
   {


   }


   //   void domain_consumer::set_draw2d_domain(::draw2d::domain * pdraw2domain)
   //   {
   //
   //      m_pdraw2ddomain = pdraw2domain;
   //
   //   }


   ::draw2d::domain* domain_consumer::draw2d_domain()
   {

      ::cast < ::draw2d::domain > pdraw2ddomain = acme_draw2d_domain();

      return pdraw2ddomain;

   }


   void domain_consumer::post_loaded_image(const ::payload& payloadFile, const ::function <void(::image::load_image*)> functionLoaded)
   {


      auto pthis = ::as_pointer(this);

      auto pplatformapplication = platform_application();

      pplatformapplication->fork([pthis, payloadFile, functionLoaded]()
         {

            pthis->information() << "drawing3 image: loading matter://pat1.jpg";

            ::image::load_options loadoptions;
            loadoptions.draw2d_domain = pthis->draw2d_domain();
            loadoptions.functionaLoaded.add(functionLoaded);
            pthis->image()->get_image("matter://pat1.jpg", loadoptions);

         });


   }
   

} // namespace draw2d
