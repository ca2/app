// Created by camilo on 2022-05-08 20:20 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "acme/parallelization/mutex.h"
#include "acme/operating_system/windows/printf_format.h"
#include "call.h"
#include "type.h"
#include "factory.h"
#include "acme/exception/exit.h"
#include "acme/exception/interface_only.h"
#include "acme/filesystem/file/exception.h"
#include "acme/filesystem/file/memory_file.h"
#include "acme/handler/extended_topic.h"
#include "acme/handler/topic.h"
#include "acme/memory/memory_allocate.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/acme.h"
#include "acme/platform/application.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "acme/platform/reference_item_array.h"
#include "acme/platform/referencing_debugging.h"
#include "acme/platform/session.h"
#include "acme/platform/system.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/user.h"
//#include "acme/prototype/prototype/payload.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/windowing/windowing.h"
#include "acme/platform/simple_log.h"

#if defined(__BSD__) || defined(__APPLE__)
#include <stdio.h>
#endif


CLASS_DECL_ACME ::platform::tracer * platform_tracer();


particle::~particle()
{
   
   m_pparticleSynchronization.release();

}



particle& particle::operator = (const ::particle& particle)
{

   if (this != &particle)
   {

      signal_handler::base::operator=(particle);

      m_pcontext = particle.m_pcontext;
      m_pparticleSynchronization = particle.m_pparticleSynchronization;

   }

   return *this;

}


void particle::_initialize_particle(::particle* pparticle)
{

   m_pcontext = pparticle->m_pcontext;

}


void particle::_on_initialize_app_consumer()
{


}


void particle::initialize(::particle* pparticle)
{

   //if (::is_set(pparticle))
   //{

   //   if (pparticle->m_preferenceitema)
   //   {

   //      if (m_preferenceitema)
   //      {

   //         if (!m_preferenceitema->m_pparticleParent)
   //         {

   //            pparticle->m_preferenceitema->m_item2a.add_item(m_preferenceitema);

   //            m_preferenceitema->m_pparticleParent = pparticle;

   //            ::system()->m_preferencingdebugging->m_item2a.erase_last(m_preferenceitema);

   //         }


   //      }

   //   }

   //}

//#if REFERENCING_DEBUGGING
//
//   if (is_referencing_debugging_enabled())
//   {
//
//      m_preferenceitema->initialize_reference_item_array(::system()->m_preferencingdebugging);
//
//   }
//
//#endif

   if (!m_pcontext && ::is_set(pparticle))
   {

      m_pcontext = pparticle->m_pcontext;

   }

   if (m_pcontext && !has_initialized_flag())
   {

      set_initialized_flag();

      on_initialize_particle();

   }

}


::particle* particle::get_context_particle()
{

   return m_pcontext;

}


enum_trace_level particle::main_trace_level() const
{

   return ::system()->get_trace_level();

}


void particle::set_synchronization(::particle* pparticleSynchronization)
{

   __refdbg_add_referer

      m_pparticleSynchronization = pparticleSynchronization;

}


void particle::defer_create_synchronization()
{

   if (!m_pparticleSynchronization)
   {

      //#if REFERENCING_DEBUGGING
      //
      //      refdbg_top_track toptrack(this);
      //
      //#endif

      set_synchronization(create_newø< ::parallelization::mutex >());

   }

}





const_char_pointer __sz_defer_skip(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrSkip)
{

   auto len = scopedstrSkip.size();

   auto n = ansi_ncmp(scopedstr.begin(), scopedstrSkip.begin(), len);

   if (n)
   {

      return scopedstr.begin();

   }

   return scopedstr.begin() + len;

}


const_char_pointer particle::topic_text() const
{

   return __sz_defer_skip(typeid(*this).name(), "class ");

}


//string matter::class_title() const
//{
//
//   auto strTypeName =  ::platform::type(this).name();
//
//   auto findLastColonColon = strTypeName.rear_find("::");
//
//   if(findLastColonColon < 0)
//   {
//
//      return strTypeName;
//
//   }
//
//   return strTypeName.substr(findLastColonColon + 2);
//
//}


//const_char_pointer particle::raw_class_title() const
//{
//
//   auto pszName =  typeid(*this).name();
//
//   auto pszLastColon = strrchr(scopedstrName, ':');
//
//   if(!pszLastColon)
//   {
//
//      return pszName;
//
//   }
//
//   return pszLastColon + 1;
//
//}


::platform::platform* particle::platform()
{

   return ::platform::get();
   //return ::is_set(m_papplication) ? m_papplication : _platform();

}


// class ::platform::platform * particle::_platform() const
// {
//
//    return ::system();
//
// }


//void particle::destroy()
//{
//
//
//}






//void particle::initialize(::particle * pparticle)
//{
//
//   ///initialize_matter(pparticle);
//
//   on_initialize_particle();
//
//}


void particle::on_initialize_particle()
{



}

//void particle::initialize_matter(::matter * pmatter)
//{
//
//   //return ::success;
//
//}


//void particle::run()
//{
//
//
//}


::topic_pointer create_topic(::particle* pparticleCall, const ::atom& atom);


::topic_pointer particle::create_topic(const ::atom& atom)
{

   return ::transfer(::create_topic(this, atom));

}


::extended_topic_pointer create_extended_topic(::particle* pparticleCall, const ::atom& atom);


::extended_topic_pointer particle::create_extended_topic(const ::atom& atom)
{

   return ::transfer(::create_extended_topic(this, atom));

}



::platform::application* particle::application() const
{

   return platform_application();

}


//::aura::application * particle::auraapplication() const
//{
//
//   return m_papplication && m_papplication->m_papplication ? m_papplication->m_papplication : nullptr;
//
//}


::platform::session* particle::session() const
{

   return m_pcontext ? m_pcontext->m_pplatformsession : nullptr;

}


::file_system* particle::file_system() const
{

   return m_pcontext->file_system();

}


::path_system* particle::path_system() const
{

   return m_pcontext->path_system();

}


::directory_system* particle::directory_system() const
{

   return m_pcontext->directory_system();

}


::platform::node* particle::node() const
{

   return m_pcontext->node();

}


::mathematics::mathematics* particle::mathematics() const
{

   auto psystem = system();

   return ::is_set(psystem) ? psystem->mathematics() : nullptr;

}


::prototype::prototype* particle::prototype() const
{

   auto psystem = system();

   return ::is_set(psystem) ? psystem->prototype() : nullptr;

}


::image::image_context* particle::image() const
{

   return m_pcontext ? m_pcontext->image() : nullptr;

}



class ::image::imaging* particle::imaging() const
{

   auto psystem = system();

   return ::is_set(psystem) ? psystem->imaging() : nullptr;

}



class ::draw2d::draw2d* particle::draw2d() const
{

