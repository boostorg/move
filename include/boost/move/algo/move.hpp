//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2012-2016.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////

//! \file

#ifndef BOOST_MOVE_ALGO_MOVE_HPP
#define BOOST_MOVE_ALGO_MOVE_HPP

#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif
#
#if defined(BOOST_HAS_PRAGMA_ONCE)
#  pragma once
#endif

#include <boost/move/detail/config_begin.hpp>

#include <boost/move/utility_core.hpp>
#include <boost/move/detail/iterator_traits.hpp>
#include <boost/move/detail/iterator_to_raw_pointer.hpp>
#include <boost/move/detail/addressof.hpp>
#include <boost/move/detail/placement_new.hpp>
#include <boost/move/detail/type_traits.hpp>
#include <boost/move/detail/reverse_iterator.hpp>
#include <cstring>   //memmove
#if defined(BOOST_MOVE_USE_STANDARD_LIBRARY_MOVE)
#include <algorithm>
#endif

namespace boost {

/// @cond

namespace move_detail {

template<class T>
inline T* memmove_range(const T* f, const T* l, T* r)
{
   const std::size_t n = static_cast<std::size_t>(l - f);
   if (n){
      //void pointers: T can be trivially copyable but not trivially assignable
      //(uninitialized copy), which some compilers warn about (-Wclass-memaccess)
      std::memmove(static_cast<void*>(r), static_cast<const void*>(f), n*sizeof(T));
   }
   return r + n;
}

//Assignment of ranges with memmove. A range of one element can be a base class
//subobject whose tail padding holds members of the derived class: memmove would
//overwrite them, so that element is assigned (as libstdc++ does, GCC PR 108846).
//A range of two or more elements is an array, whose elements are complete objects.
template<class T>
inline T* memmove_copy_assign(const T* f, const T* l, T* r)
{
   if (BOOST_UNLIKELY(l - f == 1)){
      *r = *f;
      return r + 1;
   }
   return ::boost::move_detail::memmove_range<T>(f, l, r);
}

template<class T>
inline T* memmove_move_assign(T* f, T* l, T* r)
{
   if (BOOST_UNLIKELY(l - f == 1)){
      *r = ::boost::move(*f);
      return r + 1;
   }
   return ::boost::move_detail::memmove_range<T>(f, l, r);
}

template<class T>
inline T* memmove_move_assign_backward(T* f, T* l, T* r)
{
   T* const d = r - (l - f);
   if (BOOST_UNLIKELY(l - f == 1)){
      *d = ::boost::move(*f);
   }
   else{
      ::boost::move_detail::memmove_range<T>(f, l, d);
   }
   return d;
}

}  //namespace move_detail {

/// @endcond

//////////////////////////////////////////////////////////////////////////////
//
//                               move
//
//////////////////////////////////////////////////////////////////////////////

#if !defined(BOOST_MOVE_USE_STANDARD_LIBRARY_MOVE)

   //! <b>Effects</b>: Moves elements in the range [f,l) into the range [result,result + (l -
   //!   f)) starting from f and proceeding to l. For each non-negative integer n < (l-f),
   //!   performs *(result + n) = ::boost::move (*(f + n)).
   //!
   //! <b>Returns</b>: result + (l - f).
   //!
   //! <b>Requires</b>: result shall not be in the range [f,l).
   //!
   //! <b>Complexity</b>: Exactly l - f move assignments.
   template <typename I, // I models InputIterator
            typename O> // O models OutputIterator
   O move(I f, I l, O result)
   {
      while (f != l) {
         *result = ::boost::move(*f);
         ++f; ++result;
      }
      return result;
   }

   /// @cond

   template<class T>
   inline typename ::boost::move_detail::enable_if_c
      < ::boost::move_detail::is_memmove_move_assignable<T>::value, T*>::type
      move(T* f, T* l, T* result)
   {  return ::boost::move_detail::memmove_move_assign<T>(f, l, result);  }

