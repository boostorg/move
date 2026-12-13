//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2022-2022.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////
#ifndef BOOST_MOVE_DETAIL_SEARCH_HPP
#define BOOST_MOVE_DETAIL_SEARCH_HPP

#include <boost/move/detail/iterator_traits.hpp>

#if defined(BOOST_CLANG) || (defined(BOOST_GCC) && (BOOST_GCC >= 40600))
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-conversion"
#endif

namespace boost {
namespace movelib {

template <class RandIt, class T, class Compare>
RandIt lower_bound
   (RandIt first, const RandIt last, const T& key, Compare comp)
{
   typedef typename iter_size<RandIt>::type size_type;
   size_type len = size_type(last - first);
   RandIt middle;

   while (len) {
      const size_type step = size_type(len >> 1);
      middle = first;
      middle += step;

      if (comp(*middle, key)) {
         first = ++middle;
         len = size_type(len - (step + 1));
      }
      else{
         len = step;
      }
   }
   return first;
}

template <class RandIt, class T, class Compare>
RandIt upper_bound
   (RandIt first, const RandIt last, const T& key, Compare comp)
{
   typedef typename iter_size<RandIt>::type size_type;
   size_type len = size_type(last - first);
   RandIt middle;

   while (len) {
      const size_type step = size_type(len >> 1);
      middle = first;
      middle += step;

      if (!comp(key, *middle)) {
         first = ++middle;
         len = size_type(len - (step + 1));
      }
      else{
         len = step;
      }
   }
   return first;
}


//First element of [first, last) that is greater than "key". Tries exponential
//probe to limit the range and a binary search to find the right key position.
//Useful when the element is expected to be close to "first".
template <class RandIt, class T, class Compare>
RandIt gallop_upper_bound
   (RandIt first, const RandIt last, const T& key, Compare comp)
{
   typedef typename iter_size<RandIt>::type size_type;
   size_type const len = size_type(last - first);
   size_type prev = 0u, step = 1u;

   while(step < len && !comp(key, first[step])){
      prev = step;
      step = size_type(step*2u);
   }
   if(step > len){
      step = len;
   }
   //first[prev] was already found not greater than "key" (if prev is not 0)
   return boost::movelib::upper_bound(first+size_type(prev + (prev != 0u)), first+step, key, comp);
}

//First element of [first, last) that is not less than "key" (as lower_bound).
//Hwang-Lin probe: each comparison with first[stride-1] skips "stride" elements
//until the element is found to be in the probed block, which is then binary
//searched. If "key" is expected at a distance d from "first", the cost is
//about d/stride + log2(stride) comparisons. "stride" must be at least 1.
template <class RandIt, class T, class Compare>
RandIt hwang_lin_lower_bound
   (RandIt first, const RandIt last, const T& key, Compare comp
   , typename iter_size<RandIt>::type const stride)
{
   typedef typename iter_size<RandIt>::type size_type;
   size_type len = size_type(last - first);

   while(stride < len){
      RandIt const probe = first + size_type(stride - 1u);
      if(!comp(*probe, key)){
         return boost::movelib::lower_bound(first, probe, key, comp);
      }
      first = probe + 1;
      len = size_type(len - stride);
   }
   return boost::movelib::lower_bound(first, last, key, comp);
}

//First element of [first, last) that is greater than "key" (as upper_bound).
//The mirror image of hwang_lin_lower_bound: it probes back from "last", so it
//is useful when the element is expected to be close to "last".
template <class RandIt, class T, class Compare>
RandIt hwang_lin_upper_bound
   (const RandIt first, RandIt last, const T& key, Compare comp
   , typename iter_size<RandIt>::type const stride)
{
   typedef typename iter_size<RandIt>::type size_type;
   size_type len = size_type(last - first);

   while(stride < len){
      RandIt const probe = last - stride;
      if(!comp(key, *probe)){
         return boost::movelib::upper_bound(probe + 1, last, key, comp);
      }
      last = probe;
      len = size_type(len - stride);
   }
   return boost::movelib::upper_bound(first, last, key, comp);
}

}  //namespace movelib {
}  //namespace boost {

#if defined(BOOST_CLANG) || (defined(BOOST_GCC) && (BOOST_GCC >= 40600))
#pragma GCC diagnostic pop
#endif

#endif   //#define BOOST_MOVE_DETAIL_SEARCH_HPP