   auto psystem = system();

   return ::is_set(psystem) ? psystem->draw2d() : nullptr;

}


class ::write_text::write_text* particle::write_text() const
{

   auto psystem = system();

   return ::is_set(psystem) ? psystem->write_text() : nullptr;

}


class ::user::user* particle::user() const
{

   auto psession = session();

   return ::is_set(psession) ? psession->user() : nullptr;

}


// ::platform::system * particle::system() const
// {
//
//    return ::is_set(m_papplication) ? m_papplication->system() : ::system();
//
// }


// ::platform::context* particle::handler_context() const
// {
//
//    return m_papplication;
//
// }


// ::platform::context* particle::apexcontext() const
// {
//
//    return m_papplication ? m_papplication : nullptr;
//
// }
//

// ::aura::context* particle::auracontext() const
// {
//
//    return m_papplication ? m_papplication->m_pauracontext : nullptr;
//
// }
//

//::platform::platform * particle::platform() const
//{
//
//   return m_papplication->platform();
//
//}


::datetime::datetime* particle::datetime() const
{

   return system()->datetime();

}



::internet::internet* particle::internet() const
{

   return system()->internet();

}


::url::url_context* particle::url() const
{

   return system()->url();

}


//::os_context * particle::os_context() const
//{
//
//   return m_papplication->os_context();
//
//}


::nano::nano* particle::nano() const
{

   return system()->nano();

}

::crypto::crypto* particle::crypto() const
{

   return system()->crypto();

}

//
// ::apex::application * particle::apexapplication() const
// {
//
//    auto papplication = application();
//
//    return ::is_set(papplication) ? papplication : nullptr;
//
// }


::platform::application* particle::platform_application() const
{

   auto pplatformcontext = m_pcontext;

   if (::is_null(pplatformcontext))
   {

      return nullptr;

   }

   auto pplatformapplication = pplatformcontext->m_pplatformapplication;

   if (::is_null(pplatformapplication))
   {

      return nullptr;

   }

   return pplatformapplication;

}


::directory_context* particle::directory() const
{

   return m_pcontext->directory();

}


// ::directory_system * particle::directory_system() const
// {
//
//    return system()->directory_system();
//
// }
//

::file_context* particle::file() const
{

   return m_pcontext->file();

}

//
// ::file_system * particle::file_system() const
// {
//
//    return system()->file_system();
//
// }



::file::watcher* particle::file_watcher() const
{

   return system()->file_watcher();

}



::pointer < ::file::item > particle::file_item(const ::file::path & path)
{

   return this->path_system()->file_item(path);

}


::platform::http* particle::http() const
{

   return m_pcontext->http();

}


networking::networking* particle::networking() const
{

   return system()->networking();

}



::factory::factory_pointer& particle::factory() const
{

   return platform()->factory();

}


::factory::factory_pointer& particle::factory(const ::scoped_string& scopedstrLibrary) const
{

   return platform()->factory(scopedstrLibrary);

}


::factory::factory* particle::component_factory(const ::scoped_string& scopedstrComponent) const
{

   return platform()->component_factory(scopedstrComponent);

}


::factory::factory_pointer& particle::factory(const ::scoped_string& scopedstrComponent, const ::scoped_string& scopedstrImplementation) const
{

   //informationf("particle::factory(\"%s\", \"%s\");\n", strComponent.c_str(), strImplementation.c_str());

   return platform()->factory(scopedstrComponent, scopedstrImplementation);

}






void particle::operator()(::topic* ptopic, ::handler_context* phandlercontext)
{

   handle(ptopic, phandlercontext);

}


//void particle::operator()(::sequencer & sequencer)
//{
//
//   run();
//
//   complete_step(sequencer);
//
//}


//void particle::operator()(::sequence * psequence)
//{
//
//   run();
//
//   aggregate(psequence);
//
//}


//::sequencer particle::get_current_sequencer()
//{
//
//   return nullptr;
//
//}


//void particle::set_current_sequencer(const ::sequencer & sequencer)
//{
//
//
//}
//
//
//void particle::aggregate(::sequencer & sequencer)
//{
//
//   set_current_sequencer(sequencer);
//
//   run();
//
//   complete_step(sequencer);
//
//}


void particle::handle(::topic* ptopic, ::handler_context* phandlercontext)
{


}


//void particle::send_call(const::call call)
//{
//
//   handle(&call);
//
//}


void particle::handle(const ::call& call)
{


}



//void particle::aggregate(::sequence * psequence)
//{
//
//}


void particle::call_handle(::topic* ptopic, ::handler_context* phandlercontext)
{

   handle(ptopic, phandlercontext);

}





void particle::call_handle_message(::message::message* pmessage)
{

   handle_message(pmessage);

}


void particle::call_handle_item(::item* pitem)
{

   handle_item(pitem);

}


void particle::install_message_routing(::channel* pchannel)
{


}


bool particle::_is_ok() const
{

   return has_ok_flag();

}


bool particle::should_run() const
{

   return !has_finishing_flag();

}


void particle::on_notify(::particle* pparticle, enum_id eid)
{


}


bool particle::on_command_final(const ::atom& atom, ::user::activation_token* puseractivationtoken)
{

   return false;

}


bool particle::check_pipe_node_client_executable_paths(const file::path& pathNode, const file::path& pathClient)
{

   return pathNode == pathClient;

}


void particle::delete_this()
{

   // if (!has_flag(e_flag_destroyed))
   // {
   //
   //    destroy();
   //
   // }
   //
   if (!(m_eflagElement & e_flag_statically_allocated))
   {

      //__delete(this, m_pAllocation);

      //delete m_pAllocation;

      delete this;

   }

}



//void particle::on_sequence()
//{
//
//
//}


::payload particle::get_result_payload()
{

   return {};

}


void particle::print_line(const ::scoped_string& scopedstr) const
{

   ::string strLine(scopedstr);

   strLine += "\n";

   printf("%s", strLine.c_str());

   fflush(stdout);

}


void particle::print_out(const ::scoped_string& scopedstr) const
{

   fwrite(scopedstr.begin(), 1, scopedstr.size(), stdout);

   fflush(stdout);

}


//void printf_line(const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   ::string strLine(scopedstrFormat);
//
//   strLine += "\n";
//
//   vprintf(strLine.c_str(), arguments);
//
//   va_end(arguments);
//
//   fflush(stdout);
//
//}


void particle::printf_line(const_char_pointer pszFormat, ...) const
{

   if (has_flag(e_flag_no_stdout))
   {

      return;

   }

   va_list arguments;

   va_start(arguments, pszFormat);

   ::string strLine(pszFormat);

   strLine += "\n";

   vprintf(CA2_PRINTF_FORMAT(strLine.c_str()), arguments);

   va_end(arguments);

   fflush(stdout);

}


