//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////

//! \file

#ifndef BOOST_MOVE_DETAIL_ITERATOR_UTILS_HPP
#define BOOST_MOVE_DETAIL_ITERATOR_UTILS_HPP

#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif
#
#if defined(BOOST_HAS_PRAGMA_ONCE)
#  pragma once
#endif

#include <boost/move/detail/iterator_traits.hpp>
#include <boost/move/detail/meta_utils_core.hpp>

//Iterator functions similar to std::advance, std::distance and std::next.
//They do not include <iterator>. The overload is selected with the traversal
//level of the iterator (see boost::movelib::is_input_or_better_iterator):
//the iterator_concept member is used before iterator_category, a tag derived
//from a standard tag has the traversal of its base, and the categories of
//Boost.Iterator iterators give their traversal.

namespace boost {
namespace movelib {

////////////////////////////////////////
//    iterator_advance
////////////////////////////////////////

//Iterators that are not bidirectional: n must not be negative
template<class InputIt>
inline typename ::boost::move_detail::enable_if_c
   < !is_bidirectional_or_better_iterator<InputIt>::value, void >::type
   iterator_advance(InputIt& it, typename iter_difference<InputIt>::type n)
{
   while(n--)
      ++it;
}

template<class BidirIt>
inline typename ::boost::move_detail::enable_if_c
   < is_bidirectional_iterator<BidirIt>::value, void >::type
   iterator_advance(BidirIt& it, typename iter_difference<BidirIt>::type n)
{
   for (; 0 < n; --n)
      ++it;
   for (; n < 0; ++n)
      --it;
}

template<class RandIt, class Distance>
inline typename ::boost::move_detail::enable_if_c
   < is_random_access_or_better_iterator<RandIt>::value, void >::type
   iterator_advance(RandIt& it, Distance n)
{
   it += n;
}

//Only random access iterators: the cost is constant
template<class RandIt, class Distance>
inline typename ::boost::move_detail::enable_if_c
   < is_random_access_or_better_iterator<RandIt>::value, RandIt >::type
   make_iterator_advance(RandIt it, Distance n)
{
   (iterator_advance)(it, n);
   return it;
}

template<class It>
inline void iterator_uadvance(It& it, typename iter_size<It>::type n)
{
   (iterator_advance)(it, (typename iter_difference<It>::type)n);
}

template<class It>
inline It make_iterator_uadvance(It it, typename iter_size<It>::type n)
{
   (iterator_uadvance)(it, n);
   return it;
}

////////////////////////////////////////
//    iterator_distance
////////////////////////////////////////

template<class InputIt>
inline typename ::boost::move_detail::enable_if_c
   < !is_random_access_or_better_iterator<InputIt>::value
   , typename iter_difference<InputIt>::type >::type
   iterator_distance(InputIt first, InputIt last)
{
   typename iter_difference<InputIt>::type off = 0;
   while(first != last){
      ++off;
      ++first;
   }
   return off;
}

template<class RandIt>
inline typename ::boost::move_detail::enable_if_c
   < is_random_access_or_better_iterator<RandIt>::value
   , typename iter_difference<RandIt>::type >::type
   iterator_distance(RandIt first, RandIt last)
{
   typename iter_difference<RandIt>::type off = last - first;
   return off;
}

template<class It>
inline typename iter_size<It>::type
   iterator_udistance(It first, It last)
{
   return (typename iter_size<It>::type)(iterator_distance)(first, last);
}

////////////////////////////////////////
//    iterator_next
////////////////////////////////////////

template<class InputIt>
inline InputIt iterator_next(InputIt it, typename iter_difference<InputIt>::type n)
{
   (iterator_advance)(it, n);
   return it;
}

template<class InputIt>
inline InputIt iterator_unext(InputIt it, typename iter_size<InputIt>::type n)
{
   (iterator_uadvance)(it, n);
   return it;
}

}  //namespace movelib {
}  //namespace boost {

#endif   //#ifndef BOOST_MOVE_DETAIL_ITERATOR_UTILS_HPP
