//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2026-2026.
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////

//Include the trait before any standard header
#include <boost/move/detail/iterator_traits.hpp>

//An iterator that defines no member types (only valid as a non-contiguous iterator)
struct no_member_types_iterator
{};

//A C++20 style iterator without "pointer" and "reference"
struct cxx20_style_iterator
{
   typedef int                               value_type;
   typedef std::ptrdiff_t                    difference_type;
   typedef std::random_access_iterator_tag   iterator_category;
   int &operator*() const;
};

#include <boost/move/detail/workaround.hpp>
#include <boost/move/iterator.hpp>
#include <boost/move/detail/reverse_iterator.hpp>
#include <boost/move/detail/iterator_utils.hpp>
#include <boost/core/lightweight_test.hpp>
//Boost.Iterator needs C++11
#if BOOST_CXX_VERSION >= 201103L
#include <boost/iterator/iterator_categories.hpp>
#include <boost/iterator/transform_iterator.hpp>
#endif
#include <vector>
#include <deque>
#include <list>
#include <string>
#include <iterator>
#include <memory>

//An iterator without member types, described by a std::iterator_traits specialization
struct traits_only_iterator
{};

//An iterator without member types, described by a std::iterator_traits specialization
//that defines iterator_concept, but no iterator_category
struct traits_concept_only_iterator
{};

namespace std {

template<>
struct iterator_traits<traits_only_iterator>
{
   typedef int                               value_type;
   typedef std::ptrdiff_t                    difference_type;
   typedef int*                              pointer;
   typedef int&                              reference;
   typedef std::bidirectional_iterator_tag   iterator_category;
};

template<>
struct iterator_traits<traits_concept_only_iterator>
{
   typedef int                               value_type;
   typedef std::ptrdiff_t                    difference_type;
   typedef std::random_access_iterator_tag   iterator_concept;
};

}  //namespace std {

//Iterators that use boost::movelib::contiguous_iterator_tag (detected in any standard mode)
struct boost_tag_concept_iterator
{
   typedef int                                     value_type;
   typedef std::ptrdiff_t                          difference_type;
   typedef int*                                    pointer;
   typedef int&                                    reference;
   typedef std::random_access_iterator_tag         iterator_category;
   typedef boost::movelib::contiguous_iterator_tag iterator_concept;
};

struct derived_boost_tag : boost::movelib::contiguous_iterator_tag {};

struct derived_boost_tag_concept_iterator
{
   typedef derived_boost_tag iterator_concept;
};

struct boost_tag_category_iterator
{
   typedef boost::movelib::contiguous_iterator_tag iterator_category;
};

//A contiguous category and the other member types, so that reverse_iterator can use it
struct boost_tag_category_full_iterator
{
   typedef int                                     value_type;
   typedef std::ptrdiff_t                          difference_type;
   typedef int*                                    pointer;
   typedef int&                                    reference;
   typedef boost::movelib::contiguous_iterator_tag iterator_category;
};

//Iterators with iterator_concept, but no iterator_category, pointer or reference (C++20 style)
template<class Concept>
struct concept_only_iterator
{
   typedef int             value_type;
   typedef std::ptrdiff_t  difference_type;
   typedef Concept         iterator_concept;

   int *p;

   concept_only_iterator() : p() {}
   explicit concept_only_iterator(int *q) : p(q) {}
   int& operator*() const { return *p; }
   int* operator->() const { return p; }
   int& operator[](difference_type n) const { return p[n]; }
   concept_only_iterator& operator++() { ++p; return *this; }
   concept_only_iterator  operator++(int) { concept_only_iterator t(*this); ++p; return t; }
   concept_only_iterator& operator--() { --p; return *this; }
   concept_only_iterator  operator--(int) { concept_only_iterator t(*this); --p; return t; }
   concept_only_iterator& operator+=(difference_type n) { p += n; return *this; }
   concept_only_iterator& operator-=(difference_type n) { p -= n; return *this; }
   friend concept_only_iterator operator+(concept_only_iterator i, difference_type n) { return concept_only_iterator(i.p + n); }
   friend concept_only_iterator operator+(difference_type n, concept_only_iterator i) { return concept_only_iterator(i.p + n); }
   friend concept_only_iterator operator-(concept_only_iterator i, difference_type n) { return concept_only_iterator(i.p - n); }
   friend difference_type operator-(concept_only_iterator a, concept_only_iterator b) { return a.p - b.p; }
   friend bool operator==(concept_only_iterator a, concept_only_iterator b) { return a.p == b.p; }
   friend bool operator!=(concept_only_iterator a, concept_only_iterator b) { return a.p != b.p; }
   friend bool operator< (concept_only_iterator a, concept_only_iterator b) { return a.p <  b.p; }
   friend bool operator> (concept_only_iterator a, concept_only_iterator b) { return a.p >  b.p; }
   friend bool operator<=(concept_only_iterator a, concept_only_iterator b) { return a.p <= b.p; }
   friend bool operator>=(concept_only_iterator a, concept_only_iterator b) { return a.p >= b.p; }
};

