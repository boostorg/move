//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2014-2014.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////

//! \file

#ifndef BOOST_MOVE_DETAIL_ITERATOR_TRAITS_HPP
#define BOOST_MOVE_DETAIL_ITERATOR_TRAITS_HPP

#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif
#
#if defined(BOOST_HAS_PRAGMA_ONCE)
#  pragma once
#endif

#include <cstddef>
#include <boost/move/detail/type_traits.hpp>

#include <boost/move/detail/std_ns_begin.hpp>

BOOST_MOVE_STD_NS_BEG

struct input_iterator_tag;
struct forward_iterator_tag;
struct bidirectional_iterator_tag;
struct random_access_iterator_tag;
struct output_iterator_tag;

template<class Iterator>
struct iterator_traits;

//Declare it only if the standard library defines it (libstdc++ >= 10, libc++ >= 10)
#if (  (defined(BOOST_GNU_STDLIB) && defined(_GLIBCXX_RELEASE) && (_GLIBCXX_RELEASE >= 10) && (__cplusplus > 201703L))\
    || (defined(_LIBCPP_VERSION) && (_LIBCPP_VERSION >= 10000) && (_LIBCPP_STD_VER > 17))\
    || (defined(BOOST_DINKUMWARE_STDLIB) && defined(__cpp_lib_concepts))\
    || (!defined(BOOST_GNU_STDLIB) && !defined(_LIBCPP_VERSION) && !defined(BOOST_DINKUMWARE_STDLIB) && (__cplusplus >= 202002L))\
    )
#  define BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG
struct contiguous_iterator_tag;

#endif

BOOST_MOVE_STD_NS_END

//The primary std::iterator_traits can be tested with a type that is not an iterator:
//it has no members, instead of giving a hard error. Before C++17 this depends on the
//standard library.
//C++03 is not included as the value type of these iterators is obtained with decltype
#if   (BOOST_CXX_VERSION >= 201703L)\
   || (defined(_LIBCPP_VERSION) && (BOOST_CXX_VERSION >= 201103L))\
   || (defined(BOOST_LIBSTDCXX_VERSION) && (BOOST_LIBSTDCXX_VERSION >= 50000) && (BOOST_CXX_VERSION >= 201103L))\
   || (defined(BOOST_DINKUMWARE_STDLIB) && defined(_MSC_VER) && (_MSC_VER >= 1900))
#  define BOOST_MOVE_HAS_SFINAE_FRIENDLY_STD_ITERATOR_TRAITS
#endif

#include <boost/move/detail/std_ns_end.hpp>

//Boost.Iterator traversal tags. The categories of Boost.Iterator iterators
//(iterator_category_with_traversal) derive from a standard tag and from a
//traversal tag that can be stronger than the standard tag.
namespace boost{  namespace iterators{

struct single_pass_traversal_tag;
struct forward_traversal_tag;
struct bidirectional_traversal_tag;
struct random_access_traversal_tag;

}} //namespace boost::iterators

