//////////////////////////////////////////////////////////////////////////////
//
// (C) Copyright Ion Gaztanaga 2015-2015.
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
// See http://www.boost.org/libs/move for documentation.
//
//////////////////////////////////////////////////////////////////////////////
#include <boost/move/detail/type_traits.hpp>
#include <boost/move/core.hpp>
#include <boost/move/utility_core.hpp>
#include <boost/core/lightweight_test.hpp>
#include <utility>
#include "../example/movable.hpp"
#include "../example/copymovable.hpp"

//
//       pod_struct
//
#if defined(BOOST_MOVE_IS_POD)
struct pod_struct
{
   int i;
   float f;
};
#endif

//
//       deleted_copy_and_assign_type
//
#if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)

struct deleted_copy_and_assign_type
{
   deleted_copy_and_assign_type(const deleted_copy_and_assign_type&) = delete;
   deleted_copy_and_assign_type & operator=(const deleted_copy_and_assign_type&) = delete;
};

#endif   //defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)

//
//       POD types with one deleted special member: the is_pod shortcut must not hide it
//
#if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

struct pod_deleted_copy_ctor
{
   pod_deleted_copy_ctor() = default;
   pod_deleted_copy_ctor(const pod_deleted_copy_ctor&) = delete;
   pod_deleted_copy_ctor& operator=(const pod_deleted_copy_ctor&) = default;
   int i;
};

struct pod_deleted_copy_assign
{
   pod_deleted_copy_assign() = default;
   pod_deleted_copy_assign(const pod_deleted_copy_assign&) = default;
   pod_deleted_copy_assign& operator=(const pod_deleted_copy_assign&) = delete;
   int i;
};

struct pod_deleted_default_ctor
{
   pod_deleted_default_ctor() = delete;
   int i;
};

//MSVC 12.0 (Visual 2013) can not default the move operations
#if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && !defined(BOOST_NO_CXX11_DEFAULTED_MOVES)

struct pod_deleted_move_ctor
{
   pod_deleted_move_ctor() = default;
   pod_deleted_move_ctor(const pod_deleted_move_ctor&) = default;
   pod_deleted_move_ctor(pod_deleted_move_ctor&&) = delete;
   pod_deleted_move_ctor& operator=(const pod_deleted_move_ctor&) = default;
   pod_deleted_move_ctor& operator=(pod_deleted_move_ctor&&) = default;
   int i;
};

struct pod_deleted_move_assign
{
   pod_deleted_move_assign() = default;
   pod_deleted_move_assign(const pod_deleted_move_assign&) = default;
   pod_deleted_move_assign(pod_deleted_move_assign&&) = default;
   pod_deleted_move_assign& operator=(const pod_deleted_move_assign&) = default;
   pod_deleted_move_assign& operator=(pod_deleted_move_assign&&) = delete;
   int i;
};

#endif   //!defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && !defined(BOOST_NO_CXX11_DEFAULTED_MOVES)

#endif   //!defined(BOOST_NO_CXX11_DELETED_FUNCTIONS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

#if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

//A POD with user-declared copy members has no implicit move members, so a move
//selects the constructor or assignment template, which is not trivial and can throw
struct pod_template_move
{
   pod_template_move() = default;
   pod_template_move(const pod_template_move&) = default;
   pod_template_move& operator=(const pod_template_move&) = default;
   template<class U> pod_template_move(U&&) : i(1) {}
   template<class U> pod_template_move& operator=(U&&) { i = 2; return *this; }
   int i;
};

#endif   //!defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

#if !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

//A POD whose copy members take a non-const reference: a copy from a const lvalue
//selects the constructor or assignment template, which is not trivial and can throw
struct pod_template_copy
{
   pod_template_copy() = default;
   pod_template_copy(pod_template_copy&) = default;
   pod_template_copy& operator=(pod_template_copy&) = default;
   template<class U> pod_template_copy(const U&) : i(1) {}
   template<class U> pod_template_copy& operator=(const U&) { i = 2; return *this; }
   int i;
};

#endif   //!defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

//
//       trivial_but_not_pod: user-provided default constructor, everything else trivial
//
struct trivial_but_not_pod
{
   trivial_but_not_pod() : i(0) {}
   int i;
};

//
//       boost_move_type
//
class boost_move_type
{
   BOOST_MOVABLE_BUT_NOT_COPYABLE(boost_move_type)
   public:
   boost_move_type(){}
   boost_move_type(BOOST_RV_REF(boost_move_type)){}
   boost_move_type & operator=(BOOST_RV_REF(boost_move_type)){ return *this; }
};

namespace is_pod_test
{

void test()
{
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_pod<int>::value));
   #if defined(BOOST_MOVE_IS_POD)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_pod<pod_struct>::value));
   #endif
}

}  //namespace is_pod_test

namespace trivially_memcopyable_test {

void test()
{
   #if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<deleted_copy_and_assign_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<deleted_copy_and_assign_type>::value));
   #endif   //#if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)
   //boost_move_type
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<boost_move_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<boost_move_type>::value));
   //The move constructor and assignment are not trivial, also with move emulation
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<boost_move_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<boost_move_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_constructible<boost_move_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<boost_move_type>::value));
   //POD
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_assignable<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_assignable<int>::value));
   #if defined(BOOST_MOVE_IS_POD)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_assignable<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_assignable<pod_struct>::value));
   #endif
}

}  //namespace trivially_memcopyable_test {