void particle::printf_out(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   vprintf(CA2_PRINTF_FORMAT(pszFormat), arguments);

   va_end(arguments);

   fflush(stdout);

}


void particle::err_line(const ::scoped_string& scopedstr) const
{

   ::string strLine(scopedstr);

   strLine += "\n";

   fprintf(stderr, "\x1b[31m%s\x1b[39m", strLine.c_str());

   fflush(stderr);

}


void particle::err_out(const ::scoped_string& scopedstr) const
{

   ::string strLine(scopedstr);

   printf("%s", strLine.c_str());

   fflush(stdout);

}


void particle::errf_line(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   ::string strLine(pszFormat);

   strLine += "\n";

   vfprintf(stderr, CA2_PRINTF_FORMAT(strLine.c_str()), arguments);

   va_end(arguments);

   fflush(stderr);

}


void particle::errf_out(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   vfprintf(stderr, CA2_PRINTF_FORMAT(pszFormat), arguments);

   va_end(arguments);

   fflush(stderr);

}


enum_trace_category particle::trace_category() const
{

   return e_trace_category_general;

}


enum_trace_category particle::trace_category(const ::particle* pparticle) const
{

   return pparticle->trace_category();

}



//void particle::trace_arguments(enum_trace_level etracelevel, enum_trace_category etracecategory, const_char_pointer pszFormat, va_list & arguments)
//{
//
//
//   get_tracer()(m_papplication, etracelevel, etracecategory).format_output_arguments(scopedstrFormat, arguments);
//
//}


//void particle::trace_log_information_arguments(enum_trace_category etracecategory, const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_information, etracecategory).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_warning_arguments(enum_trace_category etracecategory, const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_warning, etracecategory).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_error_arguments(enum_trace_category etracecategory, const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_error, etracecategory).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_fatal_arguments(enum_trace_category etracecategory, const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_fatal, etracecategory).format_output_arguments(scopedstrFormat, arguments);
//
//}
//void particle::trace_arguments(enum_trace_level etracelevel, const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, etracelevel, trace_category()).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_information_arguments(const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_information, trace_category()).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_warning_arguments(const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_warning, trace_category()).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_error_arguments(const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_error, trace_category()).format_output_arguments(scopedstrFormat, arguments);
//
//}
//
//
//void particle::trace_log_fatal_arguments(const_char_pointer pszFormat, va_list & arguments)
//{
//
//   get_tracer()(m_papplication, e_trace_level_fatal, trace_category()).format_output_arguments(scopedstrFormat, arguments);
//
//}


//void particle::trace(enum_trace_level etracelevel, enum_trace_category etracecategory, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(etracelevel, etracecategory, pszFormat, arguments);
//
//   va_end(arguments);
//
//}
//
//
//void particle::trace_log_information(enum_trace_category etracecategory, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(e_trace_level_information, etracecategory, pszFormat, arguments);
//
//   va_end(arguments);
//
//}
//
//
//void particle::trace_log_warning(enum_trace_category etracecategory, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(e_trace_level_warning, etracecategory, pszFormat, arguments);
//
//   va_end(arguments);
//
//}
//
//
//void particle::trace_log_error(enum_trace_category etracecategory, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(e_trace_level_error, etracecategory, pszFormat, arguments);
//
//   va_end(arguments);
//
//}
//
//
//void particle::trace_log_fatal(enum_trace_category etracecategory, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(e_trace_level_fatal, etracecategory, pszFormat, arguments);
//
//   va_end(arguments);
//
//}


void particle::trace(enum_trace_level etracelevel, const ::scoped_string& scopedstr) const
{

   auto statement = ::transfer(log_statement());

   statement(etracelevel)(trace_category());

   statement << scopedstr;

}


void particle::debug(const scoped_string& scopedstr) const
{

   trace(e_trace_level_debug, scopedstr);

}


void particle::information(const scoped_string& scopedstr) const
{

   trace(e_trace_level_information, scopedstr);

}


void particle::warning(const scoped_string& scopedstr) const
{

   trace(e_trace_level_warning, scopedstr);

}


void particle::error(const scoped_string& scopedstr) const
{

   trace(e_trace_level_error, scopedstr);

}


void particle::fatal(const scoped_string& scopedstr) const
{

   trace(e_trace_level_fatal, scopedstr);

}


::platform::tracer * particle::tracer() const
{

   auto ptask = get_task();

   if (::is_null(ptask))
   {

      auto pplatformtracer= ::platform_tracer();

      return pplatformtracer;

   }

   return ptask;

}


::trace_statement particle::trace_statement() const
{

   auto ptracer = this->tracer();

   __check_refdbg

   auto statement = ::transfer(::trace_statement(ptracer));

   trace_statement_prefix(statement);

   return ::transfer(statement);

}


::trace_statement& particle::trace_statement_prefix(::trace_statement& statement) const
{

   return statement;

}


::trace_statement particle::log_statement() const
{

   return ::transfer(trace_statement()((::particle*)this));

}


::trace_statement particle::debug() const
{

   return ::transfer(trace_statement()(e_trace_level_debug));

}


::trace_statement particle::information() const
{

   return ::transfer(trace_statement()(e_trace_level_information));

}


::trace_statement particle::warning() const
{

   return ::transfer(trace_statement()(e_trace_level_warning));

}


::trace_statement particle::error() const
{

   return ::transfer(trace_statement()(e_trace_level_error));

}


::trace_statement particle::fatal() const
{

   return ::transfer(trace_statement()(e_trace_level_fatal));

}


void particle::formatf_trace(enum_trace_level etracelevel, const_char_pointer pszFormat, va_list& arguments) const
{

   auto statement = ::transfer(log_statement());

   statement(etracelevel)(trace_category());

   statement.formatf_output_arguments(pszFormat, arguments);

}


void particle::tracef(enum_trace_level etracelevel, const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   {

      auto statement = ::transfer(log_statement());

      statement(etracelevel)(trace_category());

      statement.formatf_output_arguments(pszFormat, arguments);

   }

   va_end(arguments);

}


void particle::debugf(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   formatf_trace(e_trace_level_debug, pszFormat, arguments);

   va_end(arguments);

}


void particle::informationf(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   formatf_trace(e_trace_level_information, pszFormat, arguments);

   va_end(arguments);

}


void particle::warningf(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   formatf_trace(e_trace_level_warning, pszFormat, arguments);

   va_end(arguments);

}


void particle::errorf(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   formatf_trace(e_trace_level_error, pszFormat, arguments);

   va_end(arguments);

}


void particle::fatalf(const_char_pointer pszFormat, ...) const
{

   va_list arguments;

   va_start(arguments, pszFormat);

   formatf_trace(e_trace_level_fatal, pszFormat, arguments);

   va_end(arguments);

}