namespace boost{  namespace movelib{

//! Iterators use this tag as "iterator_concept" to be detected by is_contiguous_iterator
//! in any C++ standard mode.
//!
//! If the standard library defines std::contiguous_iterator_tag, it is a typedef of
//! std::contiguous_iterator_tag. Otherwise it is an empty class (not derived from
//! std::random_access_iterator_tag, to avoid including <iterator>).
#if defined(BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG)
typedef std::contiguous_iterator_tag contiguous_iterator_tag;
#else
struct contiguous_iterator_tag {};
#endif

namespace iter_detail {

typedef char yes_type;
struct no_type { char dummy[2]; };

template<class T>
struct type_tag {};

#define BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(NAME)   template<class T>   struct has_##NAME   {      template<class U> static yes_type test(type_tag<typename U::NAME>*);      template<class U> static no_type  test(...);      static const bool value = sizeof(test<T>(BOOST_NULLPTR)) == sizeof(yes_type);   };//

BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(value_type)
BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(difference_type)
BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(pointer)
BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(reference)
BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(iterator_category)
BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE(iterator_concept)

#undef BOOST_MOVE_ITER_DETAIL_HAS_MEMBER_TYPE

//An iterator without member types (e.g. C++20 std::common_iterator) obtains them from
//a std::iterator_traits specialization. The header that defines that specialization
//also defines std::iterator_traits, so the forward declaration is complete when used.
//
//The traits are SFINAE-friendly
template<class Iterator, bool = ::boost::move_detail::is_class_or_union<Iterator>::value>
struct std_iter_traits
   : std::iterator_traits<Iterator>
{};

template<class Iterator>
struct std_iter_traits<Iterator, false>
{};

template<class Iterator, bool = has_difference_type<std_iter_traits<Iterator> >::value>
struct std_iter_difference
{
   typedef typename std_iter_traits<Iterator>::difference_type type;
};

template<class Iterator>
struct std_iter_difference<Iterator, false>
{};

template<class Iterator, bool = has_iterator_category<std_iter_traits<Iterator> >::value>
struct std_iter_category
{
   typedef typename std_iter_traits<Iterator>::iterator_category type;
};

template<class Iterator>
struct std_iter_category<Iterator, false>
{};

template<class Iterator, bool = has_value_type<Iterator>::value, bool = has_difference_type<Iterator>::value>
struct iter_difference_impl
{
   typedef typename Iterator::difference_type type;
};

template<class Iterator, bool HasDifferenceType>
struct iter_difference_impl<Iterator, false, HasDifferenceType>
   : std_iter_difference<Iterator>
{};

template<class Iterator>
struct iter_difference_impl<Iterator, true, false>
{};

template<class Iterator, bool = has_value_type<Iterator>::value>
struct iter_value_impl
{
   typedef typename Iterator::value_type type;
};

#if !defined(BOOST_NO_CXX11_DECLTYPE)
//Equivalent to std::declval<T&>(), only used in unevaluated operands
template<class T>
T& iter_lvalue_declval() BOOST_NOEXCEPT;
#endif

//An iterator without a member value_type (e.g. C++20 std::common_iterator) obtains it
//from the type returned by operator*. If Iterator is not dereferenceable, there is no
//"type" member, so that a deduction guide or an overload that uses iter_value<int>
//is discarded instead of giving a hard error.
#if !defined(BOOST_NO_CXX11_DECLTYPE) && !defined(BOOST_NO_SFINAE_EXPR)

template<class Iterator, class = void>
struct iter_value_impl_deref
{};

template<class Iterator>
struct iter_value_impl_deref
   < Iterator
   , typename ::boost::move_detail::voider<decltype(*iter_lvalue_declval<Iterator>())>::type>
{
   typedef typename ::boost::move_detail::remove_cvref
      <decltype(*iter_lvalue_declval<Iterator>())>::type type;
};

template<class Iterator>
struct iter_value_impl<Iterator, false>
   : iter_value_impl_deref<Iterator>
{};

#else

template<class Iterator>
struct iter_value_impl<Iterator, false>
{};

#endif

//C++20: if Iterator does not define "pointer", it is the type returned by operator->
//(void if there is no operator->). Without decltype, it is always void.
template<class Iterator, bool = has_pointer<Iterator>::value>
struct iter_pointer
{
   typedef typename Iterator::pointer type;
};

#if !defined(BOOST_NO_CXX11_DECLTYPE) && !defined(BOOST_NO_SFINAE_EXPR)

template<class Iterator, class = void>
struct iter_pointer_arrow
{
   typedef void type;
};

template<class Iterator>
struct iter_pointer_arrow
   < Iterator
   , typename ::boost::move_detail::voider<decltype(iter_lvalue_declval<Iterator>().operator->())>::type>
{
   typedef decltype(iter_lvalue_declval<Iterator>().operator->()) type;
};

template<class Iterator>
struct iter_pointer<Iterator, false>
   : iter_pointer_arrow<Iterator>
{};

#else

template<class Iterator>
struct iter_pointer<Iterator, false>
{
   typedef void type;
};

#endif

//C++20: "reference" is iter_reference_t if Iterator does not define it
template<class Iterator, bool = has_reference<Iterator>::value>
struct iter_reference
{
   typedef typename Iterator::reference type;
};

template<class Iterator>
struct iter_reference<Iterator, false>
{
   #if !defined(BOOST_NO_CXX11_DECLTYPE)
   typedef decltype(*iter_lvalue_declval<Iterator>()) type;
   #else
   typedef typename Iterator::value_type &type;
   #endif
};

//contiguous_iterator_tag can be incomplete (forward declared std::contiguous_iterator_tag):
//the conversion from a tag pointer only needs the complete type of the tag that is tested.
yes_type is_contiguous_tag(contiguous_iterator_tag*);
no_type  is_contiguous_tag(...);

//C++20: an iterator that defines iterator_concept, but no iterator_category. The category is
//obtained from the concept, as std::iterator_traits does for usual iterators: a contiguous
//concept is a random access category, and an iterator whose reference is not a reference
//type (a proxy) is only an input iterator.
template<class Concept, class Reference
        , bool = sizeof(is_contiguous_tag(static_cast<Concept*>(BOOST_NULLPTR))) == sizeof(yes_type)
        , bool = ::boost::move_detail::is_reference<Reference>::value>
struct concept_to_category
{
   typedef std::random_access_iterator_tag type;
};

template<class Concept, class Reference>
struct concept_to_category<Concept, Reference, false, true>
{
   typedef Concept type;
};

template<class Concept, class Reference, bool IsContiguous>
struct concept_to_category<Concept, Reference, IsContiguous, false>
{
   typedef std::input_iterator_tag type;
};

template<class Iterator, bool = has_iterator_concept<Iterator>::value && has_difference_type<Iterator>::value>
struct concept_iter_category
{
   typedef typename concept_to_category
      < typename Iterator::iterator_concept
      , typename iter_reference<Iterator>::type>::type type;
};

template<class Iterator>
struct concept_iter_category<Iterator, false>
{};

template<class Iterator, bool = has_iterator_concept<Iterator>::value && has_difference_type<Iterator>::value>
struct concept_iter_traits
{
   typedef typename Iterator::difference_type                  difference_type;
   typedef typename Iterator::value_type                       value_type;
   typedef typename iter_pointer<Iterator>::type               pointer;
   typedef typename iter_reference<Iterator>::type             reference;
   typedef typename concept_iter_category<Iterator>::type      iterator_category;
};

template<class Iterator>
struct concept_iter_traits<Iterator, false>
{};

template<class Iterator, bool = has_value_type<Iterator>::value, bool = has_iterator_category<Iterator>::value>
struct iter_category_impl
{
   typedef typename Iterator::iterator_category type;
};

template<class Iterator, bool HasIteratorCategory>
struct iter_category_impl<Iterator, false, HasIteratorCategory>
   : std_iter_category<Iterator>
{};

//A value_type, but no iterator_category: an iterator only if it defines iterator_concept
template<class Iterator>
struct iter_category_impl<Iterator, true, false>
   : concept_iter_category<Iterator>
{};

template<class Iterator, bool = has_value_type<Iterator>::value
        , bool = has_difference_type<Iterator>::value && has_iterator_category<Iterator>::value>
struct iterator_traits_impl
{
   typedef typename Iterator::difference_type            difference_type;
   typedef typename Iterator::value_type                 value_type;
   typedef typename iter_pointer<Iterator>::type         pointer;
   typedef typename iter_reference<Iterator>::type       reference;
   typedef typename Iterator::iterator_category          iterator_category;
};

template<class Iterator, bool IsIterator>
struct iterator_traits_impl<Iterator, false, IsIterator>
   : std_iter_traits<Iterator>
{};

//A value_type, but no difference_type or iterator_category: an iterator only if it
//defines iterator_concept and difference_type
template<class Iterator>
struct iterator_traits_impl<Iterator, true, false>
   : concept_iter_traits<Iterator>
{};

//An iterator without member types (e.g. C++20 std::common_iterator) can be described by
//a std::iterator_traits specialization. Its iterator_concept (or iterator_category) is
//read directly, without deriving from std::iterator_traits: if std::iterator_traits is not
//defined in this translation unit (<iterator> is not included), it is an incomplete type
//and the test fails without an error. A type that has a std::iterator_traits specialization
//is declared with it, so the result does not depend on the point of use. If the primary
//std::iterator_traits of a class without member types can give a hard error, these
//iterators have no traversal (void). Types with a member value_type are not read:
//the C++20 primary template deduces their category only if it is defined.
#if defined(BOOST_MOVE_HAS_SFINAE_FRIENDLY_STD_ITERATOR_TRAITS)

template<class T>
struct has_std_iter_concept
{
   template<class U> static yes_type test(type_tag<typename std::iterator_traits<U>::iterator_concept>*);
   template<class U> static no_type  test(...);
   static const bool value = sizeof(test<T>(BOOST_NULLPTR)) == sizeof(yes_type);
};

template<class T>
struct has_std_iter_category
{
   template<class U> static yes_type test(type_tag<typename std::iterator_traits<U>::iterator_category>*);
   template<class U> static no_type  test(...);
   static const bool value = sizeof(test<T>(BOOST_NULLPTR)) == sizeof(yes_type);
};

template< class Iterator
        , bool = !has_value_type<Iterator>::value && has_std_iter_concept<Iterator>::value
        , bool = !has_value_type<Iterator>::value && has_std_iter_category<Iterator>::value>
struct std_iter_concept
{
   typedef typename std::iterator_traits<Iterator>::iterator_concept type;
};

template<class Iterator>
struct std_iter_concept<Iterator, false, true>
{
   typedef typename std::iterator_traits<Iterator>::iterator_category type;
};

template<class Iterator>
struct std_iter_concept<Iterator, false, false>
{
   typedef void type;
};

#else

template<class Iterator>
struct std_iter_concept
{
   typedef void type;
};

#endif

//ITER_CONCEPT(Iterator): Iterator::iterator_concept if defined,
//else Iterator::iterator_category if defined, else the iterator_concept or
//iterator_category of a std::iterator_traits specialization (see std_iter_concept),
//else void.
template<class Iterator, bool = has_iterator_concept<Iterator>::value, bool = has_iterator_category<Iterator>::value>
struct iter_concept
{
   typedef typename Iterator::iterator_concept type;
};

template<class Iterator>
struct iter_concept<Iterator, false, true>
{
   typedef typename Iterator::iterator_category type;
};

template<class Iterator>
struct iter_concept<Iterator, false, false>
   : std_iter_concept<Iterator>
{};

}  //namespace iter_detail {

template<class T>
struct iter_difference
   : iter_detail::iter_difference_impl<T>
{};

template<class T>
struct iter_difference<T*>
{
   typedef std::ptrdiff_t type;
};

template<class T>
struct iter_value
   : iter_detail::iter_value_impl<T>
{};

template<class T>
struct iter_value<T*>
{
   typedef T type;
};

//Remove cv qualifiers, as in C++20
template<class T>
struct iter_value<const T*>
{
   typedef T type;
};

template<class T>
struct iter_value<volatile T*>
{
   typedef T type;
};

template<class T>
struct iter_value<const volatile T*>
{
   typedef T type;
};

template<class T>
struct iter_category
   : iter_detail::iter_category_impl<T>
{};

template<class T>
struct iter_category<T*>
{
   typedef std::random_access_iterator_tag type;
};

template<class Iterator>
struct iterator_traits
   : iter_detail::iterator_traits_impl<Iterator>
{};

//! Value is true if Iterator is a contiguous iterator. It does not include
//! <iterator> or <concepts>: it is true for pointers and for iterators whose
//! ITER_CONCEPT is boost::movelib::contiguous_iterator_tag or a class derived from it.
//! If the standard library defines std::contiguous_iterator_tag, the result is the
//! same as std::contiguous_iterator for iterators that model it. It does not check
//! the semantic requirements (e.g. std::to_address).
template<class Iterator>
struct is_contiguous_iterator
{
   static const bool value = sizeof(iter_detail::is_contiguous_tag
      (static_cast<typename iter_detail::iter_concept<Iterator>::type*>(BOOST_NULLPTR))) == sizeof(iter_detail::yes_type);
};

template<class T>
struct is_contiguous_iterator<T*>
{
   static const bool value = true;
};

namespace iter_detail {

//Traversal levels, from the weakest to the strongest. traversal_none is for a
//type without a tag, an output tag or a tag that is not derived from a standard tag.
enum traversal_level_t
{
   traversal_none,
   traversal_input,
   traversal_forward,
   traversal_bidirectional,
   traversal_random_access,
   traversal_contiguous
};

//Traversal level of the tag Tag. A tag that is not one of
//the standard tags (e.g. a user tag derived from std::random_access_iterator_tag)
//gets the level of the strongest standard tag or Boost.Iterator traversal tag
//that it is derived from. Pointers are converted, so only Tag must be a
//complete type: the standard tags and the traversal tags can be incomplete.
template<class Tag>
struct tag_traversal_level
{
   static yes_type is_random_access_tag(std::random_access_iterator_tag*);
   static no_type  is_random_access_tag(...);
   static yes_type is_bidirectional_tag(std::bidirectional_iterator_tag*);
   static no_type  is_bidirectional_tag(...);
   static yes_type is_forward_tag(std::forward_iterator_tag*);
   static no_type  is_forward_tag(...);
   static yes_type is_input_tag(std::input_iterator_tag*);
   static no_type  is_input_tag(...);

