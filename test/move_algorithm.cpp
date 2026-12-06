//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright David Abrahams, Vicente Botet, Ion Gaztanaga 2009.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////

#include <boost/move/algorithm.hpp>
#include <boost/container/vector.hpp>
#include <boost/core/lightweight_test.hpp>
#include <cstddef>   //std::ptrdiff_t
#include <cstring>   //std::memset
#include <iterator>  //std::forward_iterator_tag
#include "../example/movable.hpp"

//Counts the live objects and the copy assignments, and can throw in the copy constructor
struct counted
{
   static int live;
   static int assignments;
   static int throw_at;   //copy constructions left before throwing (<0: never)

   int v;
   explicit counted(int i = 0) : v(i) { ++live; }
   counted(const counted &o) : v(o.v)
   {
      #ifndef BOOST_NO_EXCEPTIONS
      if (throw_at == 0){
         throw_at = -1;
         throw 1;
      }
      #endif
      if (throw_at > 0)
         --throw_at;
      ++live;
   }
   counted &operator=(const counted &o) { v = o.v; ++assignments; return *this; }
   ~counted() { --live; }
};

int counted::live = 0;
int counted::assignments = 0;
int counted::throw_at = -1;

//Trivially copy constructible, but not assignable
struct not_assignable
{
   int v;

   BOOST_DELETED_FUNCTION(not_assignable &operator=(const not_assignable &))
};

//Trivially copyable, but not standard layout: the Itanium C++ ABI can place
//members of a derived class in its tail padding
struct tail_padded
{
   int i;
   protected:
   char c;
};

struct tail_derived : tail_padded
{
   char d;
};

//Trivially copy constructible, but its destructor is not trivial
struct nontrivial_dtor
{
   int v;
   ~nontrivial_dtor() {}
};

//Constructible from int, and can throw in that constructor
struct from_int
{
   static int live;
   static int throw_at;   //constructions left before throwing (<0: never)

   int v;
   from_int(int i) : v(i)
   {
      #ifndef BOOST_NO_EXCEPTIONS
      if (throw_at == 0){
         throw_at = -1;
         throw 1;
      }
      #endif
      if (throw_at > 0)
         --throw_at;
      ++live;
   }
   ~from_int() { --live; }
};

int from_int::live = 0;
int from_int::throw_at = -1;

//Forward iterator with no operator-> and a void pointer type, as C++20 allows
struct no_arrow_it
{
   typedef std::ptrdiff_t difference_type;
   typedef from_int value_type;
   typedef void pointer;
   typedef from_int& reference;
   typedef std::forward_iterator_tag iterator_category;

   from_int *p;
   from_int& operator*() const { return *p; }
   no_arrow_it& operator++() { ++p; return *this; }
   no_arrow_it operator++(int) { no_arrow_it t(*this); ++p; return t; }
   friend bool operator==(const no_arrow_it &a, const no_arrow_it &b) { return a.p == b.p; }
   friend bool operator!=(const no_arrow_it &a, const no_arrow_it &b) { return a.p != b.p; }
};

namespace bc = ::boost::container;