//trace_statement particle::trace(enum_trace_level etracelevel)
//{ 
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, etracelevel, trace_category()); 
//
//   return tracer;
//
//}


//trace_statement particle::trace_log_information()
//{
//   
//   auto & tracer = get_tracer();
//
//   tracer(m_papplication, e_trace_level_information, trace_category());
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_warning()
//{ 
//   
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_warning, trace_category()); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_error()
//{ 
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_error, trace_category()); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_fatal()
//{ 
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_fatal, trace_category()); 
//
//   return tracer;
//
//}


//trace_statement particle::trace(enum_trace_level etracelevel, enum_trace_category etracecategory)
//{
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, etracelevel, etracecategory); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_information(enum_trace_category etracecategory)
//{
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_information, etracecategory); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_warning(enum_trace_category etracecategory)
//{
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_warning, etracecategory); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_error(enum_trace_category etracecategory)
//{
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_error, etracecategory); 
//
//   return tracer;
//
//}
//
//
//trace_statement particle::trace_log_fatal(enum_trace_category etracecategory)
//{
//
//   auto & tracer = get_tracer();
//   
//   tracer(m_papplication, e_trace_level_fatal, etracecategory); 
//
//   return tracer;
//
//}
//
//
//void particle::trace(enum_trace_level etracelevel, const_char_pointer pszFormat, ...)
//{
//
//   va_list arguments;
//
//   va_start(arguments, pszFormat);
//
//   trace_arguments(etracelevel, trace_category(), pszFormat, arguments);
//
//   va_end(arguments);
//
//}
//
//
//





//particle::particle(const_char_pointer pszName)
//{
//
//   m_bOwner = true;
//
//#ifdef WINDOWS
//
//   m_hsync = nullptr;
//
//#endif
//
//   if (pszName == nullptr)
//   {
//
//      m_pszName = nullptr;
//
//   }
//   else
//   {
//
//      m_pszName = strdup(pszName);
//
//   }
//
//}


//#ifdef WINDOWS
//
//
//particle::particle(hsynchronization hsyncobject, const_char_pointer pszName) :
//   m_hsync(hsyncobject)
//{
//
//   m_bOwner = false;
//
//   if (pszName == nullptr)
//   {
//
//      m_pszName = nullptr;
//
//   }
//   else
//   {
//
//      m_pszName = strdup(pszName);
//
//   }
//
//}
//
//
//#endif


//particle::~particle()
//{
//
//#ifdef WINDOWS
//
//   if (m_bOwner && m_hsync != nullptr)
//   {
//
//      ::CloseHandle((HANDLE) m_hsync);
//
//      m_hsync = nullptr;
//
//   }
//
//#endif
//
//   //if (m_pszName != nullptr)
//   //{
//
//   //   ::free(m_pszName);
//
//   //}
//
//}



//void particle::assert_ok() const
//{
//
//   matter::assert_ok();
//
//}


//void particle::dump(dump_context & dumpcontext) const
//{
//
//#ifdef WINDOWS
//   dumpcontext << "Object ";
//   dumpcontext << m_hsync;
//#endif
//
//   dumpcontext << " named " << m_pszName << "\n";
//
//   matter::dump(dumpcontext);
//
//}


//hsynchronization particle::hsynchronization() const
//{
//
//#ifdef WINDOWS
//
//   return m_hsync;
//
//#else
//
//   return (particle *) this;
//
//#endif
//
//}


//bool particle::unlock(::i32 /* lCount */, LPLONG /* pPrevCount=nullptr */)
//
//{
//
//   return true;
//
//}


//bool particle::unlock()
//{
//
//   return true;
//
//}





//particle_result particle::wait()
//{
//
//   return wait(time::infinite());
//
//}


//sync_callback::~sync_callback()
//{
//}



//
//particle_lock::~particle_lock()
//{
//
//
//}
//
//
//


void particle::set_finish()
{

   set_finishing_flag();

}


//::particle * particle::clone() const
//{
//
//   return nullptr;
//
//}



void particle::call_member(::i64 iId)
{

   //return ::success_none;

}



::lresult particle::call_message(const ::user::enum_message & emessage, ::wparam wparam, ::lparam lparam, ::particle * pparticle)
{
   
   return 0;
   
}


::lresult particle::call_id_topic(const ::enum_id & eid, ::wparam wparam, ::lparam lparam, ::particle * pparticle)
{
   
   auto ptopic = create_topic(eid);
   
   ptopic->m_wparam = wparam;
   
   ptopic->m_lparam = lparam;
   
   this->handle(ptopic, nullptr);
   
   return ptopic->m_lresult;
   
}


bool particle::is_branch_current() const
{

   return true;

}


::topic_pointer create_topic(::particle* pparticleCall, const ::atom& atom)
{

   auto ptopic = allocateø::topic(atom);

   ptopic->initialize(pparticleCall);

   return ::transfer(ptopic);

}


::extended_topic_pointer create_extended_topic(::particle* pparticleCall, const ::atom& atom)
{

   return ::transfer(pparticleCall->system()->create_extended_topic(atom));

}


CLASS_DECL_ACME lresult __call_message(::particle* pparticle, ::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam, ::particle* pparticleCall)
{

   if (::is_null(pparticleCall))
   {

      auto psystem = pparticle->system();

      auto ptopic = psystem->create_topic(eusermessage);

      if(wparam != 0 || lparam != 0)
      {

         ptopic->payload("wparam") = (::iptr) wparam;
         ptopic->payload("lparam") = (::iptr) lparam;

      }

      pparticle->handle(ptopic, nullptr);

      return ptopic->m_lresult;

   }
   else
   {

      auto pextendedtopic = create_extended_topic(pparticleCall, eusermessage);

      if(wparam != 0 || lparam != 0)
      {

         pextendedtopic->payload("wparam") = (::iptr) wparam;
         pextendedtopic->payload("lparam") = (::iptr) lparam;

      }

      pextendedtopic->m_pparticle = pparticleCall;

      pparticle->handle(pextendedtopic, nullptr);

      return pextendedtopic->m_lresult;

   }

}


//
//
//void handler::call(enum_message emessage, ::i64 iData, ::matter * pmatter)
//{
//
//   return __call(this, emessage, iData, pmatter);
//
//}
//
//
//void handler::call(enum_id eid, ::i64 iData, ::matter * pmatter)
//{
//
//   return __call(this, eid, iData, pmatter);
//
//}
//