namespace trivial_but_not_pod_test
{

void test()
{
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_pod<trivial_but_not_pod>::value));
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_CONSTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_constructible<trivial_but_not_pod>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_ASSIGN)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_assignable<trivial_but_not_pod>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_DESTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_destructible<trivial_but_not_pod>::value));
   #endif
   //Without rvalue references a move is a copy, so the copy intrinsics are used
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_MOVE_CONSTRUCTOR) ||\
       (defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_CONSTRUCTOR))
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_constructible<trivial_but_not_pod>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_MOVE_ASSIGN) ||\
       (defined(BOOST_NO_CXX11_RVALUE_REFERENCES) && defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_ASSIGN))
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_assignable<trivial_but_not_pod>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_NOTHROW_COPY_CONSTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_copy_constructible<trivial_but_not_pod>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_NOTHROW_MOVE_CONSTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_move_constructible<trivial_but_not_pod>::value));
   #endif
}

}  //namespace trivial_but_not_pod_test {

namespace pod_with_deleted_member_test
{

//The copy operations are trivial but private. There are no move operations,
//so the move traits use the copy operations.
#if !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
class private_copy
{
   private_copy(const private_copy&) = default;
   private_copy& operator=(const private_copy&) = default;
   public:
   private_copy();
   int i;
};
#endif

//The implicit copy and move operations are not trivial (virtual function)
struct abstract_trivial
{
   virtual void f() = 0;
};

void test()
{
   //The trivial and nothrow traits are still true for POD types
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_default_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_assignable<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_default_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_copy_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_move_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_copy_assignable<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_move_assignable<int>::value));
   #if defined(BOOST_MOVE_IS_POD)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_default_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_assignable<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_copy_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_move_constructible<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_copy_assignable<pod_struct>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_nothrow_move_assignable<pod_struct>::value));
   #endif

   #if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   #if defined(BOOST_MOVE_TT_CXX11_IS_COPY_CONSTRUCTIBLE)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_constructible<pod_deleted_copy_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<pod_deleted_copy_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_constructible<pod_deleted_copy_ctor>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_COPY_ASSIGNABLE)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<pod_deleted_copy_assign>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<pod_deleted_copy_assign>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_assignable<pod_deleted_copy_assign>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_DEFAULT_CONSTRUCTIBLE)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_default_constructible<pod_deleted_default_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_default_constructible<pod_deleted_default_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_default_constructible<pod_deleted_default_ctor>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_MOVE_CONSTRUCTIBLE) && defined(BOOST_MOVE_TT_CXX11_IS_MOVE_ASSIGNABLE)
   //The move traits use the copy operation, like std traits, when there is no move operation
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<pod_deleted_copy_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<pod_deleted_copy_assign>::value));
   #if !defined(BOOST_NO_CXX11_DEFAULTED_MOVES)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_move_constructible<pod_deleted_move_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<pod_deleted_move_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_constructible<pod_deleted_move_ctor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_move_assignable<pod_deleted_move_assign>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<pod_deleted_move_assign>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_assignable<pod_deleted_move_assign>::value));
   //The other members of these types are still trivial. Some compilers (e.g. GCC 4.8)
   //do not report these types as POD, so check only if the intrinsic is available.
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_CONSTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_constructible<pod_deleted_move_ctor>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_MOVE_ASSIGN)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_assignable<pod_deleted_move_ctor>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_COPY_ASSIGN)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_assignable<pod_deleted_move_assign>::value));
   #endif
   #if defined(BOOST_MOVE_PSEUDOBUILTIN_HAS_TRIVIAL_MOVE_CONSTRUCTOR)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_move_constructible<pod_deleted_move_assign>::value));
   #endif
   #endif   //!defined(BOOST_NO_CXX11_DEFAULTED_MOVES)
   #endif   //defined(BOOST_MOVE_TT_CXX11_IS_MOVE_CONSTRUCTIBLE) && defined(BOOST_MOVE_TT_CXX11_IS_MOVE_ASSIGNABLE)
   #endif   //!defined(BOOST_NO_CXX11_DELETED_FUNCTIONS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)

   #if !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_constructible<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_assignable<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_constructible<private_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_assignable<private_copy>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<abstract_trivial>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<abstract_trivial>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_constructible<abstract_trivial>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_constructible<abstract_trivial>::value));
}

}  //namespace pod_with_deleted_member_test

namespace pod_template_move_test
{

void test()
{
   //pod_template_move needs defaulted functions
   #if defined(BOOST_MOVE_TT_EXACT_MOVE_TRAITS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   #if defined(BOOST_MOVE_IS_POD)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_pod<pod_template_move>::value));
   #endif
   //The copy operations are the defaulted ones
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_constructible<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copy_assignable<pod_template_move>::value));
   //The move operations are the templates
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_move_constructible<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_move_assignable<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_constructible<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_constructible<pod_template_move>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_assignable<pod_template_move>::value));
   #endif   //BOOST_MOVE_TT_EXACT_MOVE_TRAITS
}

}  //namespace pod_template_move_test

namespace pod_template_copy_test
{

void test()
{
   //pod_template_copy needs defaulted functions
   #if defined(BOOST_MOVE_TT_EXACT_COPY_TRAITS) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   //The copy operations from a const lvalue are the templates
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_constructible<pod_template_copy>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_assignable<pod_template_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_constructible<pod_template_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<pod_template_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_constructible<pod_template_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_assignable<pod_template_copy>::value));
   #endif   //BOOST_MOVE_TT_EXACT_COPY_TRAITS
}

}  //namespace pod_template_copy_test

namespace std_pair_test
{

void test()
{
   using boost::move_detail::is_trivially_copy_assignable;
   using boost::move_detail::is_trivially_move_assignable;
   BOOST_MOVE_STATIC_ASSERT((is_trivially_copy_assignable<std::pair<int, int> >::value));
   BOOST_MOVE_STATIC_ASSERT((is_trivially_move_assignable<std::pair<int, int> >::value));
   //Assignment of a pair assigns through reference members
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<std::pair<int&, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<std::pair<int&, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<std::pair<int, int&> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<std::pair<int, int&> >::value));
   //Assignment of a pair with a const member is deleted
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<std::pair<const int, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<std::pair<const int, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<std::pair<int, const int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<std::pair<int, const int> >::value));
}

}  //namespace std_pair_test