////////////////////////////////
//          move
////////////////////////////////
void test_move()
{
   //Default construct 10 movable objects
   bc::vector<movable> v(10);
   bc::vector<movable> v2(10);

   //Move to v2
   BOOST_TEST(boost::move(v.begin(), v.end(), v2.begin()) == v2.end());

   //Test values have been moved
   BOOST_TEST(v[0].moved());
   BOOST_TEST(v2.size() == 10u);
   BOOST_TEST(!v2[0].moved());

   //Pointers to trivially move assignable types use memmove (not volatile, not movable
   //and not assignable types)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_memmove_move_assignable<int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_assignable<volatile int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_assignable<movable>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_assignable<not_assignable>::value));
   int src[5] = { 1, 2, 3, 4, 5 };
   int dst[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::move(&src[0], &src[0] + 5, &dst[0]) == &dst[0] + 5);
   for (int i = 0; i != 5; ++i)
      BOOST_TEST(dst[i] == i + 1);
   BOOST_TEST(boost::move(&src[0], &src[0], &dst[0]) == &dst[0]);

   //Overlapping ranges, destination before the source
   BOOST_TEST(boost::move(&src[0] + 1, &src[0] + 5, &src[0]) == &src[0] + 4);
   BOOST_TEST(src[0] == 2);
   BOOST_TEST(src[3] == 5);
   BOOST_TEST(src[4] == 5);

   //Pointers to a movable type: the elements are move assigned
   movable msrc[3];
   movable mdst[3];
   BOOST_TEST(boost::move(&msrc[0], &msrc[0] + 3, &mdst[0]) == &mdst[0] + 3);
   for (int i = 0; i != 3; ++i){
      BOOST_TEST(msrc[i].moved());
      BOOST_TEST(!mdst[i].moved());
   }

   //Reverse iterators to trivially move assignable types use memmove
   typedef boost::movelib::reverse_iterator<int*> rit_t;
   int rsrc[5] = { 1, 2, 3, 4, 5 };
   int rdst[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::move(rit_t(&rsrc[0] + 5), rit_t(&rsrc[0] + 1), rit_t(&rdst[0] + 5)) == rit_t(&rdst[0] + 1));
   BOOST_TEST(rdst[0] == 0);
   BOOST_TEST(rdst[1] == 2);
   BOOST_TEST(rdst[4] == 5);
   BOOST_TEST(boost::move(rit_t(&rsrc[0] + 5), rit_t(&rsrc[0] + 5), rit_t(&rdst[0] + 5)) == rit_t(&rdst[0] + 5));

   //Overlapping ranges, destination before the source in reverse order
   BOOST_TEST(boost::move(rit_t(&rsrc[0] + 4), rit_t(&rsrc[0]), rit_t(&rsrc[0] + 5)) == rit_t(&rsrc[0] + 1));
   BOOST_TEST(rsrc[0] == 1);
   BOOST_TEST(rsrc[1] == 1);
   BOOST_TEST(rsrc[4] == 4);

   //Reverse iterators to a movable type: the elements are move assigned
   typedef boost::movelib::reverse_iterator<movable*> mrit_t;
   movable mrsrc[3];
   movable mrdst[3];
   BOOST_TEST(boost::move(mrit_t(&mrsrc[0] + 3), mrit_t(&mrsrc[0]), mrit_t(&mrdst[0] + 3)) == mrit_t(&mrdst[0]));
   for (int i = 0; i != 3; ++i){
      BOOST_TEST(mrsrc[i].moved());
      BOOST_TEST(!mrdst[i].moved());
   }

   //A range of one element can be a base class subobject: memmove must not overwrite
   //the members of the derived class in its tail padding
   {
      tail_padded tsrc[1];
      std::memset(static_cast<void*>(&tsrc[0]), 0, sizeof(tsrc));
      tail_derived tdst;
      tdst.d = 'x';
      tail_padded *const ptdst = &tdst;
      typedef boost::movelib::reverse_iterator<tail_padded*> trit_t;
      BOOST_TEST(boost::move(&tsrc[0], &tsrc[0] + 1, ptdst) == ptdst + 1);
      BOOST_TEST(tdst.d == 'x');
      BOOST_TEST(boost::move(trit_t(&tsrc[0] + 1), trit_t(&tsrc[0]), trit_t(ptdst + 1)) == trit_t(ptdst));
      BOOST_TEST(tdst.d == 'x');
   }
}