   //A tag can derive from a standard tag and from a traversal tag, so
   //each one has its own function: an overload set would be ambiguous.
   static yes_type is_random_access_traversal(boost::iterators::random_access_traversal_tag*);
   static no_type  is_random_access_traversal(...);
   static yes_type is_bidirectional_traversal(boost::iterators::bidirectional_traversal_tag*);
   static no_type  is_bidirectional_traversal(...);
   static yes_type is_forward_traversal(boost::iterators::forward_traversal_tag*);
   static no_type  is_forward_traversal(...);
   static yes_type is_single_pass_traversal(boost::iterators::single_pass_traversal_tag*);
   static no_type  is_single_pass_traversal(...);

   #define BOOST_MOVE_ITER_DETAIL_TAG_IS(FUNC) (sizeof(FUNC(static_cast<Tag*>(BOOST_NULLPTR))) == sizeof(yes_type))

   static const traversal_level_t value =
        BOOST_MOVE_ITER_DETAIL_TAG_IS(is_contiguous_tag) ? traversal_contiguous
      : BOOST_MOVE_ITER_DETAIL_TAG_IS(is_random_access_tag) ||
        BOOST_MOVE_ITER_DETAIL_TAG_IS(is_random_access_traversal) ? traversal_random_access
      : BOOST_MOVE_ITER_DETAIL_TAG_IS(is_bidirectional_tag) ||
        BOOST_MOVE_ITER_DETAIL_TAG_IS(is_bidirectional_traversal) ? traversal_bidirectional
      : BOOST_MOVE_ITER_DETAIL_TAG_IS(is_forward_tag) ||
        BOOST_MOVE_ITER_DETAIL_TAG_IS(is_forward_traversal)       ? traversal_forward
      : BOOST_MOVE_ITER_DETAIL_TAG_IS(is_input_tag) ||
        BOOST_MOVE_ITER_DETAIL_TAG_IS(is_single_pass_traversal)   ? traversal_input
      : traversal_none;

