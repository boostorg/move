/////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga  2014-2014
//
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
/////////////////////////////////////////////////////////////////////////////

#ifndef BOOST_MOVE_DETAIL_REVERSE_ITERATOR_HPP
#define BOOST_MOVE_DETAIL_REVERSE_ITERATOR_HPP

#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif

#if defined(BOOST_HAS_PRAGMA_ONCE)
#  pragma once
#endif

#include <boost/move/detail/config_begin.hpp>
#include <boost/move/detail/iterator_traits.hpp>
#include <boost/move/detail/meta_utils.hpp>

namespace boost {
namespace movelib {

template<class I>
inline typename iterator_traits<I>::pointer iterator_arrow_result(const I &i)
{  return i.operator->();  }

template<class T>
BOOST_MOVE_FORCEINLINE T * iterator_arrow_result(T *p)
{  return p;   }

//A reversed range is not contiguous: as std::reverse_iterator, a contiguous category
//is changed to std::random_access_iterator_tag. Else is_contiguous_iterator would be
//true and the algorithms would use the reversed range as a forward pointer range.
template<class Category>
struct reverse_iterator_category
{
   static const bool is_contiguous = sizeof(iter_detail::is_contiguous_tag
      (static_cast<Category*>(BOOST_NULLPTR))) == sizeof(iter_detail::yes_type);
   typedef typename boost::move_detail::if_c
      <is_contiguous, std::random_access_iterator_tag, Category>::type type;
};

template<class It>
class reverse_iterator
{
   public:
   typedef typename boost::movelib::iterator_traits<It>::pointer             pointer;
   typedef typename boost::movelib::iterator_traits<It>::reference           reference;
   typedef typename boost::movelib::iterator_traits<It>::difference_type     difference_type;
   typedef typename reverse_iterator_category
      <typename boost::movelib::iterator_traits<It>::iterator_category>::type iterator_category;
   typedef typename boost::movelib::iterator_traits<It>::value_type          value_type;


   typedef It iterator_type;

   inline reverse_iterator()
      : m_current()  //Value initialization to achieve "null iterators" (N3644)
   {}

   inline explicit reverse_iterator(It r)
      : m_current(r)
   {}

   //Implicit copy operations: keeps the iterator trivially copyable (passed in registers)

   template<class OtherIt>
   inline
      reverse_iterator( const reverse_iterator<OtherIt>& r
                      , typename boost::move_detail::enable_if_convertible<OtherIt, It>::type* = BOOST_NULLPTR
                   )
      : m_current(r.base())
   {}

   template<class OtherIt>
   inline typename boost::move_detail::enable_if_convertible<OtherIt, It, reverse_iterator &>::type
         operator=( const reverse_iterator<OtherIt>& r)
   {  m_current = r.base();   return *this;  }

   inline It base() const
   {  return m_current;  }

   inline reference operator*() const
   {
      It temp(m_current);
      --temp;
      return *temp;
   }

   inline pointer operator->() const
   {
      It temp(m_current);
      --temp;
      return (iterator_arrow_result)(temp);
   }

   inline reference operator[](difference_type off) const
   {
      return this->m_current[difference_type(-off - 1)];
   }

   inline reverse_iterator& operator++()
   {
      --m_current;
      return *this;
   }

   inline reverse_iterator operator++(int)
   {
      reverse_iterator temp((*this));
      --m_current;
      return temp;
   }

   inline reverse_iterator& operator--()
   {
      ++m_current;
      return *this;
   }

   inline reverse_iterator operator--(int)
   {
      reverse_iterator temp((*this));
      ++m_current;
      return temp;
   }

   inline friend bool operator==(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current == r.m_current;  }

   inline friend bool operator!=(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current != r.m_current;  }

   inline friend bool operator<(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current > r.m_current;  }

   inline friend bool operator<=(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current >= r.m_current;  }

   inline friend bool operator>(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current < r.m_current;  }

   inline friend bool operator>=(const reverse_iterator& l, const reverse_iterator& r)
   {  return l.m_current <= r.m_current;  }

   inline reverse_iterator& operator+=(difference_type off)
   {  m_current -= off; return *this;  }

   inline reverse_iterator& operator-=(difference_type off)
   {  m_current += off; return *this;  }

   inline friend reverse_iterator operator+(reverse_iterator l, difference_type off)
   {  return (l += off);  }

   inline friend reverse_iterator operator+(difference_type off, reverse_iterator r)
   {  return (r += off);   }

   inline friend reverse_iterator operator-(reverse_iterator l, difference_type off)
   {  return (l-= off);  }

   inline friend difference_type operator-(const reverse_iterator& l, const reverse_iterator& r)
   {  return r.m_current - l.m_current;  }

   private:
   It m_current;   // the wrapped iterator
};

//! The type that make_reverse_iterator returns for an Iterator: reverse_iterator<Iterator>,
//! or It if Iterator is reverse_iterator<It>.
template<class Iterator>
struct make_reverse_iterator_type
{  typedef reverse_iterator<Iterator> type;  };

template<class It>
struct make_reverse_iterator_type< reverse_iterator<It> >
{  typedef It type;  };

template< class Iterator >
inline reverse_iterator<Iterator> make_reverse_iterator( Iterator i )
{  return reverse_iterator<Iterator>(i);  }

//! Reversing a reverse_iterator gives back the wrapped iterator, as
//! reverse_iterator<reverse_iterator<It> >(r) is equivalent to r.base().
//! The algorithms that reverse a range twice then instantiate the same
//! functions that the forward algorithms instantiate.
template< class It >
inline It make_reverse_iterator( reverse_iterator<It> r )
{  return r.base();  }

} //namespace movelib {
} //namespace boost {

#include <boost/move/detail/config_end.hpp>

#endif //BOOST_MOVE_DETAIL_REVERSE_ITERATOR_HPP