//operator* returns a proxy (a prvalue): only an input iterator
struct proxy_concept_iterator
{
   typedef int                               value_type;
   typedef std::ptrdiff_t                    difference_type;
   typedef std::random_access_iterator_tag   iterator_concept;

   int operator*() const { return 0; }
};

//The standard iterators are contiguous only if the standard library defines std::contiguous_iterator_tag
#if defined(BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG)
static const bool is_cxx20 = true;
#else
static const bool is_cxx20 = false;
#endif   //BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG

template<class T, class U>
struct is_same
{  static const bool value = false;  };

template<class T>
struct is_same<T, T>
{  static const bool value = true;  };

//Checks the expected value and, if available, compares it with std::contiguous_iterator
template<class It, bool Expected>
void test_contiguous()
{
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<It>::value == Expected);
   #if defined(__cpp_lib_concepts)
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<It>::value == std::contiguous_iterator<It>);
   #endif
}

//It is not an input iterator (no tag, an output tag or an unknown tag)
template<class It>
void test_no_traversal()
{
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_contiguous_iterator<It>::value));
}

//It is a single-pass input iterator
template<class It>
void test_input_traversal()
{
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_contiguous_iterator<It>::value));
}

//It is forward, but not bidirectional
template<class It>
void test_forward_traversal()
{
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_contiguous_iterator<It>::value));
}

//It is bidirectional, but not random access
template<class It>
void test_bidirectional_traversal()
{
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_contiguous_iterator<It>::value));
}

//It is random access, but not contiguous
template<class It>
void test_random_access_traversal()
{
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_contiguous_iterator<It>::value));
}

//It is contiguous
template<class It>
void test_contiguous_traversal()
{
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_input_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_input_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_forward_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_bidirectional_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_random_access_or_better_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_forward_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_bidirectional_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT((!boost::movelib::is_random_access_iterator<It>::value));
   BOOST_MOVE_STATIC_ASSERT(( boost::movelib::is_contiguous_iterator<It>::value));
}

//An iterator whose tag is derived from a standard tag
struct derived_ra_tag : std::random_access_iterator_tag {};
struct derived_bidir_tag : std::bidirectional_iterator_tag {};
struct derived_input_tag : std::input_iterator_tag {};

//A tag that is not derived from a standard tag
struct unknown_tag {};

template<class Category>
struct category_only_iterator
{
   typedef Category iterator_category;
};

//The concept is used, not the category
struct ra_concept_input_category_iterator
{
   typedef std::input_iterator_tag           iterator_category;
   typedef std::random_access_iterator_tag   iterator_concept;
};

//An iterator without a member value_type: iter_value is obtained from operator*
struct deref_only_iterator
{
   const int &operator*() const;
};

//Value is true if Trait has a "type" member
template<class Trait>
struct has_type
{
   template<class U> static char test(typename U::type*);
   template<class U> static int  test(...);
   static const bool value = sizeof(test<Trait>(0)) == sizeof(char);
};

//A class with a value_type that is not an iterator (for example an allocator)
struct value_type_only
{
   typedef int             value_type;
   typedef std::ptrdiff_t  difference_type;
};