namespace is_nothrow_swappable_test
{

//If the macro is defined, there are enough intrinsics and languages features
#if defined(BOOST_MOVE_TT_CXX11_IS_NOTHROW_SWAPPABLE)

//Empty class with a move constructor that can throw: std::swap can throw
struct empty_throwing_move
{
   empty_throwing_move() {}
   empty_throwing_move(const empty_throwing_move&) {}
   empty_throwing_move(empty_throwing_move&&) noexcept(false) {}
   empty_throwing_move& operator=(const empty_throwing_move&) { return *this; }
   empty_throwing_move& operator=(empty_throwing_move&&) noexcept(false) { return *this; }
};

//Moves are noexcept, but the swap found by argument dependent lookup can throw
struct throwing_adl_swap
{
   int i;
   friend void swap(throwing_adl_swap&, throwing_adl_swap&) noexcept(false) {}
};

//Moves can throw, but the swap found by argument dependent lookup is noexcept
struct nothrow_adl_swap
{
   nothrow_adl_swap() {}
   nothrow_adl_swap(const nothrow_adl_swap&) {}
   nothrow_adl_swap(nothrow_adl_swap&&) noexcept(false) {}
   nothrow_adl_swap& operator=(const nothrow_adl_swap&) { return *this; }
   nothrow_adl_swap& operator=(nothrow_adl_swap&&) noexcept(false) { return *this; }
   friend void swap(nothrow_adl_swap&, nothrow_adl_swap&) noexcept {}
};

#endif   //#if defined(BOOST_MOVE_TT_CXX11_IS_NOTHROW_SWAPPABLE)

void test()
{
   using boost::move_detail::is_nothrow_swappable;
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_swappable<int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_swappable<int*>::value));
   #if defined(BOOST_MOVE_IS_POD)
      BOOST_MOVE_STATIC_ASSERT((is_nothrow_swappable<pod_struct>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_NOTHROW_SWAPPABLE)
      BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_swappable<empty_throwing_move>::value));
      BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_swappable<throwing_adl_swap>::value));
      BOOST_MOVE_STATIC_ASSERT((is_nothrow_swappable<nothrow_adl_swap>::value));
      #if defined(BOOST_MOVE_TT_CXX11_IS_COPY_ASSIGNABLE) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
         //Not swappable: the copy assignment is deleted and there is no move assignment
         BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_swappable<pod_deleted_copy_assign>::value));
      #endif   //defined(BOOST_MOVE_TT_CXX11_IS_COPY_ASSIGNABLE) && !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   #endif   //BOOST_MOVE_TT_CXX11_IS_NOTHROW_SWAPPABLE
}

}  //namespace is_nothrow_swappable_test

namespace is_adl_swappable_test
{

struct no_swap {};

//swap found by argument dependent lookup (hidden friend)
struct friend_swap
{
   friend void swap(friend_swap&, friend_swap&) {}
};

//swap found by argument dependent lookup (namespace scope)
struct ns_swap {};
void swap(ns_swap&, ns_swap&) {}

//swap that returns a value
struct int_swap {};
int swap(int_swap&, int_swap&) { return 0; }

//Generic swap found by argument dependent lookup
template<class T>
struct tmpl {};

template<class T>
void swap(tmpl<T>&, tmpl<T>&) {}

//swap for pointers to a class, found by argument dependent lookup
struct ptr_swap {};
void swap(ptr_swap*&, ptr_swap*&) {}

//swap of a base class, found by argument dependent lookup for the derived class
struct base_swap {};
void swap(base_swap&, base_swap&) {}
struct derived_swap : base_swap {};

//A derived class with its own swap
struct derived_own_swap : base_swap {};
void swap(derived_own_swap&, derived_own_swap&) {}

//A generic swap found by argument dependent lookup, as std::swap is
namespace generic_ns {

struct generic_swap {};

template<class T>
void swap(T&, T&) {}

}  //namespace generic_ns

//A swap that is not callable as swap(x, y)
struct other_swap {};
void swap(other_swap&, int) {}

enum enum_type { enum_value };

//Proxies with a swap taking arguments by value (like std::vector<bool>::reference)
struct proxy_swap {};

void swap(proxy_swap, proxy_swap) {}

struct friend_proxy_swap
{
   friend void swap(friend_proxy_swap, friend_proxy_swap) {}
};

template<class T>
struct tmpl_proxy {};

template<class T>
void swap(tmpl_proxy<T>, tmpl_proxy<T>) {}

}  //namespace is_adl_swappable_test

//A swap declared in an enclosing namespace is not found by argument dependent lookup
void swap(is_adl_swappable_test::no_swap&, is_adl_swappable_test::no_swap&) {}

namespace is_adl_swappable_test
{

void test()
{
   using boost::move_detail::is_adl_swappable;
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<enum_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<no_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<no_swap*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<other_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<ptr_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<friend_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<ns_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<int_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable< tmpl<int> >::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<ptr_swap*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_swappable<derived_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<base_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<derived_own_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable<generic_ns::generic_swap>::value));
   //std::swap is found for types associated with namespace std
   BOOST_MOVE_STATIC_ASSERT((is_adl_swappable< std::pair<int, int> >::value));

   //swap(x, y) for rvalues
   using boost::move_detail::is_adl_rvalue_swappable;
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<enum_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<no_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<ns_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<friend_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable< tmpl<int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable<generic_ns::generic_swap>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_adl_rvalue_swappable< std::pair<int, int> >::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_rvalue_swappable<proxy_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_rvalue_swappable<friend_proxy_swap>::value));
   BOOST_MOVE_STATIC_ASSERT((is_adl_rvalue_swappable< tmpl_proxy<int> >::value));
}

}  //namespace is_adl_swappable_test

