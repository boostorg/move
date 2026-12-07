//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2014-2015. Distributed under the Boost
// Software License, Version 1.0. (See accompanying file
// LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/container for documentation.
//
//////////////////////////////////////////////////////////////////////////////
#ifndef BOOST_MOVE_DETAIL_ITERATOR_TO_RAW_POINTER_HPP
#define BOOST_MOVE_DETAIL_ITERATOR_TO_RAW_POINTER_HPP

#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif

#if defined(BOOST_HAS_PRAGMA_ONCE)
#  pragma once
#endif

#include <boost/move/detail/iterator_traits.hpp>
#include <boost/move/detail/to_raw_pointer.hpp>
#include <boost/move/detail/pointer_element.hpp>
#include <boost/move/detail/addressof.hpp>
#include <boost/move/detail/meta_utils.hpp>

namespace boost {

template <class It>
class move_iterator;

namespace movelib {
namespace detail {

template <class T>
BOOST_MOVE_FORCEINLINE T* iterator_to_pointer(T* i)
{  return i; }

template <class Iterator>
inline typename boost::movelib::iterator_traits<Iterator>::pointer
   iterator_to_pointer(const Iterator &i)
{  return i.operator->();  }

template <class Iterator>
struct iterator_to_element_ptr
{
   typedef typename boost::movelib::iterator_traits<Iterator>::pointer  pointer;
   typedef typename boost::movelib::pointer_element<pointer>::type      element_type;
   typedef element_type* type;
};

}  //namespace detail {

template <class Iterator>
inline typename boost::movelib::detail::iterator_to_element_ptr<Iterator>::type
   iterator_to_raw_pointer(const Iterator &i)
{
   return ::boost::movelib::to_raw_pointer
      (  ::boost::movelib::detail::iterator_to_pointer(i)   );
}

//move_iterator<It>::pointer is It, so the element type can't be obtained from it
template <class Iterator>
inline typename boost::movelib::detail::iterator_to_element_ptr<Iterator>::type
   iterator_to_raw_pointer(const ::boost::move_iterator<Iterator> &i)
{
   return ::boost::movelib::iterator_to_raw_pointer(i.base());
}

/// @cond

//Internal: the sort and merge algorithms run with a raw pointer when the iterator is
//contiguous (see is_contiguous_iterator). Then the user iterator and the raw pointer of
//the internal buffer are the same type, and the algorithms instantiate less functions.
//
//"first" converts the first position of a range that is not empty. The other positions
//are obtained adding the distance to it, so the past-the-end iterator is never dereferenced.
template<class Iterator, bool = is_contiguous_iterator<Iterator>::value>
struct unwrap_contiguous_iterator
{
   typedef Iterator type;

   BOOST_MOVE_FORCEINLINE static type first(const Iterator &i)
   {  return i;  }
};

//A C++20 contiguous iterator needs no "pointer" member and no operator->, so the element
//type comes from "reference" and the address from the referenced element.
template<class Iterator>
struct unwrap_contiguous_iterator<Iterator, true>
{
   typedef typename boost::move_detail::remove_reference
      <typename boost::movelib::iterator_traits<Iterator>::reference>::type* type;

   BOOST_MOVE_FORCEINLINE static type first(const Iterator &i)
   {  return ::boost::move_detail::addressof(*i);  }
};

/// @endcond

}  //namespace movelib {
}  //namespace boost {

#endif   //#ifndef BOOST_MOVE_DETAIL_ITERATOR_TO_RAW_POINTER_HPP