//iterator_traits, iter_value, iter_category and iter_difference of a type that is not
//an iterator have no members, so an overload or a deduction guide that uses them is
//discarded (for example vector(InputIterator, InputIterator) for vector(5, 3))
void test_iterator_traits_sfinae()
{
   using boost::movelib::iterator_traits;
   using boost::movelib::iter_detail::has_value_type;
   using boost::movelib::iter_detail::has_difference_type;
   using boost::movelib::iter_detail::has_iterator_category;

   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_value<int> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_value<no_member_types_iterator> >::value);
   BOOST_MOVE_STATIC_ASSERT(has_type<boost::movelib::iter_value<int*> >::value);
   BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::iter_value<cxx20_style_iterator>::type, int>::value));
   #if !defined(BOOST_NO_CXX11_DECLTYPE) && !defined(BOOST_NO_SFINAE_EXPR)
   BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::iter_value<deref_only_iterator>::type, int>::value));
   #else
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_value<deref_only_iterator> >::value);
   #endif

   BOOST_MOVE_STATIC_ASSERT(!has_value_type<iterator_traits<value_type_only> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_difference_type<iterator_traits<value_type_only> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_iterator_category<iterator_traits<value_type_only> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_category<value_type_only> >::value);
   BOOST_MOVE_STATIC_ASSERT(has_type<boost::movelib::iter_difference<value_type_only> >::value);

   BOOST_MOVE_STATIC_ASSERT(!has_value_type<iterator_traits<std::allocator<int> > >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_iterator_category<iterator_traits<std::allocator<int> > >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_iterator_category<iterator_traits<std::vector<int> > >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_category<std::vector<int> > >::value);

   BOOST_MOVE_STATIC_ASSERT(!has_iterator_category<iterator_traits<int> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_category<int> >::value);
   BOOST_MOVE_STATIC_ASSERT(!has_type<boost::movelib::iter_difference<int> >::value);

   BOOST_MOVE_STATIC_ASSERT(has_iterator_category<iterator_traits<cxx20_style_iterator> >::value);
   BOOST_MOVE_STATIC_ASSERT(has_type<boost::movelib::iter_category<cxx20_style_iterator> >::value);
   BOOST_MOVE_STATIC_ASSERT(has_type<boost::movelib::iter_difference<cxx20_style_iterator> >::value);
   BOOST_MOVE_STATIC_ASSERT(has_iterator_category<iterator_traits<std::list<int>::iterator> >::value);
}

#if BOOST_CXX_VERSION >= 201103L

struct twice
{
   typedef int result_type;
   int operator()(int i) const { return 2*i; }
};

//The categories of Boost.Iterator iterators (iterator_category_with_traversal)
//derive from a standard tag and from a stronger traversal tag: the traversal is used.
void test_boost_iterator_traversal()
{
   using namespace boost::iterators;
   typedef detail::iterator_category_with_traversal
      <std::input_iterator_tag, forward_traversal_tag>         input_forward_tag;
   typedef detail::iterator_category_with_traversal
      <std::input_iterator_tag, bidirectional_traversal_tag>   input_bidir_tag;
   typedef detail::iterator_category_with_traversal
      <std::input_iterator_tag, random_access_traversal_tag>   input_ra_tag;
   typedef detail::iterator_category_with_traversal
      <std::forward_iterator_tag, random_access_traversal_tag> forward_ra_tag;
   test_forward_traversal<category_only_iterator<input_forward_tag> >();
   test_bidirectional_traversal<category_only_iterator<input_bidir_tag> >();
   test_random_access_traversal<category_only_iterator<input_ra_tag> >();
   test_random_access_traversal<category_only_iterator<forward_ra_tag> >();

   //Traversal tags used as categories
   test_no_traversal<category_only_iterator<incrementable_traversal_tag> >();
   test_input_traversal<category_only_iterator<single_pass_traversal_tag> >();
   test_forward_traversal<category_only_iterator<forward_traversal_tag> >();
   test_bidirectional_traversal<category_only_iterator<bidirectional_traversal_tag> >();
   test_random_access_traversal<category_only_iterator<random_access_traversal_tag> >();

   //A function that returns a value: the category is input, the traversal is the
   //traversal of the base iterator
   test_random_access_traversal<transform_iterator<twice, int*> >();
   test_bidirectional_traversal<transform_iterator<twice, std::list<int>::iterator> >();
}

#endif   //BOOST_CXX_VERSION >= 201103L