namespace is_unsigned_test
{

enum unsigned_enum { unsigned_enum_value = 1u };
enum signed_enum   { signed_enum_value = 1    };

void test()
{
   using boost::move_detail::is_unsigned;
   //Unsigned integer types and bool
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<bool>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<unsigned char>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<unsigned short>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<unsigned int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<unsigned long>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<const unsigned int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<volatile unsigned int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<std::size_t>::value));
   #ifdef BOOST_HAS_LONG_LONG
   BOOST_MOVE_STATIC_ASSERT((is_unsigned< ::boost::ulong_long_type>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned< ::boost::long_long_type>::value));
   #endif
   #ifndef BOOST_NO_CXX11_CHAR16_T
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<char16_t>::value));
   #endif
   #ifndef BOOST_NO_CXX11_CHAR32_T
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<char32_t>::value));
   #endif
   //char and wchar_t depend on the platform
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<char>::value == (char(0) < char(-1))));
   #ifndef BOOST_NO_INTRINSIC_WCHAR_T
   BOOST_MOVE_STATIC_ASSERT((is_unsigned<wchar_t>::value == (wchar_t(0) < wchar_t(-1))));
   #endif
   //Everything else is not unsigned
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<signed char>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<short>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<long>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<float>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<double>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<long double>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<void>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<unsigned int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<unsigned int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<unsigned_enum>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<signed_enum>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_unsigned<trivial_but_not_pod>::value));
}

}  //namespace is_unsigned_test

namespace is_trivially_copyable_test
{

struct user_copy
{
   user_copy() {}
   user_copy(const user_copy &) {}
};

struct user_copy_assign
{
   user_copy_assign &operator=(const user_copy_assign &) { return *this; }
};

struct user_destructor
{
   ~user_destructor() {}
};

void test()
{
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copyable<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copyable<int*>::value));
   #if defined(BOOST_MOVE_IS_POD)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copyable<pod_struct>::value));
   #endif
   #if defined(BOOST_MOVE_IS_TRIVIALLY_COPYABLE)
   //A user-provided default constructor does not affect it
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_copyable<trivial_but_not_pod>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copyable<user_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copyable<user_copy_assign>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copyable<user_destructor>::value));
   //User-provided move operations (and a deleted or private copy constructor)
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copyable<boost_move_type>::value));
}

}  //namespace is_trivially_copyable_test

namespace overaligned_type_test
{

#if !defined(BOOST_NO_ALIGNMENT)
//MSVC 14.0 rejects over-aligned types passed through an ellipsis (C2718)
struct BOOST_ALIGNMENT(64) overaligned_type
{
   int i;
   //Fills the alignment, to avoid padding warnings (MSVC C4324)
   char padding[64 - sizeof(int)];
};
#endif

void test()
{
   #if !defined(BOOST_NO_ALIGNMENT)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_constructible<overaligned_type>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_copy_assignable<overaligned_type>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_move_constructible<overaligned_type>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_move_assignable<overaligned_type>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_default_constructible<overaligned_type>::value));
   #endif
}

}  //namespace overaligned_type_test

namespace aligned_storage_test
{

template<class Storage, std::size_t Align>
struct test_static_object
{
   static void test()
   {
      static Storage static_object;
      BOOST_TEST(reinterpret_cast<std::size_t>(&static_object) % Align == 0);
   }
};

template<std::size_t Len, std::size_t Align>
void test_one()
{
   typedef typename boost::move_detail::aligned_storage<Len, Align>::type storage_t;
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::alignment_of<storage_t>::value >= Align));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::alignment_of<storage_t>::value % Align == 0));
   BOOST_MOVE_STATIC_ASSERT((sizeof(storage_t) >= Len));
   //The alignment of real objects: a local, an array element and a static object
   storage_t local;
   storage_t array[2];
   BOOST_TEST(reinterpret_cast<std::size_t>(&local) % Align == 0);
   BOOST_TEST(reinterpret_cast<std::size_t>(&array[1]) % Align == 0);
   test_static_object<storage_t, Align>::test();
}

template<std::size_t Align>
struct test_alignment
{
   static void test()
   {
      test_one<1, Align>();
      test_one<Align, Align>();
      test_one<Align + 1, Align>();
      test_one<3 * Align, Align>();
      test_alignment<Align * 2>::test();
   }
};

//Alignments from 1 to 4096
template<>
struct test_alignment<4096*2>
{
   static void test() {}
};

void test()
{
   test_alignment<1>::test();
   //Default alignment
   typedef boost::move_detail::aligned_storage<sizeof(double)>::type default_storage_t;
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::alignment_of<default_storage_t>::value >=
                             boost::move_detail::alignment_of<boost::move_detail::max_align_t>::value));
}

}  //namespace aligned_storage_test

namespace assignable_test
{

void test()
{
   //const objects, arrays and void can't be assigned
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<const int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<const int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_copy_assignable<void>::value));
   BOOST_MOVE_STATIC_ASSERT( (boost::move_detail::is_copy_assignable<int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_move_assignable<const int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_move_assignable<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<const int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_copy_assignable<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<const int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_move_assignable<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_copy_assignable<const int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_assignable<int[3]>::value));
}

}  //namespace assignable_test