////////////////////////////////
//          move_backward
////////////////////////////////
void test_move_backward()
{
   bc::vector<movable> v(10);
   bc::vector<movable> v2(10);

   //Move to v from the end
   BOOST_TEST(boost::move_backward(v2.begin(), v2.end(), v.end()) == v.begin());

   //Test values have been moved
   BOOST_TEST(v2[1].moved());
   BOOST_TEST(v.size() == 10u);
   BOOST_TEST(!v[1].moved());

   //Pointers to trivially move assignable types use memmove
   int src[5] = { 1, 2, 3, 4, 5 };
   int dst[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::move_backward(&src[0], &src[0] + 5, &dst[0] + 5) == &dst[0]);
   for (int i = 0; i != 5; ++i)
      BOOST_TEST(dst[i] == i + 1);
   BOOST_TEST(boost::move_backward(&src[0], &src[0], &dst[0] + 5) == &dst[0] + 5);

   //Overlapping ranges, destination after the source
   BOOST_TEST(boost::move_backward(&src[0], &src[0] + 4, &src[0] + 5) == &src[0] + 1);
   BOOST_TEST(src[0] == 1);
   BOOST_TEST(src[1] == 1);
   BOOST_TEST(src[4] == 4);

   //Pointers to a movable type: the elements are move assigned
   movable msrc[3];
   movable mdst[3];
   BOOST_TEST(boost::move_backward(&msrc[0], &msrc[0] + 3, &mdst[0] + 3) == &mdst[0]);
   for (int i = 0; i != 3; ++i){
      BOOST_TEST(msrc[i].moved());
      BOOST_TEST(!mdst[i].moved());
   }

   //Reverse iterators to trivially move assignable types use memmove
   typedef boost::movelib::reverse_iterator<int*> rit_t;
   int rsrc[5] = { 1, 2, 3, 4, 5 };
   int rdst[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::move_backward(rit_t(&rsrc[0] + 4), rit_t(&rsrc[0]), rit_t(&rdst[0])) == rit_t(&rdst[0] + 4));
   BOOST_TEST(rdst[0] == 1);
   BOOST_TEST(rdst[3] == 4);
   BOOST_TEST(rdst[4] == 0);
   BOOST_TEST(boost::move_backward(rit_t(&rsrc[0]), rit_t(&rsrc[0]), rit_t(&rdst[0])) == rit_t(&rdst[0]));

   //Overlapping ranges, destination after the source in reverse order
   BOOST_TEST(boost::move_backward(rit_t(&rsrc[0] + 5), rit_t(&rsrc[0] + 1), rit_t(&rsrc[0])) == rit_t(&rsrc[0] + 4));
   BOOST_TEST(rsrc[0] == 2);
   BOOST_TEST(rsrc[3] == 5);
   BOOST_TEST(rsrc[4] == 5);

   //Reverse iterators to a movable type: the elements are move assigned
   typedef boost::movelib::reverse_iterator<movable*> mrit_t;
   movable mrsrc[3];
   movable mrdst[3];
   BOOST_TEST(boost::move_backward(mrit_t(&mrsrc[0] + 3), mrit_t(&mrsrc[0]), mrit_t(&mrdst[0])) == mrit_t(&mrdst[0] + 3));
   for (int i = 0; i != 3; ++i){
      BOOST_TEST(mrsrc[i].moved());
      BOOST_TEST(!mrdst[i].moved());
   }

   //A range of one element can be a base class subobject: memmove must not overwrite
   //the members of the derived class in its tail padding
   {
      tail_padded tsrc[1];
      std::memset(static_cast<void*>(&tsrc[0]), 0, sizeof(tsrc));
      tail_derived tdst;
      tdst.d = 'x';
      tail_padded *const ptdst = &tdst;
      typedef boost::movelib::reverse_iterator<tail_padded*> trit_t;
      BOOST_TEST(boost::move_backward(&tsrc[0], &tsrc[0] + 1, ptdst + 1) == ptdst);
      BOOST_TEST(tdst.d == 'x');
      BOOST_TEST(boost::move_backward(trit_t(&tsrc[0] + 1), trit_t(&tsrc[0]), trit_t(ptdst)) == trit_t(ptdst + 1));
      BOOST_TEST(tdst.d == 'x');
   }
}