lresult particle::message_call(::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
{

   return message_handler(eusermessage, wparam, lparam);

   //if (atom.m_etype == ::atom::e_type_message)
   //{

   //   return message_handler(eusermessage, wparam, lparam);

   //}
   //else
   //{

   //   auto ptopic = create_topic(atom);

   //   ptopic->payload("wparam") = (::i64) wparam.m_number;

   //   ptopic->payload("lparam") = (::i64) lparam.m_lparam;

   //   handle(ptopic, nullptr);

   //   return ptopic->payload("lresult").as_i64();

   //}

}


lresult particle::message_handler(::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
{

   return __call_message(this, eusermessage, wparam, lparam, nullptr);

}


//
//
//void particle::handle(::topic * ptopic, ::handler_context * phandlercontext)
//{
//
//
//}


void particle::handle_message(::message::message* pmessage)
{


}


void particle::handle_item(::item* pmessage)
{


}


bool particle::_handle_uri(const ::scoped_string& scopedstrUri)
{

   return false;

}


bool particle::_handle_call(::payload& payload, const ::scoped_string& scopedstrObject, const ::scoped_string& scopedstrMember, ::property_set& propertyset)
{

   return false;

}


//bool handler::_handle_call(::payload & payload, const ::scoped_string & scopedstrMember, ::property_set & propertyset)
//{
//
//   return false;
//
//}

//bool handler::handle_text_command(const ::scoped_string & scopedstrTextCommand)
//{
//
//   return false;
//
//}


//
//void handler::call(enum_id eid, ::i64 iData, ::matter * pmatter)
//{
//
//   return __call(this, eid, iData, pmatter);
//
//}


//bool handler::on_interprocess_handle(::interprocess::target * ptarget, const ::scoped_string & scopedstrUri)
//{
//
//   return handle_uri(blockUri);
//
//}


::payload particle::realize()
{

   //return ::success;
   return ::success;

}


//void particle::call_run()
//{
//
//   //::e_status estatus;
//
//   //try
//   //{
//
//   /*estatus =*/ run();
//
//   //}
//   //catch (...)
//   //{
//
//   //   estatus = ::error_exception;
//
//   //}
//
//   //return estatus;
//
//}


// ::particle_pointer particle::clone()
// {
//
//    throw interface_only();
//
//    return nullptr;
//
// }


::user::user* particle::user()
{

   auto papplication = application();

   if (::is_null(papplication))
   {

      throw ::exception(error_wrong_state);

      return nullptr;

   }

   auto puser = papplication->user();

   if (!puser)
   {

      return nullptr;

   }

   return puser;

}


// ::axis::user * particle::axisuser()
// {
//
//    return ::is_set(application()) ? application()->axisuser() : nullptr;
//
// }
//
//
// ::berg::user * particle::user()
// {
//
//    return ::is_set(application()) ? application()->user() : nullptr;
//
// }
//
//
// ::bred::user * particle::breduser()
// {
//
//    return ::is_set(application()) ? application()->breduser() : nullptr;
//
// }
//
//
// ::core::user * particle::coreuser()
// {
//
//    return ::is_set(application()) ? application()->coreuser() : nullptr;
//
// }


void particle::set_generic_object_name(const ::scoped_string& scopedstrName)
{

   //return ::success_none;

}


void particle::set_application_id(const ::scoped_string& scopedstrApplicationId)
{

   //return error_none;

}


void particle::set_library_name(const ::scoped_string& scopedstrLibraryName)
{

   //return error_none;

}


//::e_status particle::wait()
//{
//
//   return ::success;
//
//}
//
//
//::e_status particle::wait(const class time & timeWait)
//{
//
//   return ::success;
//
//}


//void particle::add_composite(::particle * pparticle)
//{
//
//   //throw ::not_implemented();
//
//   pelement->increment_reference_count();
//
//   //return ::success;
//
//   //return ::error_not_implemented;
//
//}
//
//
//void particle::add_reference(::particle * pparticle)
//{
//
//   //return ::success_none;
//
//}
//
//
//void particle::release_composite2(::particle * pparticle)
//{
//
//   //return ::success_none;
//
//}
//
//
//void particle::finalize_composite(::particle * pparticle)
//{
//
//   //return ::success_none;
//
//}
//
//
//void particle::release_reference(::particle * pparticle)
//{
//
//   //return ::success_none;
//
//}


::particle* particle::get_taskpool_container()
{

   return nullptr;

}


::task_pool* particle::taskpool()
{

   auto pcontainer = get_taskpool_container();

   if (pcontainer)
   {

      auto ptaskpool = pcontainer->taskpool();

      if (ptaskpool)
      {

         return ptaskpool;

      }

   }

   return nullptr;

}


bool particle::should_run_async() const
{

   return false;

}

::pointer<::user_interface::message_box> particle::message_box(const ::scoped_string &scopedstrMessage,
                                                            const ::scoped_string &scopedstrTitle,
                                                            const ::user::e_message_box &emessagebox,
                                                            const ::scoped_string &scopedstrDetails, 
                                                       const ::string_array_base * pstraIconUrl)
{

    auto pmessagebox = createø < ::user_interface::message_box >();

    pmessagebox->initialize_message_box(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails,
    *pstraIconUrl);

    return pmessagebox;
}


::pointer<::user_interface::message_box>
particle::message_box(const ::exception &exception, const ::scoped_string &scopedstrMessage,
                           const ::scoped_string &scopedstrTitle, const ::user::e_message_box &emessagebox,
                      const ::scoped_string &scopedstrDetails, const ::string_array_base *pstraIconUrl)
{

    auto pmessagebox = createø < ::user_interface::message_box >();

   if (::is_null(pstraIconUrl))
   {
      pmessagebox->initialize_message_box(exception, scopedstrMessage, scopedstrTitle, emessagebox,
      scopedstrDetails);
   }
   else
   {
      pmessagebox->initialize_message_box(exception, scopedstrMessage, scopedstrTitle, emessagebox,
      scopedstrDetails, *pstraIconUrl);
   }

    return pmessagebox;
}


//::pointer<::message_box_payload> particle::send_message_box(const ::scoped_string &scopedstrMessage,
//                                                            const ::scoped_string &scopedstrTitle,
//                                                            const ::user::e_message_box &emessagebox,
//                                                            const ::scoped_string &scopedstrDetails,
//                                                            const ::string_array_base *pstraIconUrl)
//{
//
//   auto pmessagebox = message_box(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, pstraIconUrl);
//
//   main_send(pmessagebox);
//
//   return pmessagebox;
//
//   //return m_papplication->send_message_box(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//   //return __initialize_new::message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//
//}
//
//
//::pointer<::message_box_payload>
//particle::send_message_box(const ::exception &exception, const ::scoped_string &scopedstrMessage,
//                           const ::scoped_string &scopedstrTitle, const ::user::e_message_box &emessagebox,
//                           const ::scoped_string &scopedstrDetails, const ::string_array_base *pstraIconUrl)
//{
//
//   auto pmessagebox = message_box(exception, scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, pstraIconUrl);
//
//   main_send(pmessagebox);
//
//   return pmessagebox;
//   //return m_papplication->send_message_box(exception,scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//   //return __initialize_new::message_box_payload(exception, scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, picon);
//
//}
//
//
//void particle::post_message_box(const ::scoped_string &scopedstrMessage,
//                                                            const ::scoped_string &scopedstrTitle,
//                                                            const ::user::e_message_box &emessagebox,
//                                const ::function < void(::message_box_payload *) > & functionOnResult, 
//                                                            const ::scoped_string &scopedstrDetails, const ::string_array_base *pstraIconUrl)
//{
//
//
//   auto pmessagebox = message_box(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails, pstraIconUrl);
//
//   pmessagebox->m_functionOnMessageBoxResult = functionOnResult;
//
//   post(pmessagebox);
//
//   //m_papplication->post_message_box(scopedstrMessage, scopedstrTitle,
//   //   emessagebox,
//   //    functionOnResult, scopedstrDetails, picon);
//   //// return __initialize_new::message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, scopedstrDetails,
//   //// picon);
//}
//

//void particle::post_message_box_payload(::message_box_payload * pmessageboxpayload)
//{
//
//   m_papplication->post_message_box_payload(pmessageboxpayload);
//
//}


::pointer < particle > particle::__call__create_by_type(const ::platform::type& type, ::factory::factory* pfactory)
{

   if (::is_null(pfactory))
   {

      pfactory = this->factory();

   }

   auto pfactoryitem = pfactory->_find_factory_item(type);

   if (!pfactoryitem)
   {
      throw ::exception(error_not_found, "No factory registered for " + type.text());
   }

   auto p = pfactoryitem->__call__create_particle();

   //if (!pparticleNew)
   //{

   //   return error_no_memory;

   //}



   //::pointer < TYPE > p = pparticleNew;

   //if (!p)
   //{

   //   throw_exception(error_wrong_type);

   //}

   p->set_flag(e_flag_factory);

   //auto estatus =

   p->initialize(this);

   //if (!estatus)
   //{

   //   return estatus;

   //}

   //return estatus;

   return p;

}


::pointer<::particle> particle::__call__create_by_custom_id(const ::type_custom_id& typecustomid, ::factory::factory* pfactory)
{

   if (::is_null(pfactory))
   {

      pfactory = this->factory();

   }

   auto pfactoryitem = pfactory->_find_factory_item_by_custom_id(typecustomid);

   auto p = pfactoryitem->__call__create_particle();

   p->set_flag(e_flag_factory);

   p->initialize(this);

   return p;

}


::pointer<::particle> particle::__call__create_by_ipair(const ::type_iptr_pair& ipair, ::factory::factory* pfactory)
{

   if (::is_null(pfactory))
   {

      pfactory = this->factory();

   }

   auto pfactoryitem = pfactory->_find_factory_item_by_ipair(ipair);

   auto p = pfactoryitem->__call__create_particle();

   p->set_flag(e_flag_factory);

   p->initialize(this);

   return p;

}


// ::pointer < ::particle > particle::__call__create_by_type_index(const ::std::type_index & typeindex, ::factory::factory* pfactory)
// {
//
//    if (::is_null(pfactory))
//    {
//
//       pfactory = this->factory();
//
//    }
//
//    auto pfactoryitem = pfactory->get_factory_item_by_type_index(typeindex);
//
//    auto p = pfactoryitem->__call__create_particle();
//
//    //if (!pparticleNew)
//    //{
//
//    //   return error_no_memory;
//
//    //}
//
//
//
//    //::pointer < TYPE > p = pparticleNew;
//
//    //if (!p)
//    //{
//
//    //   throw_exception(error_wrong_type);
//
//    //}
//
//    p->set_flag(e_flag_factory);
//
//    //auto estatus =
//
//    p->initialize(this);
//
//    //if (!estatus)
//    //{
//
//    //   return estatus;
//
//    //}
//
//    //return estatus;
//
//    return p;
//
// }



//::enum_type particle::get_payload_type() const
//{
//
//   return e_type_element;
//
//}


//void particle::exchange(stream& s)
//{
//
//}
//
//
//void particle::exchange(payload_stream& s)
//{
//
//}

//stream & particle::write(stream& s) const
//{
//
//   return s;
//
//}
//
//
//stream& particle::read(stream& s)
//{
//
//   return s;
//
//}



void* particle::new_object(const_char_pointer psz)
{

   throw interface_only();

   return nullptr;

}



CLASS_DECL_ACME::particle_pointer detach_pointer(::lparam& lparam)
{

   auto p = ::pointer_transfer((particle*)lparam.m_lparam);

   lparam.m_lparam = 0;

   return ::transfer(p);

}


const_char_pointer particle::debug_note() const
{

   return nullptr;

}


void particle::kick_idle()
{


}


::file_pointer particle::get_file(const ::payload& payloadFile, ::file::e_open eopen, ::pointer < ::file::exception >* pfileexception)
{

   return m_pcontext->get_file(payloadFile, eopen, pfileexception);

}


// ::pointer<subparticle>particle::__call__id_create(const ::atom& atom, ::factory::factory* pfactory)
// {
//
//    if (::is_null(pfactory))
//    {
//
//       pfactory = platform()->factory();
//
//    }
//
//    auto pfactoryitem = pfactory->get_factory_item_by_id(atom);
//
//    if (!pfactoryitem)
//    {
//
//       throw ::exception(error_no_factory);
//
//    }
//
//    auto p = pfactoryitem->__call__create_particle();
//
//    if (!p)
//    {
//
//       throw ::no_memory();
//
//    }
//
//    p->initialize(this);
//
//    return p;
//
// }
//
//
//::pointer < ::message_box_payload > particle::message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
//{
//   
//   ::micro::user * pmicrouser = nullptr;
//   
//   try
//   {
//      
//      pmicrouser = system()->micro_user();
//      
//   }
//   catch (...)
//   {
//   
//      
//   }
//   
//   if(::is_set(pmicrouser))
//   {
//    
//      return pmicrouser->message_box(strMessage, strTitle, emessagebox, strDetails, picon);
//      
//   }
//   
//   auto pmessageboxpayload = __initialize_new ::message_box_payload(strMessage, strTitle, emessagebox, strDetails, picon);
//
//   return pmessagebox;
//
//}


//::pointer < ::message_box_payload > particle::exception_message_box(const ::exception& exception, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
//{
//
//   return system()->micro_user()->exception_message_box(exception, strMessage, strTitle, emessagebox, strDetails, picon);
//
//}
//
//
//::pointer < ::message_box_payload > particle::message_console(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
//{
//
//   return system()->micro_user()->message_console(strMessage, strTitle, emessagebox, strDetails, picon);
//
//}
//
//
//::pointer < ::message_box_payload > particle::exception_message_console(const ::exception& exception, const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box& emessagebox, const ::scoped_string & scopedstrDetails, ::nano::graphics::icon * picon)
//{
//
//   return system()->micro_user()->exception_message_console(exception, strMessage, strTitle, emessagebox, strDetails, picon);
//
//}


void particle::if_or_when_ok(const ::procedure & procedure)
{

   //try
   //{

      procedure();

   //}
   //catch(...)
   //{
   
   
   //}

}


void particle::app_post(const ::procedure& procedure)
{

   application()->post(procedure);

}


::task_pointer particle::app_fork(const ::procedure& procedure)
{

   return application()->fork(procedure);

}


void particle::task_post(const ::procedure& procedure)
{

   ::get_task()->post(procedure);

}


::task_pointer particle::task_fork(const ::procedure& procedure)
{

   return ::get_task()->fork(procedure);

}


void particle::user_call(::enum_parallelization eparallelization, const ::procedure& procedure)
{

   if (eparallelization == e_parallelization_synchronous)
   {

      user_send(procedure);

   }
   else
   {

      user_post(procedure);

   }

}


void particle::user_send(const ::procedure& procedure)
{

   auto psystem = ::system();

   if (::is_null(psystem))
   {

      throw ::exception(error_wrong_state);

   }

   auto pacmewindowing = psystem->m_pacmewindowing;

   // The windowing object may inherit this dispatcher. Do not route it
   // back to itself; use the node dispatcher below in that case.
   if (::is_set(pacmewindowing) && pacmewindowing.m_p != this)
   {

      pacmewindowing->user_send(procedure);

      return;

   }

   auto pnode = node();

   pnode->user_send(procedure);

}



void particle::user_post(const ::procedure& procedure)
{

   node()->user_post(procedure);

}


void particle::main_call(::enum_parallelization eparallelization, const ::procedure& procedure)
{

   if (eparallelization == e_parallelization_synchronous)
   {

      main_send(procedure);

   }
   else
   {

      main_post(procedure);

   }

}


void particle::main_send(const ::procedure& procedure)
{

   node()->main_send(procedure);

}


void particle::main_post(const ::procedure& procedure)
{

   node()->main_post(procedure);

}


//::pointer < particle > particle::clone() const
//{
//
//   throw ::interface_only();
//
//   return nullptr;
//
//}

//
//CLASS_DECL_ACME ::platform::tracer * tracer()
//{
//
//   auto ptask = get_task();
//
//   if (!ptask)
//   {
//
//      return this->platform()->m_papplication;
//
//   }
//
//   return ptask;
//
//}


void particle::process_owned_procedure_list(::procedure_list_base& procedurelist, bool& bHandled)
{

   _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

   if (procedurelist.is_empty())
   {

      return;

   }

   do
   {

      {

         auto routine = procedurelist.pick_head();

         synchronouslock.unlock();

         routine();

      }

      synchronouslock._lock();

   } while (procedurelist.has_element());

}


#if REFERENCING_DEBUGGING


::particle* particle::__call__add_referer2(const ::reference_referer& referer) const
{

   ::allocator::push_referer(referer);

   return (::particle*)this;

}


//CLASS_DECL_ACME abc __call__add_referer(const ::reference_referer & referer, ::reference_referer ** pprefererGet)
//{
//
//   auto preferer = ::allocator::defer_add_referer(referer);
//
//   if (pprefererGet)
//   {
//
//      *pprefererGet = preferer;
//
//   }
//
//   //return ::allocator::g_pacessorDefault;
//
//   return {};
//
//}


#endif


memory_file_pointer particle::create_memory_file()
{

   return create_newø< ::memory_file >();

}



memory_file_pointer particle::create_memory_file(::memory_base& memory)
{

   return allocateø::memory_file(memory);

}


memory_file_pointer particle::create_memory_file(const ::block& block)
{

   return allocateø::memory_file(block);

}


memory_file_pointer particle::create_memory_file_as_copy(const memory& memory)
{

   return allocateø::memory_file(allocateø::memory(memory));

}


memory_file_pointer particle::create_memory_file_by_reading(::file::file* pfile)
{

   auto pmemoryfile = create_memory_file();

   auto left = pfile->right_size();

   if (left > UINTPTR_MAX)
   {

      throw ::exception(error_no_memory);

   }

   auto ptrleft = (::memsize)left;

   pmemoryfile->full_data_set_size(ptrleft);

   auto amountRead = pfile->read(pmemoryfile->full_data());

   if (amountRead != pmemoryfile->full_data_size())
   {

      throw ::file::exception(error_failed, { e_error_code_type_unknown, -1 }, pfile->m_path, pfile->m_eopen, "Read bytes less than recorded left bytes");

   }

   //pmemoryfile->m_pbyte = pmemoryfile->data();

   //pmemoryfile->m_memsize = (memsize) pmemoryfile->size();

   return pmemoryfile;

}



//#if defined(__GNUC__)
//#pragma message("defined(__GNUC__)")
//#else
//#pragma message("!defined(__GNUC__)")
//#endif


::pointer < ::platform::logger > g_pplatformlogger;

CLASS_DECL_ACME ::platform::logger * platform_logger()
{

    if (g_pplatformlogger)
    {

       auto psystem = ::system();

       REFDBG_THIS(psystem);

       g_pplatformlogger = psystem->create_newø< simple_log>();

    }

    return g_pplatformlogger;

}


::platform::tracer * g_pplatformtracer = nullptr;

CLASS_DECL_ACME ::platform::tracer * platform_tracer()
{

    if (::is_null(g_pplatformtracer))
    {

        g_pplatformtracer = new platform::tracer();

        g_pplatformtracer->m_plogger = platform_logger();

    }

    return g_pplatformtracer;

}


class CLASS_DECL_ACME logger_particle :
virtual public particle
{
public:


    ::platform::tracer * m_pplatformtracer;


    logger_particle()
    {


        m_pplatformtracer = nullptr;


    }


    ~logger_particle()
    {


    }


    ::platform::tracer * tracer() const override
    {

        return m_pplatformtracer;

    }


};


::particle * g_pparticleTracer = nullptr;


CLASS_DECL_ACME ::particle * _tracer_particle()
{

    if (::is_null(g_pparticleTracer))
    {

        auto ploggerparticle = new ::logger_particle();

        g_pparticleTracer = ploggerparticle;

        ploggerparticle->m_pplatformtracer = platform_tracer();

    }

    return g_pparticleTracer;

}

CLASS_DECL_ACME ::particle * tracer_particle()
{

    auto psystem = ::system();

    if (::is_null(psystem))
    {

        return _tracer_particle();

    }

    return psystem;

}



CLASS_DECL_ACME::trace_statement debug()
{

   auto ptracerparticle = ::tracer_particle();

   return ::transfer(ptracerparticle->debug());

}


CLASS_DECL_ACME::trace_statement information()
{

   auto ptracerparticle = ::tracer_particle();

   return ::transfer(ptracerparticle->information());

}


CLASS_DECL_ACME::trace_statement warning()
{

    auto ptracerparticle = ::tracer_particle();

    return ::transfer(ptracerparticle->warning());

}


CLASS_DECL_ACME::trace_statement error()
{

    auto ptracerparticle = ::tracer_particle();

    return ::transfer(ptracerparticle->error());

}


CLASS_DECL_ACME::trace_statement fatal()
{

    auto ptracerparticle = ::tracer_particle();

    return ::transfer(ptracerparticle->fatal());

}


CLASS_DECL_ACME void debug(const ::scoped_string& scopedstr)
{

    auto ptracerparticle = ::tracer_particle();

    ptracerparticle->debug(scopedstr);

}



CLASS_DECL_ACME void information(const ::scoped_string& scopedstr)
{

    auto ptracerparticle = ::tracer_particle();

    ptracerparticle->information(scopedstr);

}


CLASS_DECL_ACME void warning(const ::scoped_string& scopedstr)
{

    auto ptracerparticle = ::tracer_particle();

    ptracerparticle->warning(scopedstr);

}


CLASS_DECL_ACME void error(const ::scoped_string& scopedstr)
{

    auto ptracerparticle = ::tracer_particle();

    ptracerparticle->error(scopedstr);

}


CLASS_DECL_ACME void fatal(const ::scoped_string& scopedstr)
{

    auto ptracerparticle = ::tracer_particle();

    ptracerparticle->fatal(scopedstr);

}


CLASS_DECL_ACME void debugf(const ::ansi_character* pszFormat, ...)
{

   va_list arguments;

   va_start(arguments, pszFormat);

   auto ptracerparticle = ::tracer_particle();

   ptracerparticle->formatf_trace(e_trace_level_debug, pszFormat, arguments);

   va_end(arguments);

}


CLASS_DECL_ACME void informationf(const ::ansi_character* pszFormat, ...)
{

   va_list arguments;

   va_start(arguments, pszFormat);

   auto ptracerparticle = ::tracer_particle();

   ptracerparticle->formatf_trace(e_trace_level_information, pszFormat, arguments);

   va_end(arguments);

}


CLASS_DECL_ACME void warningf(const ::ansi_character* pszFormat, ...)
{

   va_list arguments;

   va_start(arguments, pszFormat);

   auto ptracerparticle = ::tracer_particle();

   ptracerparticle->formatf_trace(e_trace_level_warning, pszFormat, arguments);

   va_end(arguments);

}


CLASS_DECL_ACME void errorf(const ::ansi_character* pszFormat, ...)
{

   va_list arguments;

   va_start(arguments, pszFormat);

   auto ptracerparticle = ::tracer_particle();

   ptracerparticle->formatf_trace(e_trace_level_error, pszFormat, arguments);

   va_end(arguments);

}


CLASS_DECL_ACME void fatalf(const ::ansi_character* pszFormat, ...)
{

   va_list arguments;

   va_start(arguments, pszFormat);

   auto ptracerparticle = ::tracer_particle();

   ptracerparticle->formatf_trace(e_trace_level_fatal, pszFormat, arguments);

   va_end(arguments);

}

//void particle::complete_step(::sequencer & sequencer)
//{
//
//
//}


//void particle::user_send()
//{
//
//   user_send(this);
//
//}



//void particle::user_post()
//{
//
//   user_post(this);
//
//}


//void particle::main_send()
//{
//
//   main_send(this);
//
//}


//post_continuation particle::user_async()
//{
//
//
//}


//send_continuation particle::user_sync()
//{
//
//
//}


//post_continuation particle::main_async()
//{
//
//
//}


//send_continuation particle::main_sync()
//{
//
//
//}



//void particle::main_post()
//{
//
//   main_post(this);
//
//}

class ::time particle::get_default_run_timeout()
{

   return ::default_run_timeout();

}


//void particle::send(const ::procedure & procedure)
//{
//
//   m_papplication->send(procedure);
//
//}


void particle::post(const ::procedure& procedure)
{

   m_pcontext->post(procedure);

}


void particle::send(const ::procedure& procedure)
{

   m_pcontext->send(procedure);

}

//
//void particle::post_message_box_payload(const ::scoped_string & scopedstrMessage,
//                                     const ::scoped_string & scopedstrTitle,
//                           const ::user::e_message_box & emessagebox,
//                           const ::function<void(const ::payload &)> functionOnResult,
//                           const ::scoped_string & scopedstrDetails,
//                           ::nano::graphics::icon * picon)
//{
//
//   m_papplication->post_message_box_payload(scopedstrMessage, scopedstrTitle, emessagebox, functionOnResult,
//                                            scopedstrDetails, picon);       
//
//}
//

//void particle::post_message_box_payload(message_box_payload * pmessageboxpayload)
//{
//
//   m_papplication->post_message_box_payload(pmessageboxpayload);
//
//}


void particle::dispatch_procedure(enum_dispatch edispatch, const procedure& procedure)
{

   if (edispatch == e_dispatch_send)
   {

      send(procedure);

   }
   else if (edispatch == e_dispatch_main_send)
   {

      main_send(procedure);

   }
   else if (edispatch == e_dispatch_user_send)
   {

      user_send(procedure);

   }
   else if (edispatch == e_dispatch_main_post)
   {

      main_post(procedure);

   }
   else if (edispatch == e_dispatch_user_post)
   {

      user_post(procedure);

   }
   else if (edispatch == e_dispatch_fork)
   {

      throw ::exception(error_wrong_state);

   }
   else
   {

      post(procedure);

   }

}


void particle::dispatch(const dispatch_array2 & dispatcha)
{

   for (auto & procedure : dispatcha)
   {

      dispatch_procedure(dispatcha.m_edispatch, procedure);

   }

}


string particle::as_string() const
{

   return ::platform::type(this).name();

}


::platform::system* particle::system() const
{

   return ::system();

}


void particle::assert_particle_ok() const
{



}


CLASS_DECL_ACME bool function_continue_predicate(::subparticle * psubparticle)
{

   ::cast<typename ::function<bool()>::base> pbase = psubparticle;

   if (::is_null(pbase))
   {

      throw ::exception(error_wrong_state);

   }

   return pbase->function_get();

}


void particle::handle(bool bSynchronously, const ::procedure & procedure)
{

   if (bSynchronously)
   {

      return send(procedure);

   }
   else
   {

      return post(procedure);

   }

}



