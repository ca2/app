// Created by camilo on 2025-06-02 21:35 <3ThomasBorregaardSørensen!!
#include "platform.h"
#include "device.h"
#include "properties.h"
#include "apex/gpu/approach.h"
#include "aura/windowing/window.h"


namespace gpu
{


	//extern thread_local device* t_pgpudevice;


	//CLASS_DECL_BRED::gpu::device* thread_gpu_device()
	//{

	//	return t_pgpudevice;

	//}


	void properties_reference::_set_matrix4(const ::floating_matrix4 &matrix4)
   {

      ::cast<::gpu::approach> pgpuapproach = system()->platform_application()->get_gpu_approach();

		auto pacmeuserinteractionMain = system()->platform_application()->main_acme_user_interaction();

      ::cast < ::windowing::window > pwindow = pacmeuserinteractionMain->m_pacmewindowingwindow;
      
      ::cast<::gpu::device> pgpudevice = pgpuapproach->get_gpu_device(pwindow->draw2d_domain());

		pgpudevice->set_matrix4(m_blockWithSamplers.data(), matrix4);

	}
		
	
	void properties_reference::_set_sequence4(const ::floating_sequence4& sequence4)
	{

		*((::floating_sequence4 *)m_blockWithSamplers.data()) = sequence4;

	}


   void properties_reference::_set_sequence3(const ::floating_sequence3 &sequence3)
   {

      *((::floating_sequence3 *)m_blockWithSamplers.data()) = sequence3;

   }

   
   void properties_reference::_set_int(const ::i32& i)
	{

		*((::i32 *)m_blockWithSamplers.data()) = i;

	}


} // namespace gpu