   //Moving forward through reverse iterators is moving backward through the base pointers
   template<class T>
   inline typename ::boost::move_detail::enable_if_c
      < ::boost::move_detail::is_memmove_move_assignable<T>::value, ::boost::movelib::reverse_iterator<T*> >::type
      move( ::boost::movelib::reverse_iterator<T*> f, ::boost::movelib::reverse_iterator<T*> l
          , ::boost::movelib::reverse_iterator<T*> result)
   {
      return ::boost::movelib::reverse_iterator<T*>
         (::boost::move_detail::memmove_move_assign_backward<T>(l.base(), f.base(), result.base()));
   }

   /// @endcond

   //////////////////////////////////////////////////////////////////////////////
   //
   //                               move_backward
   //
   //////////////////////////////////////////////////////////////////////////////

   //! <b>Effects</b>: Moves elements in the range [f,l) into the range
   //!   [result - (l-f),result) starting from l - 1 and proceeding to
   //!   f. For each positive integer n <= (l - f),
   //!   performs *(result - n) = ::boost::move(*(l - n)).
   //!
   //! <b>Requires</b>: result shall not be in the range (f,l].
   //!
   //! <b>Returns</b>: result - (l - f).
   //!
   //! <b>Complexity</b>: Exactly l - f move assignments.
   template <typename I, // I models BidirectionalIterator
   typename O> // O models BidirectionalIterator
   O move_backward(I f, I l, O result)
   {
      while (f != l) {
         --l; --result;
         *result = ::boost::move(*l);
      }
      return result;
   }

   /// @cond

   template<class T>
   inline typename ::boost::move_detail::enable_if_c
      < ::boost::move_detail::is_memmove_move_assignable<T>::value, T*>::type
      move_backward(T* f, T* l, T* result)
   {  return ::boost::move_detail::memmove_move_assign_backward<T>(f, l, result);  }

   //Moving backward through reverse iterators is moving forward through the base pointers
   template<class T>
   inline typename ::boost::move_detail::enable_if_c
      < ::boost::move_detail::is_memmove_move_assignable<T>::value, ::boost::movelib::reverse_iterator<T*> >::type
      move_backward( ::boost::movelib::reverse_iterator<T*> f, ::boost::movelib::reverse_iterator<T*> l
                   , ::boost::movelib::reverse_iterator<T*> result)
   {
      return ::boost::movelib::reverse_iterator<T*>
         (::boost::move_detail::memmove_move_assign<T>(l.base(), f.base(), result.base()));
   }

   /// @endcond

#else

   using ::std::move_backward;

#endif   // !defined(BOOST_MOVE_USE_STANDARD_LIBRARY_MOVE)

//////////////////////////////////////////////////////////////////////////////
//
//                               uninitialized_move
//
//////////////////////////////////////////////////////////////////////////////

//! <b>Effects</b>:
//!   \code
//!   for (; f != l; ++r, ++f)
//!      new (static_cast<void*>(&*r))
//!         typename iterator_traits<F>::value_type(boost::move(*f));
//!   \endcode
//!
//! <b>Returns</b>: r
template
   <typename I, // I models InputIterator
    typename F> // F models ForwardIterator
F uninitialized_move(I f, I l, F r)
{
   typedef typename boost::movelib::iterator_traits<F>::value_type value_type;

   F back = r;
   BOOST_MOVE_TRY{
      while (f != l) {
         void * const addr = static_cast<void*>(::boost::move_detail::addressof(*r));
         ::new(addr, boost_move_new_t()) value_type(::boost::move(*f));
         ++f; ++r;
      }
   }
   BOOST_MOVE_CATCH(...){
      for (; back != r; ++back){
         ::boost::move_detail::addressof(*back)->~value_type();
      }
      BOOST_MOVE_RETHROW;
   }
   BOOST_MOVE_CATCH_END
   return r;
}

/// @cond

template<class T>
inline typename ::boost::move_detail::enable_if_c
   < ::boost::move_detail::is_memmove_move_constructible<T>::value, T*>::type
   uninitialized_move(T* f, T* l, T* r)
{  return ::boost::move_detail::memmove_range<T>(f, l, r);  }


/// @endcond

}  //namespace boost {

#include <boost/move/detail/config_end.hpp>

#endif //#ifndef BOOST_MOVE_ALGO_MOVE_HPP