   #undef BOOST_MOVE_ITER_DETAIL_TAG_IS
};

//The standard tags are compared with exact matches: no pointer conversion is made.
template<>
struct tag_traversal_level<contiguous_iterator_tag>
{  static const traversal_level_t value = traversal_contiguous;  };

template<>
struct tag_traversal_level<std::random_access_iterator_tag>
{  static const traversal_level_t value = traversal_random_access;  };

template<>
struct tag_traversal_level<std::bidirectional_iterator_tag>
{  static const traversal_level_t value = traversal_bidirectional;  };

template<>
struct tag_traversal_level<std::forward_iterator_tag>
{  static const traversal_level_t value = traversal_forward;  };

template<>
struct tag_traversal_level<std::input_iterator_tag>
{  static const traversal_level_t value = traversal_input;  };

template<>
struct tag_traversal_level<std::output_iterator_tag>
{  static const traversal_level_t value = traversal_none;  };

template<>
struct tag_traversal_level<void>
{  static const traversal_level_t value = traversal_none;  };

//Traversal level of Iterator, obtained from ITER_CONCEPT(Iterator): the
//iterator_concept member if Iterator has one, else its iterator_category.
template<class Iterator>
struct iterator_traversal_level
{
   static const traversal_level_t value = tag_traversal_level
      <typename iter_concept<Iterator>::type>::value;
};

template<class T>
struct iterator_traversal_level<T*>
{
   static const traversal_level_t value = traversal_contiguous;
};

}  //namespace iter_detail {

//! Value is true if Iterator is an input, forward, bidirectional, random access or
//! contiguous iterator. The traversal is obtained from the iterator_concept member
//! if Iterator has one, else from its iterator_category. The standard tags (and
//! boost::movelib::contiguous_iterator_tag) are compared with exact matches, and
//! a tag derived from one of them is a tag of the same traversal as its base.
//! A tag derived from a Boost.Iterator traversal tag (e.g. the category of
//! boost::transform_iterator) has the traversal of that tag, if it is stronger.
//! A type without a tag and an output iterator give false.
//! It does not include <iterator> or <concepts>, and it does not check the
//! semantic requirements.
template<class Iterator>
struct is_input_or_better_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value >= iter_detail::traversal_input;
};

//! Value is true if Iterator is an input iterator that is not a forward iterator:
//! a single-pass iterator (see is_input_or_better_iterator).
template<class Iterator>
struct is_input_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value == iter_detail::traversal_input;
};

