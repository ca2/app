#include "platform.h"
#include "immersion_layer.h"
#include "scene_base.h"
#include "skybox.h"
#include "engine_instance.h"
#include "bred/gpu/context.h"
#include "bred/gpu/device.h"
#include "bred/gpu/layer.h"
#include "bred/gpu/render_target.h"
#include "bred/gpu/renderer.h"
#include "bred/gpu/texture.h"
#include "bred/gpu/texture_site.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "aura/graphics/image/context.h"
#include "aura/platform/application.h"
#include <stb/stb_image.h>
#include <iostream>

#include "gpu/command_buffer.h"


namespace graphics3d
{


   skybox::skybox()
   {


   }


   // Destructor
   skybox::~skybox() 
   {


   }


   void skybox::initialize_sky_box(::graphics3d::graphics3d * pgraphics3d, ::gpu::context * pgpucontext, const ::scoped_string & scopedstrName)
   {

      //::graphics3d::scene_object::initialize_scene_object(pgraphics3d->m_);

      ::graphics3d::scene_object::initialize_scene_object(pgraphics3d);

      cube cube;

      cube.add(::file::path("matter://textures") / scopedstrName / "right.png");
      cube.add(::file::path("matter://textures") / scopedstrName / "left.png");
      cube.add(::file::path("matter://textures") / scopedstrName / "top.png");
      cube.add(::file::path("matter://textures") / scopedstrName / "bottom.png");
      cube.add(::file::path("matter://textures") / scopedstrName / "front.png");
      cube.add(::file::path("matter://textures") / scopedstrName / "back.png");

      m_cube = cube;

      //m_pgraphics3dengineinstance = pengine;


      //auto modeldataCube = ::graphics3d::shape_factory::create_cube(32.0f);

      ////constructø(m_pmodelCube);

      //auto pmodelCube = createø<::gpu::model_buffer>();

      //pmodelCube->initialize_model(pscene->m_pimmersionlayer->m_pgraphics3dengineinstance->
      //   gpu_context(), modeldataCube);

      ////m_pmodelCube = pmodelCube;

      //m_prenderable = pmodelCube;

      //m_prenderable->m_ecoordinatesystem = ::gpu::e_coordinate_system_opengl;

      //m_pmodelCube->initialize_model();
      
      //initialize(pengineinstance->gpu_context());
      
      SetupSkybox(pgpucontext);

   }

   
   // Setup the skybox (VAO, VBO, EBO, and cubemap textures)
   void skybox::SetupSkybox(::gpu::context * pgpucontext) 
   {
      //// Generate buffers
      //glGenVertexArrays(1, &skyboxVAO);
      //glGenBuffers(1, &skyboxVBO);

      //glBindVertexArray(skyboxVAO);

      //glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
      ////glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);

      //// Set the vertex attribute pointer for the graphics3d vertexes
      //glEnableVertexAttribArray(0);
      //glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(::f32), (void*)0);


      load_cube_map_pixmaps(pgpucontext);

      // Load cubemap textures
      load_cube_map_textures(pgpucontext);

      //glBindVertexArray(0);  // Unbind VAO
   }


   void skybox::load_cube_map_pixmaps(::gpu::context * pgpucontext)
   {

      m_sizeSquare.cx = 0;
      m_sizeSquare.cy = 0;

      for(auto & pcubeface : m_cube)
      {
         
         //         ::u8* data = stbi_load(facesCubemap[i].c_str(), &width, &height, &nrChannels, 0);
               //   auto mem = file()->as_memory();
         auto ppixmap = image()->path_pixmap(pcubeface->m_path.c_str());

         if (ppixmap.nok())
         {

            throw ::exception(error_wrong_state);

         }

         auto & pimage32Raw = ppixmap->m_pimage32Raw;
         (void) pimage32Raw;

         auto & pimage32 = ppixmap->m_pimage32;
         (void) pimage32;

         auto sizeSquare = ppixmap->size();
         //::u8* data = stbi_load_from_memory(
         //   (const stbi_uc*)mem.data(),
         //   mem.size(), &width, &height, &nrChannels, 0);
         if (sizeSquare.is_empty())
         {
            
            throw ::exception(error_wrong_state, "Each image in skybox should be non-empty");

         }
         else if (sizeSquare.cx != sizeSquare.cy)
         {

            throw ::exception(error_wrong_state, "All images in skybox should be a square");

         }

         if (m_sizeSquare.is_empty())
         {

            m_sizeSquare = sizeSquare;

         }
         else
         {

            if (m_sizeSquare != sizeSquare)
            {

               throw ::exception(error_wrong_state, "All images in skybox should be same size");

            }

         }

         pgpucontext->on_cube_map_face_pixmap(ppixmap);

         pcubeface->m_ppixmap = ppixmap;

      }

      m_sizeSquare = m_cube.first()->m_ppixmap->size();

   }


   // Load cubemap textures
   void skybox::load_cube_map_textures(::gpu::context * pgpucontext)
   {
      //glGenTextures(1, &cubemapTexture);
      //glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);

      //::i32 w = 0;
      //::i32 h = 0;
    
      //auto pimageCubeMap = image()->create_image({ m_sizeSquare.width() * 6, m_sizeSquare.height()});

      //pimageCubeMap->map();

      auto sizeItem = m_sizeSquare;

      //auto scanCubeMap = pimageCubeMap->m_iScan;

      ::i32_point point;

      ::pointer_array < ::pixmap > pixmapa;

      for(auto & pcubeface : m_cube)
      {

         auto ppixmap = pcubeface->m_ppixmap;

         pixmapa.add(ppixmap);

         //auto scan = pimage->m_iScan;

         //auto pimage32 = pimage->image32();

         //pimageCubeMap->image32()->copy(point, sizeItem, scanCubeMap, pimage32, scan);

         //point.x += m_sizeSquare.width();

      }

      defer_construct_newø(m_ptexturesite);

      defer_constructø(m_ptexturesite->m_pgputextureSite);

      ::gpu::texture_attributes textureattributes(sizeItem, 8, 4, 0, 0, ::gpu::e_texture_cube_map,  6);

      ::gpu::texture_flags textureflags;

      textureflags.m_bTransferTarget = true;

      ::gpu::texture_data texturedata(pixmapa);

      m_ptexturesite->gpu_texture()->create_texture(pgpucontext, textureattributes, textureflags, texturedata);

   }


   void skybox::bind(::gpu::command_buffer* pgpucommandbuffer)
   {

      m_prenderable->bind2(pgpucommandbuffer);

   }


   void skybox::draw(::gpu::command_buffer* pgpucommandbuffer)
   {

      m_prenderable->draw2(pgpucommandbuffer);

   }


   void skybox::unbind(::gpu::command_buffer* pgpucommandbuffer)
   {

      m_prenderable->unbind(pgpucommandbuffer);

   }


} // namespace graphics3d