namespace make_unsigned_test
{

void test()
{
   using boost::move_detail::is_same;
   using boost::move_detail::make_unsigned;
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<char>::type, unsigned char>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<signed char>::type, unsigned char>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<unsigned char>::type, unsigned char>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<int>::type, unsigned int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<unsigned int>::type, unsigned int>::value));
   //cv-qualifiers are kept
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<const int>::type, const unsigned int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<volatile short>::type, volatile unsigned short>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<const volatile long>::type, const volatile unsigned long>::value));
   //Character types map to the unsigned integer type of the same size
   BOOST_MOVE_STATIC_ASSERT((sizeof(make_unsigned<wchar_t>::type) == sizeof(wchar_t)));
   BOOST_MOVE_STATIC_ASSERT((make_unsigned<wchar_t>::type(-1) > 0u));
   #ifndef BOOST_NO_CXX11_CHAR16_T
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<char16_t>::type, unsigned short>::value));
   #endif
   #ifndef BOOST_NO_CXX11_CHAR32_T
   BOOST_MOVE_STATIC_ASSERT((sizeof(make_unsigned<char32_t>::type) == sizeof(char32_t)));
   BOOST_MOVE_STATIC_ASSERT((make_unsigned<char32_t>::type(-1) > 0u));
   #endif
   #if defined(__cpp_char8_t) && __cpp_char8_t >= 201811L
   BOOST_MOVE_STATIC_ASSERT((is_same<make_unsigned<char8_t>::type, unsigned char>::value));
   #endif
}

}  //namespace make_unsigned_test

namespace is_function_test
{

struct cls { void mem(); };

void test()
{
   using boost::move_detail::is_function;
   BOOST_MOVE_STATIC_ASSERT(( is_function<void()>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_function<int(int, ...)>::value));
   #if !defined(BOOST_NO_CXX11_REF_QUALIFIERS)
   //Qualified function types can't be referenced
   BOOST_MOVE_STATIC_ASSERT(( is_function<void() const>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_function<void() const volatile>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_function<void() &>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_function<void() const &&>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT((!is_function<int>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<const int>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<void>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<int[]>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<void(*)()>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<void (cls::*)()>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<cls>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_function<int&>::value));
}

}  //namespace is_function_test

namespace is_convertible_test
{

//Abstract class
struct abstract_base
{
   virtual ~abstract_base() = 0;
};

inline abstract_base::~abstract_base() {}

struct derived_from_abstract : abstract_base
{};

struct explicit_from_int
{
   explicit explicit_from_int(int) {}
};

#if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
struct move_only
{
   move_only() {}
   move_only(move_only&&) {}
   private:
   move_only(const move_only&);
};
#endif

void test()
{
   using boost::move_detail::is_convertible;
   //Any (cv) void converts to any (cv) void
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<void, void>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<const void, void>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<void, const volatile void>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int, void>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<void, int>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<int, long>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<int*, const int*>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<const int*, int*>::value));
   //No type converts to an array or a function type
   typedef int array_t[3];
   typedef void function_t();
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int*, array_t>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<array_t, array_t>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int*, int[]>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<function_t, function_t>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<function_t*, function_t>::value));
   //Arrays and functions convert to pointers and references
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<array_t, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<array_t&, array_t&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<array_t&, const array_t&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<function_t, function_t*>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<function_t&, function_t&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<int, const int>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<const int, int>::value));
   //No type converts to an abstract class, references and pointers to it are valid
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<derived_from_abstract, abstract_base>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<abstract_base&, abstract_base>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int, abstract_base>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<derived_from_abstract&, abstract_base&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<derived_from_abstract&, const abstract_base&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<derived_from_abstract*, abstract_base*>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<abstract_base*, derived_from_abstract*>::value));
   //Explicit constructors are not used
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int, explicit_from_int>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<int, const int&>::value));
   #if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
   //A source that is not a reference is an rvalue
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<move_only, move_only>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<move_only&, move_only>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int, int&>::value));
   BOOST_MOVE_STATIC_ASSERT(( is_convertible<int, int&&>::value));
   BOOST_MOVE_STATIC_ASSERT((!is_convertible<int&, int&&>::value));
   #endif
}

}  //namespace is_convertible_test

namespace is_copy_constructible_test
{

//Only a copy constructor from a non-const lvalue
struct nonconst_copy
{
   nonconst_copy() {}
   nonconst_copy(nonconst_copy&) {}
};

void test()
{
   using boost::move_detail::is_copy_constructible;
   BOOST_MOVE_STATIC_ASSERT(!(is_copy_constructible<void>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_copy_constructible<const void>::value));
   BOOST_MOVE_STATIC_ASSERT( (is_copy_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT( (is_copy_constructible<const int>::value));
   BOOST_MOVE_STATIC_ASSERT( (is_copy_constructible<int&>::value));
   #if defined(BOOST_MOVE_TT_CXX11_IS_COPY_CONSTRUCTIBLE)
   //The copy is made from a const lvalue
   BOOST_MOVE_STATIC_ASSERT(!(is_copy_constructible<nonconst_copy>::value));
   #endif
}

}  //namespace is_copy_constructible_test

namespace alignment_of_abstract_test
{

struct abstract_t
{
   virtual void f() = 0;
   virtual ~abstract_t() {}
};

void test()
{
   //The alignment of an abstract class can be obtained (it contains a pointer to the vtable)
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::alignment_of<abstract_t>::value %
                             boost::move_detail::alignment_of<void*>::value == 0));
}

}  //namespace alignment_of_abstract_test