//! Value is true if Iterator is a forward, bidirectional, random access or
//! contiguous iterator (see is_input_or_better_iterator).
template<class Iterator>
struct is_forward_or_better_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value >= iter_detail::traversal_forward;
};

//! Value is true if Iterator is a forward iterator that is not a bidirectional
//! iterator (see is_input_or_better_iterator).
template<class Iterator>
struct is_forward_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value == iter_detail::traversal_forward;
};

//! Value is true if Iterator is a bidirectional, random access or contiguous
//! iterator (see is_input_or_better_iterator).
template<class Iterator>
struct is_bidirectional_or_better_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value >= iter_detail::traversal_bidirectional;
};

//! Value is true if Iterator is a bidirectional iterator that is not a random access
//! iterator (see is_input_or_better_iterator).
template<class Iterator>
struct is_bidirectional_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value == iter_detail::traversal_bidirectional;
};

//! Value is true if Iterator is a random access or contiguous iterator (see
//! is_input_or_better_iterator).
template<class Iterator>
struct is_random_access_or_better_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value >= iter_detail::traversal_random_access;
};

//! Value is true if Iterator is a random access iterator that is not a contiguous
//! iterator (see is_input_or_better_iterator). It is false for pointers: use
//! is_random_access_or_better_iterator to include contiguous iterators.
template<class Iterator>
struct is_random_access_iterator
{
   static const bool value = iter_detail::iterator_traversal_level<Iterator>::value == iter_detail::traversal_random_access;
};