//An iterator over an int array that counts the calls to operator++ and operator--.
//Its traversal is given by Tag.
template<class Tag>
struct counted_iterator
{
   typedef int             value_type;
   typedef std::ptrdiff_t  difference_type;
   typedef int*            pointer;
   typedef int&            reference;
   typedef Tag             iterator_category;

   int *p;
   static int steps;

   counted_iterator() : p() {}
   explicit counted_iterator(int *q) : p(q) {}
   int& operator*() const { return *p; }
   counted_iterator& operator++() { ++p; ++steps; return *this; }
   counted_iterator& operator--() { --p; ++steps; return *this; }
   counted_iterator& operator+=(difference_type n) { p += n; return *this; }
   friend difference_type operator-(counted_iterator a, counted_iterator b) { return a.p - b.p; }
   friend bool operator==(counted_iterator a, counted_iterator b) { return a.p == b.p; }
   friend bool operator!=(counted_iterator a, counted_iterator b) { return a.p != b.p; }
};

template<class Tag>
int counted_iterator<Tag>::steps = 0;

template<bool B>
struct bool_ {};

//Called only for bidirectional iterators: the overload for other iterators
//must not get a negative distance
template<class It>
void test_advance_back(It &, int *, bool_<false>)
{}

template<class It>
void test_advance_back(It &it, int *expected, bool_<true>)
{
   boost::movelib::iterator_advance(it, -2);
   BOOST_TEST(it.p == expected);
}

//Steps is the expected number of operator++ and operator-- calls to advance 3 positions
//forwards and to compute a distance of 3 (0 for a random access iterator).
template<class Tag, bool Bidirectional>
void test_iterator_utils(int steps)
{
   typedef counted_iterator<Tag> it_t;
   int a[4] = { 0, 1, 2, 3 };
   const it_t b(a), e(a + 3);

   it_t::steps = 0;
   it_t it(b);
   boost::movelib::iterator_advance(it, 3);
   BOOST_TEST(it == e);
   BOOST_TEST_EQ(it_t::steps, steps);

   test_advance_back(it, a + 1, bool_<Bidirectional>());

   it_t::steps = 0;
   BOOST_TEST_EQ(boost::movelib::iterator_distance(b, e), 3);
   BOOST_TEST_EQ(it_t::steps, steps);
   BOOST_TEST_EQ(boost::movelib::iterator_udistance(b, e), 3u);

   it = b;
   boost::movelib::iterator_uadvance(it, 2u);
   BOOST_TEST(it.p == a + 2);
   BOOST_TEST(boost::movelib::make_iterator_uadvance(b, 3u) == e);
   BOOST_TEST(boost::movelib::iterator_next(b, 3) == e);
   BOOST_TEST(boost::movelib::iterator_unext(b, 3u) == e);
}

void test_iterator_utils()
{
   test_iterator_utils<std::input_iterator_tag, false>(3);
   test_iterator_utils<derived_input_tag, false>(3);
   test_iterator_utils<std::forward_iterator_tag, false>(3);
   test_iterator_utils<std::bidirectional_iterator_tag, true>(3);
   test_iterator_utils<derived_bidir_tag, true>(3);
   test_iterator_utils<std::random_access_iterator_tag, true>(0);
   test_iterator_utils<derived_ra_tag, true>(0);
   test_iterator_utils<boost::movelib::contiguous_iterator_tag, true>(0);
   #if BOOST_CXX_VERSION >= 201103L
   test_iterator_utils<boost::iterators::detail::iterator_category_with_traversal
      <std::input_iterator_tag, boost::iterators::bidirectional_traversal_tag>, true>(3);
   test_iterator_utils<boost::iterators::detail::iterator_category_with_traversal
      <std::input_iterator_tag, boost::iterators::random_access_traversal_tag>, true>(0);
   #endif

   //Pointers
   int a[4] = { 0, 1, 2, 3 };
   int *p = a;
   boost::movelib::iterator_advance(p, 3);
   BOOST_TEST(p == a + 3);
   BOOST_TEST_EQ(boost::movelib::iterator_distance(a + 0, a + 3), 3);
   BOOST_TEST(boost::movelib::make_iterator_advance(a + 0, 2) == a + 2);
}