namespace reference_converts_from_temporary_test
{

struct int_ref_proxy
{
   //A proxy that converts to a reference
   operator int&() const;
};

void test()
{
   using boost::move_detail::reference_converts_from_temporary;
   #if defined(BOOST_MOVE_REFERENCE_CONVERTS_FROM_TEMPORARY)
   BOOST_MOVE_STATIC_ASSERT(( reference_converts_from_temporary<const int&, int>::value));
   BOOST_MOVE_STATIC_ASSERT(( reference_converts_from_temporary<const long&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((!reference_converts_from_temporary<const int&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((!reference_converts_from_temporary<int&, int_ref_proxy>::value));
   BOOST_MOVE_STATIC_ASSERT((!reference_converts_from_temporary<int, int>::value));
   #else
   //Without the intrinsic the value is always false
   BOOST_MOVE_STATIC_ASSERT((!reference_converts_from_temporary<const int&, int>::value));
   #endif
}

}  //namespace reference_converts_from_temporary_test

namespace abstract_construct_test
{

//An abstract class can not be constructed, even if it has copy and move constructors
//(MSVC accepts the functional cast "T(t)" for an abstract class)
struct abstract_with_ctors
{
   virtual void f() = 0;
   abstract_with_ctors() {}
   abstract_with_ctors(const abstract_with_ctors &) {}
};

struct abstract_with_dtor
{
   virtual void f() = 0;
   virtual ~abstract_with_dtor() {}
};

void test()
{
   using namespace boost::move_detail;
   #if defined(BOOST_MOVE_TT_CXX11_IS_COPY_CONSTRUCTIBLE)
   BOOST_MOVE_STATIC_ASSERT(!(is_copy_constructible<abstract_with_ctors>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_copy_constructible<abstract_with_dtor>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_MOVE_CONSTRUCTIBLE)
   BOOST_MOVE_STATIC_ASSERT(!(is_move_constructible<abstract_with_ctors>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_move_constructible<abstract_with_dtor>::value));
   #endif
   #if defined(BOOST_MOVE_TT_CXX11_IS_DEFAULT_CONSTRUCTIBLE)
   BOOST_MOVE_STATIC_ASSERT(!(is_default_constructible<abstract_with_ctors>::value));
   #endif
}

}  //namespace abstract_construct_test

namespace destructible_test
{

#if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)
struct deleted_dtor
{
   ~deleted_dtor() = delete;
};
#endif

#if !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
class private_dtor
{
   ~private_dtor() = default;
};
#endif

void test()
{
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_destructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_destructible<int&>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_destructible<int[3]>::value));
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_trivially_destructible<pod_struct>::value));
   #if defined(BOOST_MOVE_TT_CXX11_IS_DESTRUCTIBLE)
   //Some intrinsics report deleted destructors as trivial
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_destructible<deleted_dtor>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_destructible<deleted_dtor[2]>::value));
   #endif
   #if !defined(BOOST_NO_CXX11_DEFAULTED_FUNCTIONS)
   //The destructor is trivial but private
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_destructible<private_dtor>::value));
   #endif
   //An array of unknown bound can not be destroyed
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_destructible<int[]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_destructible<int[]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_trivially_destructible<pod_struct[]>::value));
}

}  //namespace destructible_test

namespace is_constructible_test
{

struct point
{
   int x, y;
   point();
   point(int);
   point(int, int*);
   point(int, int, int*);
   point(int, int, int, int*);
   point(int, int, int, int, int, int, int, int*);
   point(int, int, int, int, int, int, int, int, int*);
};

struct from_ptr
{
   from_ptr(int*);
};

struct abstract_type
{
   abstract_type();
   virtual void f() = 0;
};

//A class-specific operator new that can not be used does not change the result
class private_new
{
   static void *operator new(std::size_t);
   static void *operator new(std::size_t, void *);
   public:
   private_new();
   private_new(int, int);
};

#if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)

struct deleted_new
{
   static void *operator new(std::size_t) = delete;
   static void *operator new(std::size_t, void *) = delete;
   deleted_new();
   deleted_new(int, int);
};

struct deleted_ctor
{
   deleted_ctor(int) = delete;
   deleted_ctor(int, int);
};

#endif   //!defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)

void test()
{
   using boost::move_detail::is_constructible;
   //0 arguments
   BOOST_MOVE_STATIC_ASSERT((is_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<from_ptr>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<abstract_type>::value));
   //1 argument
   BOOST_MOVE_STATIC_ASSERT((is_constructible<int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<from_ptr, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<from_ptr, int>::value));
   //A cast is not a construction
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<std::size_t, int*>::value));
   //References
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<int&>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<int&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<const int&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<const int&, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point&, point&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<int&, const int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point&, int&>::value));
   #if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
   BOOST_MOVE_STATIC_ASSERT((is_constructible<int&&, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<int&&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<int&, int>::value));
   #endif
   //2, 3, 4, 8 and 9 arguments (the negative cases are the reversed lists)
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int, int, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*, int, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int, int, int, int, int, int, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*, int, int, int, int, int, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<point, int, int, int, int, int, int, int, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<point, int*, int, int, int, int, int, int, int, int>::value));
   //Class-specific operator new
   BOOST_MOVE_STATIC_ASSERT((is_constructible<private_new>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<private_new, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<private_new, int*>::value));
   #if !defined(BOOST_NO_CXX11_DELETED_FUNCTIONS)
   BOOST_MOVE_STATIC_ASSERT((is_constructible<deleted_new>::value));
   BOOST_MOVE_STATIC_ASSERT((is_constructible<deleted_new, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<deleted_new, int*>::value));
   #if defined(BOOST_MOVE_TT_CXX11_DELETED_FUNCTION_SFINAE)
   //MSVC 12.0 (Visual 2013) does not detect deleted functions
   BOOST_MOVE_STATIC_ASSERT(!(is_constructible<deleted_ctor, int>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT((is_constructible<deleted_ctor, int, int>::value));
   #endif
}

}  //namespace is_constructible_test

namespace is_nothrow_constructible_assignable_test
{

struct nothrow_from_int
{
   nothrow_from_int(int) BOOST_NOEXCEPT;
   nothrow_from_int &operator=(int) BOOST_NOEXCEPT;
};

struct throwing_from_int
{
   throwing_from_int(int);
   throwing_from_int &operator=(int);
};

//The copy and move traits are specialized for this type
struct specialized
{
   specialized();
   specialized(const specialized &);
   specialized &operator=(const specialized &);
};

struct several_args
{
   several_args() BOOST_NOEXCEPT;
   several_args(int, int) BOOST_NOEXCEPT;
   several_args(int, int, int);
   several_args(int, int*) BOOST_NOEXCEPT;
   several_args(int*, int);
   several_args(int, int, int, int, int, int, int, int, int*) BOOST_NOEXCEPT;
   several_args(int*, int, int, int, int, int, int, int, int);
};

struct throwing_default
{
   throwing_default();
};

}  //namespace is_nothrow_constructible_assignable_test

