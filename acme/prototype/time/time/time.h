// Refactoring by camilo on 2021-10-05 12:46 BRT <3ThomasBorregaardSorensen!!
#pragma once


#include "acme/prototype/mathematics/numeric.h"
#include "acme/prototype/time/_structures.h"
#include "posix_time.h"
#include "nanosecond.h"
#include "acme/platform/uint64_utilities.h"


namespace earth
{


   class gregorian_time;
   class time_shift;


} // namespace earth


#define _TIME_COMPARISON_WITH(TYPE) \
   inline bool operator == (const TYPE & t) const { return operator == ((class ::time) t); } \
   inline ::std::strong_ordering operator <=> (const TYPE & t) const { return operator <=> ((class ::time) t); }


#if defined(__MINGW32__) && !defined(_WIN64)

CLASS_DECL_ACME struct timespec __get_utc_timespec();

inline struct timespec get_utc_timespec()
{

   return __get_utc_timespec();

}

#else

inline struct timespec get_timespec(int iBase)
{

   struct timespec timespec;

   if (timespec_get(&timespec, iBase) != iBase)
   {

      throw "timespec_get failed!!";

   }

   return timespec;

}


inline struct timespec get_utc_timespec()
{

   return get_timespec(TIME_UTC);

}


#endif


class CLASS_DECL_ACME time :
   public posix_time,
   public nanosecond
{
public:

   //nanosecond        m_nanosecond;


   enum enum_unit
   {

      unit_nanos,
      unit_micros,
      unit_millis,
      unit_seconds,
      unit_minutes,
      unit_hours,
      unit_days

   };


   static time s_timeFirst;

   constexpr time() { }

   time(const struct timespec &timespec) : 
      posix_time(posix_time_t {} , timespec.tv_sec), 
      nanosecond(nanosecond_t {} , timespec.tv_nsec)
   {
   }

   time(now_t) : time(get_utc_timespec()) {}

   constexpr time(infinite_t) { Infinite(); }

   constexpr time(const class ::time& time) : posix_time(time),nanosecond(time) { }

   explicit time(const ::earth::gregorian_time & time);

   explicit time(const ::file_time & filetime);

   template < prototype_integer INTEGER >
   constexpr time(INTEGER iSecond)
      : posix_time( {posix_time_t{}, (::i64)iSecond}), nanosecond({nanosecond_t{}, 0})
   {
      
      
   }

   template < prototype_floating FLOATING >
   time(FLOATING fSeconds)
   {

      fset(fSeconds);

   }

   template < prototype_integer INTEGER1, prototype_integral INTEGRAL2 >
   constexpr time(INTEGER1 iSecond, INTEGRAL2 iNanosecond) :
      posix_time( {posix_time_t{}, (::i64)iSecond}), nanosecond({nanosecond_t{}, (::i64)iNanosecond})
   { }


   template < prototype_floating FLOATING, prototype_number NUMBER >
   time(FLOATING fSeconds, NUMBER nanoseconds)
   {
        
       fset(fSeconds, nanoseconds);
        
   }

   template < prototype_integral INTEGRAL1, prototype_integral INTEGRAL2 >
   constexpr time(enum_raw, INTEGRAL1 iSecond, INTEGRAL2 iNanosecond)
   {
         m_iSecond = iSecond;

         m_iNanosecond = iNanosecond;
   }

   template < prototype_integral INTEGRAL1 >
   constexpr time(enum_raw, INTEGRAL1 iSecond) : time(e_raw, iSecond, 0) {}
   
   template < prototype_integral INTEGRAL1, prototype_integral INTEGRAL2 >
   constexpr time(enum_normalize, INTEGRAL1 iSecond, INTEGRAL2 iNanosecond)
   {

      m_iSecond = iSecond + iNanosecond / 1'000'000'000;

      m_iNanosecond = iNanosecond % 1'000'000'000;
      
      while(m_iNanosecond < 0)
      {

         m_iSecond--;

         m_iNanosecond += 1'000'000'000;

      }

   }


   constexpr time(const ::posix_time & posixtime) : posix_time(posixtime), nanosecond({ nanosecond_t{}, 0 }) {}


   constexpr void raw_set(posix_time posixtime, nanosecond nanosecond = { nanosecond_t{}, 0 });
   constexpr void set(posix_time posixtime, nanosecond nanosecond);
   constexpr void set_null();
   static constexpr time raw_create(posix_time posixtime, nanosecond nanosecond);
   static constexpr time create(posix_time posixtime, nanosecond nanosecond);
   static constexpr time create_null();


   void fset(::f128 dSeconds);
   void fset(::f128 dSeconds, ::f64 dNanoseconds);
   static time fcreate(::f128 dSeconds, ::f64 dNanoseconds);


   constexpr void set(::i64 i, enum_unit eunit);
   void set(::f128 d, enum_unit eunit);


   //inline bool is_infinity() const;
   constexpr bool is_infinite() const;
   constexpr bool is_null() const;
   constexpr bool is_set() const {return ! is_null();}
   //constexpr bool is_zero() const;
   //constexpr bool is_set() const { return (m_iSecond >= 0 && m_iNanosecond > 0) || (m_iSecond > 0 && m_iNanosecond >= 0); }
   constexpr static class ::time infinity();
   //inline static time pos_infinity();
   //constexpr static time zero();
//   constexpr bool operator !() const {return is_null();}

   static ::earth::time_shift local_offset();

   //constexpr void infinite() {*this=infinity();}
   //void PosInfinity() {*this=pos_infinity();}
   //constexpr void zero() { this->m_iSecond = 0; this->m_iNanosecond = 0; }
   //constexpr void Null() { Zero(); }

   constexpr class ::time & operator = (const class time & time);
   constexpr class ::time & operator = (const ::earth::time_span & time);

   inline bool timeout(const class time & time) { return timeout(time, now()); }
   constexpr bool timeout(const class time & time, const class time & timeNow);
   constexpr void normalize();

   //constexpr operator bool() const;

   constexpr ::i64 total_nanoseconds() const { return m_iSecond * 1'000'000'000 + m_iNanosecond; }
   //constexpr  ::f64 operator() ()const { return floating_second(); }


   //static inline class ::time first();
   [[nodiscard]] static inline class ::time now() { return now_t{}; }

   inline bool is_past() const { return now() > *this; }

   class ::time & Now();

   constexpr inline class ::time & Infinite()
   {

      return *this = infinity();

   }
     

   inline class time elapsed() const { return elapsed(now()); }
   constexpr class time elapsed(const class time & time ) const { return time - *this; }
   inline bool is_time_out_ok_with_update(const class time& timeOut) 
   {

      auto timeNow = now();
      
      auto timeElapsed = this->elapsed(timeNow);

      if (timeElapsed < timeOut)
      {

         return true;

      }

      *this = timeNow;

      return false;
   
   }

   inline bool has_timed_out_with_update(const class time & timeOut)
   {

      return !is_time_out_ok_with_update(timeOut);

   }

   inline time update_elapsed() { return update_elapsed(now()); }

   constexpr time update_elapsed(const class time & timeStop)
   {

      auto elapsed = timeStop - *this;

      operator=(timeStop);

      return elapsed;

   }

   inline ::f64 period_rate(const class time & timePeriod) const { return period_rate(timePeriod, now()); }

   constexpr ::f64 period_rate(const class time & timePeriod, const class time & time) const { return ((time - *this) % timePeriod) / timePeriod; }

   inline ::f64 ramp_up(const class time & timePeriod) const { return ramp_up(timePeriod, now()); }

   constexpr ::f64 ramp_up(const class time & timePeriod, const class time & time) const;

   //inline class ::time operator - (const class time & time) const { return { e_normalize, m_iSecond - time.m_iSecond, m_iNanosecond - time.m_iNanosecond }; }
   //inline class ::time operator + (const class time & time) const { return { e_normalize, m_iSecond + time.m_iSecond, m_iNanosecond + time.m_iNanosecond }; }
   constexpr  class ::time & operator -= (const class time & time) { m_iSecond -= time.m_iSecond; m_iNanosecond -= time.m_iNanosecond; normalize();  return *this; }
   constexpr  class ::time & operator += (const class time & time) { m_iSecond += time.m_iSecond; m_iNanosecond += time.m_iNanosecond; normalize();  return *this; }


   template < prototype_floating FLOATING >
   constexpr class ::time operator / (FLOATING d) const
   {

      auto nanosecond = (m_iSecond * 1'000'000'000.0 + m_iNanosecond) / d;

      return { e_raw, (::i64)(nanosecond / 1'000'000'000.0), (long)fmod(nanosecond, 1'000'000'000.0) };

   }


   template < prototype_floating FLOATING >
   constexpr class ::time operator * (FLOATING d) const
   {

      auto nanosecond = (m_iSecond * 1'000'000'000.0 + m_iNanosecond) * d;

      return { e_raw, (::i64)(nanosecond / 1'000'000'000.0), (long)fmod(nanosecond, 1'000'000'000.0) };

   }


   template < prototype_integral INTEGRAL >
   constexpr class ::time operator / (INTEGRAL i) const
   {

      auto nanosecond = (m_iSecond * 1'000'000'000 + m_iNanosecond) / i;

      return { e_raw, (::i64)(nanosecond / 1'000'000'000), (long)(nanosecond % 1'000'000'000) };

   }


   template < prototype_integral INTEGRAL >
   constexpr class ::time operator * (INTEGRAL i) const
   {

      auto nanosecond = (m_iSecond * 1'000'000'000 + m_iNanosecond) * i;

      return { e_raw, (::i64)(nanosecond / 1'000'000'000), (long)(nanosecond % 1'000'000'000) };

   }


   template < prototype_floating FLOATING >
   constexpr class ::time & operator /= (FLOATING d)
   {

      return operator=(*this / d);

   }


   template < prototype_floating FLOATING >
   constexpr class ::time & operator *= (FLOATING d)
   {

      return operator= (*this / d);

   }


   template < prototype_integral INTEGRAL >
   constexpr class ::time & operator /= (INTEGRAL i)
   {

      return operator= (*this / i);

   }


   template < prototype_integral INTEGRAL >
   constexpr  class ::time & operator *= (INTEGRAL i)
   {

      return operator= (*this * i);

   }


   constexpr  class ::time half() const;


   constexpr class ::time & operator %= (const class time & time);
   //class ::time operator % (const class time & time) const;


   constexpr posix_time GetTimeSpan() const;

   
   //inline bool timeout(const class time & time);
   
   inline time remaining(const class time & time, const class time & timeNow = now_t{});


   constexpr  class ::time wait() const;

   bool on_off(const class time & period) const
   {

      return on_off(period, now());

   }


   constexpr bool on_off(const class time & period, const class time & now) const
   {

      return (elapsed(now) % period) < (period / 2);

   }

   
   // operator integral_day () const { return integral_day(); }
   // operator integral_hour () const { return integral_hour(); }
   // operator integral_minute () const { return integral_minute(); }
   // operator integral_second () const { return integral_second(); }
   // operator integral_millisecond () const { return integral_millisecond(); }
   // operator integral_microsecond () const { return integral_microsecond(); }
   // operator integral_nanosecond () const { return integral_nanosecond(); }

   // operator floating_day () const { return floating_day(); }
   // operator floating_hour () const { return floating_hour(); }
   // operator floating_minute () const { return floating_minute(); }
   // operator floating_second () const { return floating_second(); }
   // operator floating_millisecond () const { return floating_millisecond(); }
   // operator floating_microsecond () const { return floating_microsecond(); }
   // operator floating_nanosecond () const { return floating_nanosecond(); }






   constexpr ::i64 integral_day() const { return m_iSecond / 86'400; }
   constexpr ::i64 integral_hour() const { return m_iSecond / 3'600; }
   constexpr ::i64 integral_minute() const { return m_iSecond / 60; }
   constexpr ::i64 integral_second() const { return m_iSecond; }
   constexpr ::i64 integral_millisecond() const { return m_iSecond * 1'000 + m_iNanosecond / 1'000'000; }
   constexpr ::i64 integral_microsecond() const { return m_iSecond * 1'000'000 + m_iNanosecond / 1'000; }
   constexpr ::i64 integral_nanosecond() const { return m_iSecond * 1'000'000'000 + m_iNanosecond; }


   constexpr ::f64 floating_day() const { return floating_second() / 86'400.0; }
   constexpr ::f64 floating_hour() const { return floating_second() / 3'600.0; }
   constexpr ::f64 floating_minute() const { return floating_second() / 60.0; }
   constexpr ::f64 floating_second() const { return ((::f64)m_iSecond) + ((::f64) m_iNanosecond / 1'000'000'000.0); }
   constexpr ::f64 floating_millisecond() const { return ((::f64)m_iSecond * 1'000.0) + ((::f64)m_iNanosecond / 1'000'000.0);}
   constexpr ::f64 floating_microsecond() const { return ((::f64)m_iSecond * 1'000'000.0) + ((::f64)m_iNanosecond / 1'000.0); }
   constexpr ::f64 floating_nanosecond() const { return (::f64)integral_nanosecond(); }


   ::i32 millisecond() const { return (::i32) (m_iNanosecond / 1'000'000); }


   constexpr  bool operator == (const class time & time) const { return m_iSecond == time.m_iSecond && m_iNanosecond == time.m_iNanosecond; }
   //inline bool operator != (const class time & time) const { return !operator ==(time); }
   constexpr  ::std::strong_ordering operator <=> (const class time & time) const
   { 
      
      auto order = m_iSecond <=> time.m_iSecond;

      return order != 0 ? order :  m_iNanosecond <=> time.m_iNanosecond; 

   }

   //inline bool operator <= (const class time & time) const { return m_iSecond < time.m_iSecond || (m_iSecond == time.m_iSecond && m_iNanosecond <= time.m_iNanosecond); }
   //inline bool operator > (const class time & time) const { return !operator <=(time); }
   //inline bool operator >= (const class time & time) const { return !operator <=(time); }
   ::pair < ::collection::count, time > count_and_remainder(const class time & time) const
   {

      auto d = *this / time;

      auto count = (::collection::count)::floor(d);

      auto remainder = *this % time;

      return { count, remainder };

   }

   constexpr time operator %(const class time & time) const;
   constexpr ::f64 operator /(const class time & time) const;
   constexpr time operator +(const class time & time) const { return { e_normalize, this->m_iSecond + time.m_iSecond, this->m_iNanosecond + time.m_iNanosecond }; }
   constexpr time operator -(const class time & time) const { return { e_normalize, this->m_iSecond - time.m_iSecond, this->m_iNanosecond - time.m_iNanosecond }; }


   constexpr time operator -() const { return { e_raw, -m_iSecond, -m_iNanosecond}; }





   //_TIME_COMPARISON_WITH(::integral_nanosecond);
   //_TIME_COMPARISON_WITH(::integral_microsecond);
   //_TIME_COMPARISON_WITH(::integral_millisecond);
   //_TIME_COMPARISON_WITH(::integral_second);
   //_TIME_COMPARISON_WITH(::integral_minute);
   //_TIME_COMPARISON_WITH(::integral_hour);
   //_TIME_COMPARISON_WITH(::integral_day);

   ////_TIME_COMPARISON_WITH(::integral_nanosecond);
   ////_TIME_COMPARISON_WITH(::integral_microsecond);
   ////_TIME_COMPARISON_WITH(::integral_millisecond);
   ////_TIME_COMPARISON_WITH(::integral_second);
   ////_TIME_COMPARISON_WITH(::integral_minute);
   ////_TIME_COMPARISON_WITH(::integral_hour);
   ////_TIME_COMPARISON_WITH(::integral_day);


   //_TIME_COMPARISON_WITH(::floating_nanosecond);
   //_TIME_COMPARISON_WITH(::floating_microsecond);
   //_TIME_COMPARISON_WITH(::floating_millisecond);
   //_TIME_COMPARISON_WITH(::floating_second);
   //_TIME_COMPARISON_WITH(::floating_minute);
   //_TIME_COMPARISON_WITH(::floating_hour);
   //_TIME_COMPARISON_WITH(::floating_day);

   ////_TIME_COMPARISON_WITH(::floating_nanosecond);
   ////_TIME_COMPARISON_WITH(::floating_microsecond);
   ////_TIME_COMPARISON_WITH(::floating_millisecond);
   ////_TIME_COMPARISON_WITH(::floating_second);
   ////_TIME_COMPARISON_WITH(::floating_minute);
   ////_TIME_COMPARISON_WITH(::floating_hour);
   ////_TIME_COMPARISON_WITH(::floating_day);


   //inline bool operator == (const ::integral_nanosecond & integralnanosecond) const { return operator == (class ::time(integralnanosecond)); }
   //inline bool operator != (const ::integral_nanosecond & integralnanosecond) const { return operator != (class ::time(integralnanosecond)); }
   //inline bool operator < (const ::integral_nanosecond & integralnanosecond) const { return operator < (class ::time(integralnanosecond)); }
   //inline bool operator <= (const ::integral_nanosecond & integralnanosecond) const { return operator <= (class ::time(integralnanosecond)); }
   //inline bool operator > (const ::integral_nanosecond & integralnanosecond) const { return operator > (class ::time(integralnanosecond)); }
   //inline bool operator >= (const ::integral_nanosecond & integralnanosecond) const { return operator >= (class ::time(integralnanosecond)); }

   //inline bool operator == (const ::integral_microsecond & integralmicrosecond) const { return operator == (class ::time(integralmicrosecond)); }
   //inline bool operator != (const ::integral_microsecond & integralmicrosecond) const { return operator != (class ::time(integralmicrosecond)); }
   //inline bool operator < (const ::integral_microsecond & integralmicrosecond) const { return operator < (class ::time(integralmicrosecond)); }
   //inline bool operator <= (const ::integral_microsecond & integralmicrosecond) const { return operator <= (class ::time(integralmicrosecond)); }
   //inline bool operator > (const ::integral_microsecond & integralmicrosecond) const { return operator > (class ::time(integralmicrosecond)); }
   //inline bool operator >= (const ::integral_microsecond & integralmicrosecond) const { return operator >= (class ::time(integralmicrosecond)); }

   //inline bool operator == (const ::integral_millisecond & integralmillisecond) const { return operator == (class ::time(integralmillisecond)); }
   //inline bool operator != (const ::integral_millisecond & integralmillisecond) const { return operator != (class ::time(integralmillisecond)); }
   //inline bool operator < (const ::integral_millisecond & integralmillisecond) const { return operator < (class ::time(integralmillisecond)); }
   //inline bool operator <= (const ::integral_millisecond & integralmillisecond) const { return operator <= (class ::time(integralmillisecond)); }
   //inline bool operator > (const ::integral_millisecond & integralmillisecond) const { return operator > (class ::time(integralmillisecond)); }
   //inline bool operator >= (const ::integral_millisecond & integralmillisecond) const { return operator >= (class ::time(integralmillisecond)); }

   //inline bool operator == (const ::integral_second & integralsecond) const { return operator == (class ::time(integralsecond)); }
   //inline bool operator != (const ::integral_second & integralsecond) const { return operator != (class ::time(integralsecond)); }
   //inline bool operator < (const ::integral_second & integralsecond) const { return operator < (class ::time(integralsecond)); }
   //inline bool operator <= (const ::integral_second & integralsecond) const { return operator <= (class ::time(integralsecond)); }
   //inline bool operator > (const ::integral_second & integralsecond) const { return operator > (class ::time(integralsecond)); }
   //inline bool operator >= (const ::integral_second & integralsecond) const { return operator >= (class ::time(integralsecond)); }

   //inline bool operator == (const ::integral_minute & minute) const { return operator == (class ::time(minute)); }
   //inline bool operator != (const ::integral_minute & minute) const { return operator != (class ::time(minute)); }
   //inline bool operator < (const ::integral_minute & minute) const { return operator < (class ::time(minute)); }
   //inline bool operator <= (const ::integral_minute & minute) const { return operator <= (class ::time(minute)); }
   //inline bool operator > (const ::integral_minute & minute) const { return operator > (class ::time(minute)); }
   //inline bool operator >= (const ::integral_minute & minute) const { return operator >= (class ::time(minute)); }

   //inline bool operator == (const ::integral_hour & day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::integral_hour & day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::integral_hour & day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::integral_hour & day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::integral_hour & day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::integral_hour & day) const { return operator >= (class ::time(day)); }

   //inline bool operator == (const ::integral_day & day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::integral_day & day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::integral_day & day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::integral_day & day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::integral_day & day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::integral_day & day) const { return operator >= (class ::time(day)); }








   //inline bool operator == (const ::floating_nanosecond & floatingnanosecond) const { return operator == (class ::time(floatingnanosecond)); }
   //inline bool operator != (const ::floating_nanosecond & floatingnanosecond) const { return operator != (class ::time(floatingnanosecond)); }
   //inline bool operator < (const ::floating_nanosecond & floatingnanosecond) const { return operator < (class ::time(floatingnanosecond)); }
   //inline bool operator <= (const ::floating_nanosecond & floatingnanosecond) const { return operator <= (class ::time(floatingnanosecond)); }
   //inline bool operator > (const ::floating_nanosecond & floatingnanosecond) const { return operator > (class ::time(floatingnanosecond)); }
   //inline bool operator >= (const ::floating_nanosecond & floatingnanosecond) const { return operator >= (class ::time(floatingnanosecond)); }

   //inline bool operator == (const ::floating_microsecond & floatingmicrosecond) const { return operator == (class ::time(floatingmicrosecond)); }
   //inline bool operator != (const ::floating_microsecond & floatingmicrosecond) const { return operator != (class ::time(floatingmicrosecond)); }
   //inline bool operator < (const ::floating_microsecond & floatingmicrosecond) const { return operator < (class ::time(floatingmicrosecond)); }
   //inline bool operator <= (const ::floating_microsecond & floatingmicrosecond) const { return operator <= (class ::time(floatingmicrosecond)); }
   //inline bool operator > (const ::floating_microsecond & floatingmicrosecond) const { return operator > (class ::time(floatingmicrosecond)); }
   //inline bool operator >= (const ::floating_microsecond & floatingmicrosecond) const { return operator >= (class ::time(floatingmicrosecond)); }

   //inline bool operator == (const ::floating_millisecond & floatingmillisecond) const { return operator == (class ::time(floatingmillisecond)); }
   //inline bool operator != (const ::floating_millisecond & floatingmillisecond) const { return operator != (class ::time(floatingmillisecond)); }
   //inline bool operator < (const ::floating_millisecond & floatingmillisecond) const { return operator < (class ::time(floatingmillisecond)); }
   //inline bool operator <= (const ::floating_millisecond & floatingmillisecond) const { return operator <= (class ::time(floatingmillisecond)); }
   //inline bool operator > (const ::floating_millisecond & floatingmillisecond) const { return operator > (class ::time(floatingmillisecond)); }
   //inline bool operator >= (const ::floating_millisecond & floatingmillisecond) const { return operator >= (class ::time(floatingmillisecond)); }

   //inline bool operator == (const ::floating_second & floatingsecond) const { return operator == (class ::time(floatingsecond)); }
   //inline bool operator != (const ::floating_second & floatingsecond) const { return operator != (class ::time(floatingsecond)); }
   //inline bool operator < (const ::floating_second & floatingsecond) const { return operator < (class ::time(floatingsecond)); }
   //inline bool operator <= (const ::floating_second & floatingsecond) const { return operator <= (class ::time(floatingsecond)); }
   //inline bool operator > (const ::floating_second & floatingsecond) const { return operator > (class ::time(floatingsecond)); }
   //inline bool operator >= (const ::floating_second & floatingsecond) const { return operator >= (class ::time(floatingsecond)); }

   //inline bool operator == (const ::floating_minute & minute) const { return operator == (class ::time(minute)); }
   //inline bool operator != (const ::floating_minute & minute) const { return operator != (class ::time(minute)); }
   //inline bool operator < (const ::floating_minute & minute) const { return operator < (class ::time(minute)); }
   //inline bool operator <= (const ::floating_minute & minute) const { return operator <= (class ::time(minute)); }
   //inline bool operator > (const ::floating_minute & minute) const { return operator > (class ::time(minute)); }
   //inline bool operator >= (const ::floating_minute & minute) const { return operator >= (class ::time(minute)); }

   //inline bool operator == (const ::floating_hour & day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::floating_hour & day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::floating_hour & day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::floating_hour & day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::floating_hour & day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::floating_hour & day) const { return operator >= (class ::time(day)); }

   //inline bool operator == (const ::floating_day & day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::floating_day & day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::floating_day & day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::floating_day & day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::floating_day & day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::floating_day & day) const { return operator >= (class ::time(day)); }


   //inline bool operator == (const class time & time) const { return operator == (class ::time(floating_second(time.m_f64))); }
   //inline bool operator != (const class time & time) const { return operator != (class ::time(floating_second(time.m_f64))); }
   //inline bool operator < (const class time & time) const { return operator < (class ::time(floating_second(time.m_f64))); }
   //inline bool operator <= (const class time & time) const { return operator <= (class ::time(floating_second(time.m_f64))); }
   //inline bool operator > (const class time & time) const { return operator > (class ::time(floating_second(time.m_f64))); }
   //inline bool operator >= (const class time & time) const { return operator >= (class ::time(floating_second(time.m_f64))); }






   //time operator %(const ::integral_nanosecond & time) const { return operator % ((class ::time)time);}
   //::f64 operator /(const ::integral_nanosecond & time) const { return operator / ((class ::time)time);}
   //time operator +(const ::integral_nanosecond & time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_nanosecond & time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_microsecond & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_microsecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_microsecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_microsecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_millisecond & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_millisecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_millisecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_millisecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_second & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_second& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_second& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_second& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_minute & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_minute& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_minute& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_minute& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_hour & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_hour& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_hour& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_hour& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_day & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_day& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_day& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_day& time) const { return operator - ((class ::time)time); }









   //time operator %(const ::floating_nanosecond & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_nanosecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_nanosecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_nanosecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_microsecond & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_microsecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_microsecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_microsecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_millisecond & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_millisecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_millisecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_millisecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_second & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_second& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_second& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_second& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_minute & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_minute& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_minute& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_minute& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_hour & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_hour& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_hour& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_hour& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_day & time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_day& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_day& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_day& time) const { return operator - ((class ::time)time); }








   //time operator %(const class time & time) const { return *this % class ::time(time);}
   //::f64 operator /(const class time & time) const { return *this / class ::time(time);}
   //time operator +(const class time & time) const { return *this + class ::time(time); }
   //time operator -(const class time & time) const { return *this - class ::time(time); }







   //inline bool operator == (const ::integral_nanosecond& integralnanosecond) const { return operator == (class ::time(integralnanosecond)); }
   //inline bool operator != (const ::integral_nanosecond& integralnanosecond) const { return operator != (class ::time(integralnanosecond)); }
   //inline bool operator < (const ::integral_nanosecond& integralnanosecond) const { return operator < (class ::time(integralnanosecond)); }
   //inline bool operator <= (const ::integral_nanosecond& integralnanosecond) const { return operator <= (class ::time(integralnanosecond)); }
   //inline bool operator > (const ::integral_nanosecond& integralnanosecond) const { return operator > (class ::time(integralnanosecond)); }
   //inline bool operator >= (const ::integral_nanosecond& integralnanosecond) const { return operator >= (class ::time(integralnanosecond)); }

   //inline bool operator == (const ::integral_microsecond& integralmicrosecond) const { return operator == (class ::time(integralmicrosecond)); }
   //inline bool operator != (const ::integral_microsecond& integralmicrosecond) const { return operator != (class ::time(integralmicrosecond)); }
   //inline bool operator < (const ::integral_microsecond& integralmicrosecond) const { return operator < (class ::time(integralmicrosecond)); }
   //inline bool operator <= (const ::integral_microsecond& integralmicrosecond) const { return operator <= (class ::time(integralmicrosecond)); }
   //inline bool operator > (const ::integral_microsecond& integralmicrosecond) const { return operator > (class ::time(integralmicrosecond)); }
   //inline bool operator >= (const ::integral_microsecond& integralmicrosecond) const { return operator >= (class ::time(integralmicrosecond)); }

   //inline bool operator == (const ::integral_millisecond& integralmillisecond) const { return operator == (class ::time(integralmillisecond)); }
   //inline bool operator != (const ::integral_millisecond& integralmillisecond) const { return operator != (class ::time(integralmillisecond)); }
   //inline bool operator < (const ::integral_millisecond& integralmillisecond) const { return operator < (class ::time(integralmillisecond)); }
   //inline bool operator <= (const ::integral_millisecond& integralmillisecond) const { return operator <= (class ::time(integralmillisecond)); }
   //inline bool operator > (const ::integral_millisecond& integralmillisecond) const { return operator > (class ::time(integralmillisecond)); }
   //inline bool operator >= (const ::integral_millisecond& integralmillisecond) const { return operator >= (class ::time(integralmillisecond)); }

   //inline bool operator == (const ::integral_second& integralsecond) const { return operator == (class ::time(integralsecond)); }
   //inline bool operator != (const ::integral_second& integralsecond) const { return operator != (class ::time(integralsecond)); }
   //inline bool operator < (const ::integral_second& integralsecond) const { return operator < (class ::time(integralsecond)); }
   //inline bool operator <= (const ::integral_second& integralsecond) const { return operator <= (class ::time(integralsecond)); }
   //inline bool operator > (const ::integral_second& integralsecond) const { return operator > (class ::time(integralsecond)); }
   //inline bool operator >= (const ::integral_second& integralsecond) const { return operator >= (class ::time(integralsecond)); }

   //inline bool operator == (const ::integral_minute& minute) const { return operator == (class ::time(minute)); }
   //inline bool operator != (const ::integral_minute& minute) const { return operator != (class ::time(minute)); }
   //inline bool operator < (const ::integral_minute& minute) const { return operator < (class ::time(minute)); }
   //inline bool operator <= (const ::integral_minute& minute) const { return operator <= (class ::time(minute)); }
   //inline bool operator > (const ::integral_minute& minute) const { return operator > (class ::time(minute)); }
   //inline bool operator >= (const ::integral_minute& minute) const { return operator >= (class ::time(minute)); }

   //inline bool operator == (const ::integral_hour& day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::integral_hour& day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::integral_hour& day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::integral_hour& day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::integral_hour& day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::integral_hour& day) const { return operator >= (class ::time(day)); }

   //inline bool operator == (const ::integral_day& day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::integral_day& day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::integral_day& day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::integral_day& day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::integral_day& day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::integral_day& day) const { return operator >= (class ::time(day)); }








   //inline bool operator == (const ::floating_nanosecond& floatingnanosecond) const { return operator == (class ::time(floatingnanosecond)); }
   //inline bool operator != (const ::floating_nanosecond& floatingnanosecond) const { return operator != (class ::time(floatingnanosecond)); }
   //inline bool operator < (const ::floating_nanosecond& floatingnanosecond) const { return operator < (class ::time(floatingnanosecond)); }
   //inline bool operator <= (const ::floating_nanosecond& floatingnanosecond) const { return operator <= (class ::time(floatingnanosecond)); }
   //inline bool operator > (const ::floating_nanosecond& floatingnanosecond) const { return operator > (class ::time(floatingnanosecond)); }
   //inline bool operator >= (const ::floating_nanosecond& floatingnanosecond) const { return operator >= (class ::time(floatingnanosecond)); }

   //inline bool operator == (const ::floating_microsecond& floatingmicrosecond) const { return operator == (class ::time(floatingmicrosecond)); }
   //inline bool operator != (const ::floating_microsecond& floatingmicrosecond) const { return operator != (class ::time(floatingmicrosecond)); }
   //inline bool operator < (const ::floating_microsecond& floatingmicrosecond) const { return operator < (class ::time(floatingmicrosecond)); }
   //inline bool operator <= (const ::floating_microsecond& floatingmicrosecond) const { return operator <= (class ::time(floatingmicrosecond)); }
   //inline bool operator > (const ::floating_microsecond& floatingmicrosecond) const { return operator > (class ::time(floatingmicrosecond)); }
   //inline bool operator >= (const ::floating_microsecond& floatingmicrosecond) const { return operator >= (class ::time(floatingmicrosecond)); }

   //inline bool operator == (const ::floating_millisecond& floatingmillisecond) const { return operator == (class ::time(floatingmillisecond)); }
   //inline bool operator != (const ::floating_millisecond& floatingmillisecond) const { return operator != (class ::time(floatingmillisecond)); }
   //inline bool operator < (const ::floating_millisecond& floatingmillisecond) const { return operator < (class ::time(floatingmillisecond)); }
   //inline bool operator <= (const ::floating_millisecond& floatingmillisecond) const { return operator <= (class ::time(floatingmillisecond)); }
   //inline bool operator > (const ::floating_millisecond& floatingmillisecond) const { return operator > (class ::time(floatingmillisecond)); }
   //inline bool operator >= (const ::floating_millisecond& floatingmillisecond) const { return operator >= (class ::time(floatingmillisecond)); }

   //inline bool operator == (const ::floating_second& floatingsecond) const { return operator == (class ::time(floatingsecond)); }
   //inline bool operator != (const ::floating_second& floatingsecond) const { return operator != (class ::time(floatingsecond)); }
   //inline bool operator < (const ::floating_second& floatingsecond) const { return operator < (class ::time(floatingsecond)); }
   //inline bool operator <= (const ::floating_second& floatingsecond) const { return operator <= (class ::time(floatingsecond)); }
   //inline bool operator > (const ::floating_second& floatingsecond) const { return operator > (class ::time(floatingsecond)); }
   //inline bool operator >= (const ::floating_second& floatingsecond) const { return operator >= (class ::time(floatingsecond)); }

   //inline bool operator == (const ::floating_minute& minute) const { return operator == (class ::time(minute)); }
   //inline bool operator != (const ::floating_minute& minute) const { return operator != (class ::time(minute)); }
   //inline bool operator < (const ::floating_minute& minute) const { return operator < (class ::time(minute)); }
   //inline bool operator <= (const ::floating_minute& minute) const { return operator <= (class ::time(minute)); }
   //inline bool operator > (const ::floating_minute& minute) const { return operator > (class ::time(minute)); }
   //inline bool operator >= (const ::floating_minute& minute) const { return operator >= (class ::time(minute)); }

   //inline bool operator == (const ::floating_hour& day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::floating_hour& day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::floating_hour& day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::floating_hour& day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::floating_hour& day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::floating_hour& day) const { return operator >= (class ::time(day)); }

   //inline bool operator == (const ::floating_day& day) const { return operator == (class ::time(day)); }
   //inline bool operator != (const ::floating_day& day) const { return operator != (class ::time(day)); }
   //inline bool operator < (const ::floating_day& day) const { return operator < (class ::time(day)); }
   //inline bool operator <= (const ::floating_day& day) const { return operator <= (class ::time(day)); }
   //inline bool operator > (const ::floating_day& day) const { return operator > (class ::time(day)); }
   //inline bool operator >= (const ::floating_day& day) const { return operator >= (class ::time(day)); }








   //time operator %(const ::integral_nanosecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_nanosecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_nanosecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_nanosecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_microsecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_microsecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_microsecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_microsecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_millisecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_millisecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_millisecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_millisecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_second& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_second& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_second& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_second& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_minute& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_minute& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_minute& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_minute& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_hour& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_hour& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_hour& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_hour& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::integral_day& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::integral_day& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::integral_day& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::integral_day& time) const { return operator - ((class ::time)time); }









   //time operator %(const ::floating_nanosecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_nanosecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_nanosecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_nanosecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_microsecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_microsecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_microsecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_microsecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_millisecond& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_millisecond& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_millisecond& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_millisecond& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_second& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_second& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_second& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_second& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_minute& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_minute& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_minute& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_minute& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_hour& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_hour& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_hour& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_hour& time) const { return operator - ((class ::time)time); }


   //time operator %(const ::floating_day& time) const { return operator % ((class ::time)time); }
   //::f64 operator /(const ::floating_day& time) const { return operator / ((class ::time)time); }
   //time operator +(const ::floating_day& time) const { return operator + ((class ::time)time); }
   //time operator -(const ::floating_day& time) const { return operator - ((class ::time)time); }




};


//inline f64d floatingtime() { return ::get_floating_second(); }

//template < prototype_integral INTEGRAL1, prototype_integral INTEGRAL2 >
//constexpr  time::time(enum_raw, INTEGRAL1 iSeconds, INTEGRAL2 iNanoseconds)
//{
//
//   m_iSecond = iSeconds;
//
//   m_iNanosecond = iNanoseconds;
//
//}
//
//template < prototype_integral INTEGRAL1, prototype_integral INTEGRAL2 >
//constexpr  time::time(enum_normalize, INTEGRAL1 iSeconds, INTEGRAL2 iNanoseconds)
//{
//
//   m_iSecond = iSeconds + iNanoseconds / 1'000'000'000;
//
//   m_iNanosecond = iNanoseconds % 1'000'000'000;
//
//   while(m_iNanosecond < 0)
//   {
//
//      m_iSecond--;
//
//      m_iNanosecond += 1'000'000'000;
//
//   }
//
//}


//inline timeclass ::time(const class ::time& time) :
//   DURATION(time)
//{
//
//}


constexpr  void time::raw_set(posix_time posixtime, nanosecond nanosecond)
{

   posix_time::operator = (posixtime);

   nanosecond::operator = (nanosecond);

}


constexpr  void time::set(posix_time posixtime, nanosecond nanosecond)
{

   raw_set(posixtime, nanosecond);

   normalize();

}


constexpr void time::set_null()
{

   raw_set({ posix_time_t{}, 0 }, { nanosecond_t{}, 0 });

}


constexpr class ::time time::raw_create(posix_time posixtime, nanosecond nanosecond)
{

   time time;

   time.raw_set(posixtime, nanosecond);

   return time;

}



constexpr  class ::time time::create(posix_time posixtime, nanosecond nanosecond)
{

   time time;

   time.set(posixtime, nanosecond);

   return time;

}


constexpr  class ::time time::create_null()
{

   time time;

   time.set_null();

   return time;

}


//inline bool time::is_pos_infinity() const
//{
//
//   return m_iSecond == ::numeric_info < decltype(m_iSecond) > ::maximum();
//
//}
//

constexpr bool time::is_infinite() const
{

   return m_iSecond == ::numeric_info < decltype(m_iSecond) > ::maximum();

}

constexpr bool time::is_null() const
{

   return m_iSecond == 0 && m_iNanosecond == 0;

}

//constexpr bool time::is_zero() const
//{
//
//   return m_iSecond < 0 || (m_iSecond == 0 && m_iNanosecond <= 0);
//
//}


constexpr  class ::time time::infinity()
{

   return {(::i64)I64_MAXIMUM,(::i64)0};

}


//inline class ::time time::pos_infinity()
//{
//
//   return {(::i64)I64_MAXIMUM, (::i64)0};
//
//}


//constexpr  class ::time time::zero()
//{
//
//   return {(::i64)0,(::i64) 0};
//
//}


constexpr posix_time time::GetTimeSpan() const
{

   return *this;

}


//constexpr  time::operator bool() const
//{
//
//   return m_iSecond != 0 || m_iNanosecond != 0;
//
//}


//CLASS_DECL_ACME class ::time random(const class ::time & d1, const class ::time & d2);



//inline class ::time time::wait() const
//{
//
//   return is_infinite() ? ::time::infinite() : ::wait(m_iSecond, m_iNanosecond);
//
//}


template < prototype_floating FLOATING >
class time operator * (FLOATING d, const class time & time)
{

   auto nanosecond = d * (time.m_iSecond * 1'000'000'000.0 + time.m_iNanosecond);

   return { e_raw, (::i64)(nanosecond / 1'000'000'000.0), (long)fmod(nanosecond, 1'000'000'000.0) };

}


template < prototype_integral INTEGRAL >
class time operator * (INTEGRAL i, const class time & time)
{

   auto nanosecond = i * (time.m_iSecond * 1'000'000'000 + time.m_iNanosecond);

   return { e_raw, (::i64)(nanosecond / 1'000'000'000), (long)(nanosecond % 1'000'000'000) };

}


//template < typename DURATION >
//inline ::wait integral_time < DURATION >::wait() const
//{
//
//   class time time(*this);
//
//   return time.integral_nanosecond().m_i32;
//
//}


constexpr bool time::timeout(const class time & time, const class time & timeNow)
{

   if (elapsed(timeNow) < time)
   {

      return false;

   }

   operator =(timeNow);

   return true;

}


inline class time time::remaining(const class time & time, const class time & timeNow)
{

   auto timeRemaining = time - elapsed(timeNow);

   return timeRemaining;

}





//constexpr struct ::timespec & copy(struct ::timespec & timespec, const class ::time & time)
//{
//
//   timespec.tv_sec = (decltype(timespec.tv_sec))time.m_iSecond;
//   timespec.tv_nsec = (decltype(timespec.tv_nsec))time.m_iNanosecond;
//
//   return timespec;
//
//}
//
//
//constexpr struct ::timespec & add(struct ::timespec & timespec1, const struct ::timespec & timespec2)
//{
//
//   add_second_nanosecond(timespec1.tv_sec, timespec1.tv_nsec, timespec2.tv_sec, timespec2.tv_nsec);
//
//   return timespec1;
//
//}
//
//
//constexpr struct ::timespec addition(const struct ::timespec & timespec1, const struct ::timespec & timespec2)
//{
//
//   timespec timespec = timespec1;
//
//   add_second_nanosecond(timespec.tv_sec, timespec.tv_nsec, timespec2.tv_sec, timespec2.tv_nsec);
//
//   return timespec;
//
//}
//
//
//constexpr struct ::timespec & subtract(struct ::timespec & timespec1, const struct ::timespec & timespec2)
//{
//
//   subtract_second_nanosecond(timespec1.tv_sec, timespec1.tv_nsec, timespec2.tv_sec, timespec2.tv_nsec);
//
//   return timespec1;
//
//}
//
//
//constexpr struct ::timespec subtraction(const struct ::timespec & timespec1, const struct ::timespec & timespec2)
//{
//
//   timespec timespec = timespec1;
//
//   return subtract(timespec, timespec2);
//
//}
//
//
//constexpr bool operator >(const struct ::timespec & timespec1, const struct ::timespec & timespec2)
//{
//
//   return timespec1.tv_sec > timespec2.tv_sec || (timespec1.tv_sec == timespec2.tv_sec && timespec1.tv_nsec > timespec2.tv_nsec);
//
//}
//


//DEFINE_COMPARISON_WITH_TIME(inline, integral_nanosecond)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_microsecond)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_millisecond)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_second)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_minute)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_hour)
//DEFINE_COMPARISON_WITH_TIME(inline, integral_day)
//
//
//DEFINE_COMPARISON_WITH_TIME(inline, floating_nanosecond)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_microsecond)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_millisecond)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_second)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_minute)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_hour)
//DEFINE_COMPARISON_WITH_TIME(inline, floating_day)





template < prototype_integral INTEGRAL >
constexpr class time nanosecond_time(INTEGRAL i) { return { (INTEGRAL)i / 1'000'000'000, (long)(i % 1'000'000'000) }; }
template < prototype_floating FLOATING >
constexpr class time nanosecond_time(FLOATING f) { return { (::i64)(f / 1'000'000'000.0), (long)(fmod(f, 1'000'000'000.0)) }; }
template < prototype_integral INTEGRAL >
constexpr class time microsecond_time(INTEGRAL i) { return { i / 1'000'000, (long)((i % 1'000'000) * 1'000) }; }
template < prototype_floating FLOATING >
constexpr class time microsecond_time(FLOATING f) { return { (::i64)(f / 1'000'000.0), (long)(fmod(f, 1'000'000.0) * 1'000.0) }; }
template < prototype_integral INTEGRAL >
constexpr class time millisecond_time(INTEGRAL i) { return { i / 1'000, (long)((i % 1'000) * 1'000'000) }; }
template < prototype_floating FLOATING >
constexpr class time millisecond_time(FLOATING f) { return { (::i64)(f / 1'000.0), (long)(fmod(f, 1'000.0) * 1'000'000.0) }; }
template < prototype_integral INTEGRAL >
constexpr class time second_time(INTEGRAL i) { return { i }; }
template < prototype_integral NUMERATOR, prototype_integral DENOMINATOR >
constexpr class time second_time(NUMERATOR numerator, DENOMINATOR denominator)
{
   return  
   { 
      (::i64) (numerator / denominator),
      (::i64) muldiv64((numerator % denominator), 1'000'000'000 , denominator)
   }; 
}
template < prototype_floating FLOATING >
constexpr class time second_time(FLOATING f) { return { (FLOATING)(f), (long)(fmod(f, 1.0) * 1'000'000'000.0) }; }
template < prototype_integral INTEGRAL >
constexpr class time minute_time(INTEGRAL i) { return { i * 60 }; }
template < prototype_floating FLOATING >
constexpr class time minute_time(FLOATING f) { return { (FLOATING)(f * 60.0), (long)(fmod(f * 60.0, 1.0) * 1'000'000'000.0) }; }
template < prototype_integral INTEGRAL >
constexpr class time hour_time(INTEGRAL i) { return { i * 3'600 }; }
template < prototype_floating FLOATING >
constexpr class time hour_time(FLOATING f) { return { (FLOATING)(f * 3'600.0), (long)(fmod(f * 3'600.0, 1.0) * 1'000'000'000.0) }; }
template < prototype_integral INTEGRAL >
constexpr class time day_time(INTEGRAL i) { return { i * 86'400 }; }
template < prototype_floating FLOATING >
constexpr class time day_time(FLOATING f) { return { (FLOATING)(f * 86'400.0), (long)(fmod(f * 86'400.0, 1.0) * 1'000'000'000.0) }; }




constexpr void time::normalize()
{

   m_iSecond += m_iNanosecond / SECOND_NANOS;

   m_iNanosecond %= SECOND_NANOS;

   ::i32 iSecondSign = ::numeric::sign(m_iSecond);

   ::i32 iNanosecondSign = ::numeric::sign(m_iNanosecond);

   if (iSecondSign == -iNanosecondSign && iSecondSign != 0)
   {

      m_iSecond -= iSecondSign;

      m_iNanosecond += iSecondSign * SECOND_NANOS;

   }

}











constexpr class ::time time::half() const
{

   auto nanosecond = (m_iSecond * 1'000'000'000 + m_iNanosecond);

   auto iSecond = (::i64)(nanosecond / 1'000'000'000);

   auto iNanosecond = (long)(nanosecond % 1'000'000'000);

   return { e_raw, iSecond, iNanosecond };

}



constexpr class ::time & time::operator %= (const class time & time)
{

   auto nanosecondThis = m_iSecond * 1'000'000'000 + m_iNanosecond;

   auto nanosecond = time.m_iSecond * 1'000'000'000 + time.m_iNanosecond;

   nanosecondThis %= nanosecond;

   m_iSecond = nanosecondThis / 1'000'000'000;

   m_iNanosecond = nanosecondThis % 1'000'000'000;

   return *this;

}


constexpr class ::time time::operator % (const class time & time) const
{

   class ::time timeResult(*this);

   timeResult %= time;

   return timeResult;

}


constexpr ::f64 time::operator / (const class time & time) const
{

   auto nanosecondThis = m_iSecond * 1'000'000'000 + m_iNanosecond;

   auto nanosecond = time.m_iSecond * 1'000'000'000 + time.m_iNanosecond;

   return (::f64)nanosecondThis / (::f64)nanosecond;

}




constexpr void time::set(::i64 i, enum_unit eunit)
{

   switch (eunit)
   {
   case unit_nanos:
      raw_set({ posix_time_t{}, i / (1000 * 1000 * 1000) }, { nanosecond_t{}, i % (1000 * 1000 * 1000) });
      break;
   case unit_micros:
      raw_set({ posix_time_t{},i / (1000 * 1000) }, { nanosecond_t{},(i / 1000) % (1000 * 1000 * 1000) });
      break;
   case unit_millis:
      raw_set({ posix_time_t{}, i / 1000 }, { nanosecond_t{},(i / (1000 * 1000)) % (1000 * 1000 * 1000) });
      break;
   case unit_seconds:
      raw_set({ posix_time_t{}, i }, { nanosecond_t{},0});
      break;
   case unit_minutes:
      raw_set({ posix_time_t{},i * 60 },{ nanosecond_t{},0});
      break;
   case unit_hours:
      raw_set({ posix_time_t{},i * 60 * 60 }, { nanosecond_t{}, 0 });
      break;
   default:
      throw_exception(error_bad_argument);

   };

}


namespace earth
{


   using time_shift_base = class ::time;

   class CLASS_DECL_ACME time_shift :
      public time_shift_base
   {
   public:


      constexpr time_shift() noexcept = default;
      constexpr time_shift(const time_shift &) noexcept = default;
      constexpr explicit time_shift(const time_shift_base & time) noexcept :
         time_shift_base(time)
      {
      }
      template < prototype_integer INTEGER1, prototype_integral INTEGRAL2 >
      constexpr explicit time_shift(INTEGER1 iSecond, INTEGRAL2 iNanosecond) noexcept :
         time_shift_base(iSecond, iNanosecond)
      {
      }

      constexpr time_shift & operator = (const time_shift &) noexcept = default;


   };


} // namespace earth