int main()
{
   using boost::movelib::iterator_traits;

   //Pointers
   test_contiguous<int*, true>();
   test_contiguous<const int*, true>();
   test_contiguous<volatile int*, true>();
   test_contiguous<const volatile int*, true>();

   //Iterators without a tag
   BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<no_member_types_iterator>::value);
   BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<cxx20_style_iterator>::value);

   //Fallbacks for C++20 style iterators
   //No operator->: pointer is void
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<cxx20_style_iterator>::pointer, void>::value));
   #if !defined(BOOST_NO_CXX11_DECLTYPE)
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<cxx20_style_iterator>::reference, int&>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<int*>::reference, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<std::vector<int>::iterator>::reference, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<std::vector<int>::const_iterator>::pointer, const int*>::value));

   #if defined(__cpp_lib_concepts)
   //No member types: obtained from the std::iterator_traits specialization
   typedef std::common_iterator<std::counted_iterator<std::vector<int>::iterator>, std::default_sentinel_t> common_it;
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<common_it>::value_type, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<common_it>::difference_type, std::ptrdiff_t>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::iter_value<common_it>::type, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::iter_category<common_it>::type, std::iterator_traits<common_it>::iterator_category>::value));
   test_contiguous<common_it, false>();
   test_forward_traversal<common_it>();
   #endif

   //Standard iterators
   test_contiguous<std::vector<int>::iterator, is_cxx20>();
   test_contiguous<std::vector<int>::const_iterator, is_cxx20>();
   test_contiguous<std::string::iterator, is_cxx20>();
   test_contiguous<std::string::const_iterator, is_cxx20>();
   test_contiguous<std::vector<bool>::iterator, false>();
   test_contiguous<std::deque<int>::iterator, false>();
   test_contiguous<std::list<int>::iterator, false>();
   test_contiguous<std::reverse_iterator<int*>, false>();
   test_contiguous<std::istream_iterator<int>, false>();
   test_contiguous<boost::move_iterator<int*>, false>();

   //boost::movelib::contiguous_iterator_tag
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<boost_tag_concept_iterator>::value);
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<derived_boost_tag_concept_iterator>::value);
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<boost_tag_category_iterator>::value);
   BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<int*>::iterator_concept, boost::movelib::contiguous_iterator_tag>::value));
   BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<boost_tag_category_full_iterator>::value);

   //iterator_concept, but no iterator_category: the category is obtained from the concept
   {
      typedef concept_only_iterator<boost::movelib::contiguous_iterator_tag> cit;
      typedef iterator_traits<cit> traits;
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::value_type, int>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::difference_type, std::ptrdiff_t>::value));
      #if !defined(BOOST_NO_CXX11_DECLTYPE) && !defined(BOOST_NO_SFINAE_EXPR)
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::pointer, int*>::value));   //decltype(operator->())
      #else
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::pointer, void>::value));
      #endif
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::reference, int&>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::iterator_category, std::random_access_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::iter_category<cit>::type, std::random_access_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT(boost::movelib::is_contiguous_iterator<cit>::value);

      typedef concept_only_iterator<std::bidirectional_iterator_tag> bit;
      BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<bit>::iterator_category, std::bidirectional_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<bit>::value);

      #if !defined(BOOST_NO_CXX11_DECLTYPE)
      BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<proxy_concept_iterator>::reference, int>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<iterator_traits<proxy_concept_iterator>::iterator_category, std::input_iterator_tag>::value));
      #endif

      #if defined(__cpp_lib_concepts)
      //The same types as std::iterator_traits.
      //std::iterator_traits computes the category from the operations, not from the concept:
      //"bit" has random access operations, so its std category is random access.
      typedef std::iterator_traits<cit> std_traits;
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::value_type, std_traits::value_type>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::difference_type, std_traits::difference_type>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::pointer, std_traits::pointer>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::reference, std_traits::reference>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<traits::iterator_category, std_traits::iterator_category>::value));
      #endif

      int a[2] = { 1, 2 };
      boost::move_iterator<cit> mi(cit(a + 0));
      boost::movelib::reverse_iterator<cit> ri(cit(a + 2));
      if (*mi != 1 || *ri != 2)
         return 1;
      #if !defined(BOOST_NO_CXX11_DECLTYPE) && !defined(BOOST_NO_SFINAE_EXPR)
      if (ri.operator->() != a + 1)
         return 1;
      #endif
   }

   //A reversed range is not contiguous: the contiguous category of the base iterator
   //is changed to std::random_access_iterator_tag, as std::reverse_iterator does
   {
      typedef boost::movelib::reverse_iterator<boost_tag_category_full_iterator> rev_cat_it;
      typedef boost::movelib::reverse_iterator<boost_tag_concept_iterator>       rev_concept_it;
      typedef boost::movelib::reverse_iterator<int*>                             rev_ptr_it;
      BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<rev_cat_it>::value);
      BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<rev_concept_it>::value);
      BOOST_MOVE_STATIC_ASSERT(!boost::movelib::is_contiguous_iterator<rev_ptr_it>::value);
      BOOST_MOVE_STATIC_ASSERT((is_same<rev_cat_it::iterator_category, std::random_access_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<rev_concept_it::iterator_category, std::random_access_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<rev_ptr_it::iterator_category, std::random_access_iterator_tag>::value));
      BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::reverse_iterator<std::list<int>::iterator>::iterator_category
                                       , std::bidirectional_iterator_tag>::value));
   }

   //std::contiguous_iterator_tag is the same type as boost::movelib::contiguous_iterator_tag,
   //so the boost::movelib::contiguous_iterator_tag tests also test std::contiguous_iterator_tag
   #if defined(BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG)
   BOOST_MOVE_STATIC_ASSERT((is_same<boost::movelib::contiguous_iterator_tag, std::contiguous_iterator_tag>::value));
   #endif

   //Traversal
   test_contiguous_traversal<int*>();
   test_contiguous_traversal<const volatile int*>();
   test_no_traversal<no_member_types_iterator>();
   //The std::iterator_traits specialization of an iterator without member types is read only if
   //testing the primary template can't give a hard error
   #if defined(BOOST_MOVE_HAS_SFINAE_FRIENDLY_STD_ITERATOR_TRAITS)
   test_bidirectional_traversal<traits_only_iterator>();
   test_random_access_traversal<traits_concept_only_iterator>();
   #else
   test_no_traversal<traits_only_iterator>();
   test_no_traversal<traits_concept_only_iterator>();
   #endif
   #if defined(BOOST_MOVE_HAS_STD_CONTIGUOUS_ITERATOR_TAG)
   test_contiguous_traversal<std::vector<int>::iterator>();
   #else
   test_random_access_traversal<std::vector<int>::iterator>();
   #endif
   test_random_access_traversal<std::deque<int>::iterator>();
   test_bidirectional_traversal<std::list<int>::iterator>();
   test_input_traversal<std::istream_iterator<int> >();
   test_random_access_traversal<std::reverse_iterator<int*> >();
   test_random_access_traversal<boost::move_iterator<int*> >();
   test_forward_traversal<category_only_iterator<std::forward_iterator_tag> >();
   test_no_traversal<category_only_iterator<std::output_iterator_tag> >();
   test_no_traversal<category_only_iterator<unknown_tag> >();
   test_no_traversal<int>();
   test_input_traversal<category_only_iterator<std::input_iterator_tag> >();
   test_input_traversal<category_only_iterator<derived_input_tag> >();
   test_input_traversal<concept_only_iterator<std::input_iterator_tag> >();
   test_random_access_traversal<category_only_iterator<derived_ra_tag> >();
   test_bidirectional_traversal<category_only_iterator<derived_bidir_tag> >();
   test_random_access_traversal<ra_concept_input_category_iterator>();
   test_contiguous_traversal<boost_tag_concept_iterator>();
   test_contiguous_traversal<derived_boost_tag_concept_iterator>();
   test_contiguous_traversal<boost_tag_category_iterator>();
   test_bidirectional_traversal<concept_only_iterator<std::bidirectional_iterator_tag> >();
   test_random_access_traversal<boost::movelib::reverse_iterator<boost_tag_category_full_iterator> >();
   test_contiguous_traversal<category_only_iterator<boost::movelib::contiguous_iterator_tag> >();
   test_contiguous_traversal<concept_only_iterator<boost::movelib::contiguous_iterator_tag> >();

   test_iterator_traits_sfinae();
   #if BOOST_CXX_VERSION >= 201103L
   test_boost_iterator_traversal();
   #endif
   test_iterator_utils();

   return boost::report_errors();
}