namespace boost {
namespace move_detail {

template<>
struct is_nothrow_copy_constructible< ::is_nothrow_constructible_assignable_test::specialized>
{  static const bool value = true;  };

template<>
struct is_nothrow_move_constructible< ::is_nothrow_constructible_assignable_test::specialized>
{  static const bool value = true;  };

}  //namespace move_detail {
}  //namespace boost {

namespace is_nothrow_constructible_assignable_test
{

void test()
{
   using boost::move_detail::is_nothrow_constructible;
   using boost::move_detail::is_nothrow_assignable;
   //The value is false if the result is not known, so the positive cases
   //are checked only if the result is known
   #if !defined(BOOST_NO_CXX11_NOEXCEPT)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<int, long>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<nothrow_from_int, int>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<throwing_from_int, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<nothrow_from_int, int*>::value));
   //Copy and move construction use their traits, also if noexcept is not available
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<int, const int &>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<specialized, specialized>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<specialized, const specialized &>::value));
   #if defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<specialized, boost::rv<specialized> >::value));
   #endif
   #if !defined(BOOST_NO_CXX11_NOEXCEPT)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<int&, int&>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<int&, const int&>::value));
   #endif
   //Zero and several arguments
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<int, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<throwing_default>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<throwing_from_int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<several_args, int, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<several_args, int*, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<several_args, int*, int*>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<several_args, int*, int, int, int, int, int, int, int, int>::value));
   #if !defined(BOOST_NO_CXX11_NOEXCEPT)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<several_args>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<several_args, int, int>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<several_args, int, int*>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_constructible<several_args, int, int, int, int, int, int, int, int, int*>::value));
   #endif
   //A cast is not a construction
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<std::size_t, int*>::value));

   #if !defined(BOOST_NO_CXX11_NOEXCEPT) && (defined(BOOST_MOVE_IS_ASSIGNABLE) || defined(BOOST_MOVE_IS_NOTHROW_ASSIGNABLE))
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_assignable<int&, long>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_assignable<nothrow_from_int&, int>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_assignable<throwing_from_int&, int>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_assignable<nothrow_from_int&, int*>::value));
   //An rvalue of a scalar type can not be assigned
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_assignable<int, int>::value));
}

}  //namespace is_nothrow_constructible_assignable_test

namespace array_nothrow_test
{

struct from_any
{
   from_any();
   template<class U> from_any(const U&);
};

template<class T>
void instantiate()
{
   //Since C++20 an array can be constructible from an array rvalue. The traits
   //compile and the value is the std value or false (the value is not checked).
   const bool b[] =
      { boost::move_detail::is_nothrow_move_constructible<T>::value
      , boost::move_detail::is_nothrow_constructible<T, T>::value
      , boost::move_detail::is_nothrow_move_assignable<T>::value };
   (void)b;
   //An array can not be assigned
   BOOST_MOVE_STATIC_ASSERT(!(boost::move_detail::is_nothrow_move_assignable<T>::value));
}

void test()
{
   instantiate<bool[2]>();
   instantiate<void*[2]>();
   instantiate<int[2]>();
   instantiate<from_any[2]>();
}

}  //namespace array_nothrow_test

namespace void_test
{

//void has no copy or move operations: the traits are false and compile
template<class T>
void test_void()
{
   using namespace boost::move_detail;
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_constructible<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_constructible<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_constructible<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_constructible<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_swappable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_copy_constructible<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_move_assignable<T>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_constructible<int, T>::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<typename add_rvalue_reference<T>::type, T>::value));
}

void test()
{
   test_void<void>();
   test_void<const void>();
   test_void<volatile void>();
   test_void<const volatile void>();
}

}  //namespace void_test

//The traits must not instantiate the definitions of the copy operations: they are
//an error in a container of move-only elements. Some old compilers have problems with this
namespace copy_not_instantiated_test
{

template<class T>
void copy_element(const T &t)
{
   T copy(t);
   (void)copy;
}

//Copyable and movable
template<class T>
class copymovable_box
{
   BOOST_COPYABLE_AND_MOVABLE(copymovable_box)
   public:
   copymovable_box() : m_t() {}
   copymovable_box(const copymovable_box &x) : m_t()
      { copy_element(x.m_t); }
   copymovable_box(BOOST_RV_REF(copymovable_box))
      : m_t() {}
   copymovable_box & operator=(BOOST_COPY_ASSIGN_REF(copymovable_box) x)
      { copy_element(x.m_t); return *this; }
   copymovable_box & operator=(BOOST_RV_REF(copymovable_box))
      { return *this; }

   private:
   T m_t;
};

//Copyable, without move operations
template<class T>
class copyable_box
{
   public:
   copyable_box() : m_t() {}
   copyable_box(const copyable_box &x)
      : m_t() { copy_element(x.m_t); }
   copyable_box & operator=(const copyable_box &x)
      { copy_element(x.m_t); return *this; }
   private:
   T m_t;
};

template<class Box>
void test_copy()
{
   using namespace boost::move_detail;
   BOOST_MOVE_STATIC_ASSERT((is_copy_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT((is_copy_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_copy_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_copy_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copyable<Box>::value));
   //An array is trivially copied only if its elements are
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_copy_constructible<Box[2]>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_constructible<Box[2]>::value));
}

template<class Box>
void test_move()
{
   using namespace boost::move_detail;
   BOOST_MOVE_STATIC_ASSERT((is_move_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT((is_move_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_trivially_move_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_move_constructible<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_memmove_move_assignable<Box>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_swappable<Box>::value));
}

void test()
{
   test_copy< copymovable_box<boost_move_type> >();
   test_move< copymovable_box<boost_move_type> >();
   test_copy< copyable_box<boost_move_type> >();
   test_move< copyable_box<boost_move_type> >();
}

}  //namespace copy_not_instantiated_test

namespace pair_nothrow_test {

struct throwing_copy
{
   throwing_copy(){}
   throwing_copy(const throwing_copy &){}
   throwing_copy & operator=(const throwing_copy &){  return *this;  }
   #if !defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
   throwing_copy(throwing_copy &&) BOOST_NOEXCEPT {}
   throwing_copy & operator=(throwing_copy &&) BOOST_NOEXCEPT {  return *this;  }
   #endif
};

struct throwing_move
{
   throwing_move(){}
   throwing_move(const throwing_move &){}
   throwing_move & operator=(const throwing_move &){  return *this;  }
};

#if !defined(BOOST_NO_CXX11_NOEXCEPT)

//The move operations of std::pair are conditionally noexcept, so both results must be the same
template<class P>
void test_same_as_noexcept()
{
   using namespace boost::move_detail;
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_constructible<P>::value == noexcept(P(declval<P>()))));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_assignable<P>::value == noexcept(declval<P&>() = declval<P>())));
}