////////////////////////////////
//          copy_or_move
////////////////////////////////
void test_copy_or_move()
{
   //Trivially copyable: pointers (also from const) and an empty range
   int src[5] = { 1, 2, 3, 4, 5 };
   int dst[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::copy_or_move(&src[0], &src[0] + 5, &dst[0]) == &dst[0] + 5);
   for (int i = 0; i != 5; ++i)
      BOOST_TEST(dst[i] == i + 1);
   const int *csrc = &src[0];
   int dst2[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::copy_or_move(csrc + 1, csrc + 4, &dst2[0]) == &dst2[0] + 3);
   BOOST_TEST(dst2[0] == 2);
   BOOST_TEST(dst2[2] == 4);
   BOOST_TEST(dst2[3] == 0);
   BOOST_TEST(boost::copy_or_move(&src[0], &src[0], &dst2[0]) == &dst2[0]);

   //Not trivially copyable: the elements are assigned
   counted csrc2[3] = { counted(7), counted(8), counted(9) };
   counted cdst[3];
   counted::assignments = 0;
   BOOST_TEST(boost::copy_or_move(&csrc2[0], &csrc2[0] + 3, &cdst[0]) == &cdst[0] + 3);
   BOOST_TEST(counted::assignments == 3);
   BOOST_TEST(cdst[2].v == 9);

   //Iterators that are not pointers
   bc::vector<int> vsrc(&src[0], &src[0] + 5), vdst(5);
   BOOST_TEST(boost::copy_or_move(vsrc.begin(), vsrc.end(), vdst.begin()) == vdst.end());
   BOOST_TEST(vdst[4] == 5);

   //Move iterators are unwrapped: pointers to trivially movable types use memmove
   int dst3[5] = { 0, 0, 0, 0, 0 };
   BOOST_TEST(boost::copy_or_move(boost::make_move_iterator(&src[0]), boost::make_move_iterator(&src[0] + 5), &dst3[0]) == &dst3[0] + 5);
   BOOST_TEST(dst3[0] == 1);
   BOOST_TEST(dst3[4] == 5);

   //Move iterators to a movable type: the elements are move assigned
   movable msrc[3];
   movable mdst[3];
   BOOST_TEST(boost::copy_or_move(boost::make_move_iterator(&msrc[0]), boost::make_move_iterator(&msrc[0] + 3), &mdst[0]) == &mdst[0] + 3);
   for (int i = 0; i != 3; ++i){
      BOOST_TEST(msrc[i].moved());
      BOOST_TEST(!mdst[i].moved());
   }

   //A range of one element can be a base class subobject: memmove must not overwrite
   //the members of the derived class in its tail padding
   {
      tail_padded tsrc[1];
      std::memset(static_cast<void*>(&tsrc[0]), 0, sizeof(tsrc));
      tail_derived tdst;
      tdst.d = 'x';
      tail_padded *const ptdst = &tdst;
      const tail_padded *const ctsrc = &tsrc[0];
      BOOST_TEST(boost::copy_or_move(&tsrc[0], &tsrc[0] + 1, ptdst) == ptdst + 1);
      BOOST_TEST(tdst.d == 'x');
      BOOST_TEST(boost::copy_or_move(ctsrc, ctsrc + 1, ptdst) == ptdst + 1);
      BOOST_TEST(tdst.d == 'x');
   }
}

////////////////////////////////
//    uninitialized_copy_or_move
////////////////////////////////
void test_uninitialized_copy_or_move()
{
   //Trivially copyable
   int src[4] = { 1, 2, 3, 4 };
   int dst[4];
   BOOST_TEST(boost::uninitialized_copy_or_move(&src[0], &src[0] + 4, &dst[0]) == &dst[0] + 4);
   BOOST_TEST(dst[0] == 1);
   BOOST_TEST(dst[3] == 4);

   //Trivially copy constructible, but not assignable
   not_assignable cm[2] = { { 5 }, { 6 } };
   typedef boost::move_detail::aligned_storage<sizeof(not_assignable) * 2>::type storage_t;
   storage_t storage;
   not_assignable *const cmdst = static_cast<not_assignable*>(static_cast<void*>(&storage));
   BOOST_TEST(boost::uninitialized_copy_or_move(&cm[0], &cm[0] + 2, cmdst) == cmdst + 2);
   BOOST_TEST(cmdst[0].v == 5);
   BOOST_TEST(cmdst[1].v == 6);

   //Not trivially copyable: the elements are constructed, and destroyed if a construction throws
   {
      counted csrc[4] = { counted(1), counted(2), counted(3), counted(4) };
      typedef boost::move_detail::aligned_storage<sizeof(counted) * 4>::type cstorage_t;
      cstorage_t cstorage;
      counted *const cdst = static_cast<counted*>(static_cast<void*>(&cstorage));
      const int live = counted::live;
      BOOST_TEST(boost::uninitialized_copy_or_move(&csrc[0], &csrc[0] + 4, cdst) == cdst + 4);
      BOOST_TEST(counted::live == live + 4);
      BOOST_TEST(cdst[3].v == 4);
      for (int i = 0; i != 4; ++i)
         cdst[i].~counted();
      #ifndef BOOST_NO_EXCEPTIONS
      counted::throw_at = 2;   //the third copy construction throws
      bool thrown = false;
      try{
         boost::uninitialized_copy_or_move(&csrc[0], &csrc[0] + 4, cdst);
      }
      catch(int){
         thrown = true;
      }
      BOOST_TEST(thrown);
      //The two constructed objects were destroyed
      BOOST_TEST(counted::live == live);
      #endif
   }
   BOOST_TEST(counted::live == 0);
}