template<class T>
struct iterator_traits<T*>
{
   typedef std::ptrdiff_t                    difference_type;
   typedef T                                 value_type;
   typedef T*                                pointer;
   typedef T&                                reference;
   typedef std::random_access_iterator_tag   iterator_category;
   typedef contiguous_iterator_tag           iterator_concept;
};

template<class T>
struct iterator_traits<const T*>
{
   typedef std::ptrdiff_t                    difference_type;
   typedef T                                 value_type;
   typedef const T*                          pointer;
   typedef const T&                          reference;
   typedef std::random_access_iterator_tag   iterator_category;
   typedef contiguous_iterator_tag           iterator_concept;
};

template<class T>
struct iterator_traits<volatile T*>
{
   typedef std::ptrdiff_t                    difference_type;
   typedef T                                 value_type;
   typedef volatile T*                       pointer;
   typedef volatile T&                       reference;
   typedef std::random_access_iterator_tag   iterator_category;
   typedef contiguous_iterator_tag           iterator_concept;
};

template<class T>
struct iterator_traits<const volatile T*>
{
   typedef std::ptrdiff_t                    difference_type;
   typedef T                                 value_type;
   typedef const volatile T*                 pointer;
   typedef const volatile T&                 reference;
   typedef std::random_access_iterator_tag   iterator_category;
   typedef contiguous_iterator_tag           iterator_concept;
};

}} //namespace boost::movelib

#include <boost/move/detail/type_traits.hpp>

namespace boost {
namespace movelib {

template<class T>
struct iter_size
   : boost::move_detail::
      make_unsigned<typename iter_difference<T>::type >
{};

}}  //namespace boost move_detail {

#endif //#ifndef BOOST_MOVE_DETAIL_ITERATOR_TRAITS_HPP