#endif

void test()
{
   using namespace boost::move_detail;
   typedef std::pair<int, int>            ints;
   typedef std::pair<int, throwing_copy>  copies;
   typedef std::pair<throwing_move, int>  moves;

   BOOST_MOVE_STATIC_ASSERT((is_nothrow_copy_constructible<ints>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_copy_assignable<ints>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_constructible<ints>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_assignable<ints>::value));

   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_constructible<copies>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<copies>::value));

   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_constructible<moves>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<moves>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_constructible<moves>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<moves>::value));

   //The assignment of a pair with a const member is deleted
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<std::pair<const int, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<std::pair<int, const int> >::value));

   //A reference member assigns the referenced object
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_copy_assignable<std::pair<int&, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_copy_assignable<std::pair<throwing_copy&, int> >::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<std::pair<throwing_copy&, int> >::value));

   #if !defined(BOOST_NO_CXX11_NOEXCEPT)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_constructible<copies>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_assignable<copies>::value));
   test_same_as_noexcept<ints>();
   test_same_as_noexcept<copies>();
   test_same_as_noexcept<moves>();
   test_same_as_noexcept<std::pair<int&, int> >();
   test_same_as_noexcept<std::pair<ints, copies> >();
   #endif
}

}  //namespace pair_nothrow_test

namespace move_deduced_type_test
{

template<class Expected, class U>
void check_deduced(BOOST_FWD_REF(U))
{
   BOOST_MOVE_STATIC_ASSERT((boost::move_detail::is_same<Expected, U>::value));
}

//The trait is the type deduced from boost::move
template<class T>
void test_type()
{
   T x = T();
   check_deduced<typename boost::move_detail::move_deduced_type<T>::type>(boost::move(x));
}

void test()
{
   using namespace boost::move_detail;
   test_type<int>();
   test_type<int*>();
   test_type<copyable>();
   test_type<std::pair<int, int> >();
   movable m;
   check_deduced<move_deduced_type<movable>::type>(boost::move(m));
   copy_movable c;
   check_deduced<move_deduced_type<copy_movable>::type>(boost::move(c));

   #if defined(BOOST_NO_CXX11_RVALUE_REFERENCES)
   BOOST_MOVE_STATIC_ASSERT((is_same<move_deduced_type<movable>::type, boost::rv<movable> >::value));
   BOOST_MOVE_STATIC_ASSERT((is_same<move_deduced_type<copy_movable>::type, boost::rv<copy_movable> >::value));
   #else
   BOOST_MOVE_STATIC_ASSERT((is_same<move_deduced_type<movable>::type, movable>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT((is_same<move_deduced_type<copyable>::type, copyable>::value));
}

}  //namespace move_deduced_type_test

namespace nothrow_move_of_copy_only_test {

//The class has no move operations, so the copy operations are used to move it
struct nothrow_copy
{
   nothrow_copy(const nothrow_copy &) BOOST_NOEXCEPT;
   nothrow_copy &operator=(const nothrow_copy &) BOOST_NOEXCEPT;
   ~nothrow_copy();
};

struct throwing_copy
{
   throwing_copy(const throwing_copy &);
   throwing_copy &operator=(const throwing_copy &);
   ~throwing_copy();
};

void test()
{
   using namespace boost::move_detail;
   #if !defined(BOOST_NO_CXX11_NOEXCEPT)
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_constructible<nothrow_copy>::value));
   BOOST_MOVE_STATIC_ASSERT((is_nothrow_move_assignable<nothrow_copy>::value));
   #endif
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_constructible<throwing_copy>::value));
   BOOST_MOVE_STATIC_ASSERT(!(is_nothrow_move_assignable<throwing_copy>::value));
}

}  //namespace nothrow_move_of_copy_only_test

int main()
{
   trivially_memcopyable_test::test();
   is_pod_test::test();
   trivial_but_not_pod_test::test();
   pod_with_deleted_member_test::test();
   pod_template_move_test::test();
   pod_template_copy_test::test();
   std_pair_test::test();
   pair_nothrow_test::test();
   is_nothrow_swappable_test::test();
   is_adl_swappable_test::test();
   is_unsigned_test::test();
   is_trivially_copyable_test::test();
   overaligned_type_test::test();
   aligned_storage_test::test();
   assignable_test::test();
   make_unsigned_test::test();
   is_function_test::test();
   is_convertible_test::test();
   is_copy_constructible_test::test();
   alignment_of_abstract_test::test();
   abstract_construct_test::test();
   reference_converts_from_temporary_test::test();
   destructible_test::test();
   is_constructible_test::test();
   is_nothrow_constructible_assignable_test::test();
   array_nothrow_test::test();
   void_test::test();
   copy_not_instantiated_test::test();
   move_deduced_type_test::test();
   nothrow_move_of_copy_only_test::test();
   return boost::report_errors();
}