////////////////////////////////
//    uninitialized_move
////////////////////////////////
void test_uninitialized_move()
{
   //Pointers to trivially movable types use memmove (not volatile and not movable types)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_memmove_move_constructible<int>::value));
   //GCC 4.8 and older: no exact intrinsic, and __is_pod is false for a deleted assignment in C++11
   #if !(defined(BOOST_GCC) && (BOOST_GCC < 40900) && !defined(BOOST_NO_CXX11_RVALUE_REFERENCES))
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_memmove_move_constructible<not_assignable>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_constructible<volatile int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_constructible<movable>::value));
   //memmove does not create objects of a type whose destructor is not trivial
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_move_constructible<nontrivial_dtor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_memmove_copy_constructible<nontrivial_dtor>::value));
   {
      int isrc[4] = { 1, 2, 3, 4 };
      int idst[4] = { 0, 0, 0, 0 };
      BOOST_TEST(boost::uninitialized_move(&isrc[0], &isrc[0] + 4, &idst[0]) == &idst[0] + 4);
      BOOST_TEST(idst[0] == 1);
      BOOST_TEST(idst[3] == 4);
      BOOST_TEST(boost::uninitialized_move(&isrc[0], &isrc[0], &idst[0]) == &idst[0]);

      //Trivially movable, but not assignable
      not_assignable cm[2] = { { 5 }, { 6 } };
      typedef boost::move_detail::aligned_storage<sizeof(not_assignable) * 2>::type storage_t;
      storage_t storage;
      not_assignable *const cmdst = static_cast<not_assignable*>(static_cast<void*>(&storage));
      BOOST_TEST(boost::uninitialized_move(&cm[0], &cm[0] + 2, cmdst) == cmdst + 2);
      BOOST_TEST(cmdst[0].v == 5);
      BOOST_TEST(cmdst[1].v == 6);

      //Pointers to a movable type: the elements are move constructed
      movable msrc[3];
      typedef boost::move_detail::aligned_storage<sizeof(movable) * 3>::type mstorage_t;
      mstorage_t mstorage;
      movable *const mdst = static_cast<movable*>(static_cast<void*>(&mstorage));
      BOOST_TEST(boost::uninitialized_move(&msrc[0], &msrc[0] + 3, mdst) == mdst + 3);
      for (int i = 0; i != 3; ++i){
         BOOST_TEST(msrc[i].moved());
         BOOST_TEST(!mdst[i].moved());
         mdst[i].~movable();
      }
   }

   //The destination value_type is constructed, not the source value_type
   int src[4] = { 1, 2, 3, 4 };
   double ddst[4] = { 0., 0., 0., 0. };
   BOOST_TEST(boost::uninitialized_move(&src[0], &src[0] + 4, &ddst[0]) == &ddst[0] + 4);
   BOOST_TEST(ddst[0] == 1.);
   BOOST_TEST(ddst[3] == 4.);

   typedef boost::move_detail::aligned_storage<sizeof(from_int) * 4>::type storage_t;
   storage_t storage;
   from_int *const fdst = static_cast<from_int*>(static_cast<void*>(&storage));
   BOOST_TEST(boost::uninitialized_move(&src[0], &src[0] + 4, fdst) == fdst + 4);
   BOOST_TEST(from_int::live == 4);
   BOOST_TEST(fdst[3].v == 4);
   for (int i = 0; i != 4; ++i)
      fdst[i].~from_int();

   //A destination iterator with no operator->
   const no_arrow_it nfirst = { fdst };
   no_arrow_it nlast = nfirst;
   for (int i = 0; i != 4; ++i)
      ++nlast;
   BOOST_TEST(boost::uninitialized_move(&src[0], &src[0] + 4, nfirst) == nlast);
   BOOST_TEST(from_int::live == 4);
   BOOST_TEST(fdst[2].v == 3);
   for (int i = 0; i != 4; ++i)
      fdst[i].~from_int();

   //If a construction throws, the destination objects already constructed are destroyed
   #ifndef BOOST_NO_EXCEPTIONS
   from_int::throw_at = 2;   //the third construction throws
   bool thrown = false;
   try{
      boost::uninitialized_move(&src[0], &src[0] + 4, nfirst);
   }
   catch(int){
      thrown = true;
   }
   BOOST_TEST(thrown);
   #endif
   BOOST_TEST(from_int::live == 0);
}

int main()
{
   test_move();
   test_move_backward();
   test_copy_or_move();
   test_uninitialized_copy_or_move();
   test_uninitialized_move();
   return boost::report_errors();
}
