#//////////////////////////////////////////////////////////////////////////////
#//
#// (C) Copyright Ion Gaztanaga 2015-2015.
#// Distributed under the Boost Software License, Version 1.0.
#// (See accompanying file LICENSE_1_0.txt or copy at
#// http://www.boost.org/LICENSE_1_0.txt)
#//
#// See http://www.boost.org/libs/move for documentation.
#//
#//////////////////////////////////////////////////////////////////////////////
#
#ifndef BOOST_CONFIG_HPP
#  include <boost/config.hpp>
#endif
#if defined(_LIBCPP_VERSION)
   #if defined(__clang__)
      #define BOOST_MOVE_STD_NS_GCC_DIAGNOSTIC_PUSH
      #pragma GCC diagnostic push
      #pragma GCC diagnostic ignored "-Wc++11-extensions"
      //libc++ >= 23 pushes "#pragma clang attribute" regions in _LIBCPP_BEGIN_NAMESPACE_STD
      //that are unused if only classes are declared (see https://github.com/boostorg/move/issues/67)
      #if defined(__has_warning)
         #if __has_warning("-Wpragma-clang-attribute")
            #pragma GCC diagnostic ignored "-Wpragma-clang-attribute"
         #endif
      #endif
   #endif
   #define BOOST_MOVE_STD_NS_BEG _LIBCPP_BEGIN_NAMESPACE_STD
   #define BOOST_MOVE_STD_NS_END _LIBCPP_END_NAMESPACE_STD
#elif defined(BOOST_GNU_STDLIB) && defined(_GLIBCXX_BEGIN_NAMESPACE_VERSION)  //GCC >= 4.6
   //libstdc++ macros reopen inline namespaces without "inline" and clang warns about that
   //outside system headers. Clang <= 10 has no option to disable that warning, so add
   //"inline" (an extension in C++03) when those macros are not empty.
   #if defined(__clang__)
      #define BOOST_MOVE_STD_NS_GCC_DIAGNOSTIC_PUSH
      #pragma GCC diagnostic push
      #pragma GCC diagnostic ignored "-Wc++11-extensions"
   #endif
   #if defined(__clang__) && defined(_GLIBCXX_INLINE_VERSION) && _GLIBCXX_INLINE_VERSION
      #define BOOST_MOVE_STD_NS_BEG namespace std _GLIBCXX_VISIBILITY(default) { inline _GLIBCXX_BEGIN_NAMESPACE_VERSION
   #else
      #define BOOST_MOVE_STD_NS_BEG namespace std _GLIBCXX_VISIBILITY(default) { _GLIBCXX_BEGIN_NAMESPACE_VERSION
   #endif
   #define BOOST_MOVE_STD_NS_END _GLIBCXX_END_NAMESPACE_VERSION  } // namespace
#elif defined(BOOST_GNU_STDLIB) && defined(_GLIBCXX_BEGIN_NAMESPACE)  //GCC >= 4.2
   #define BOOST_MOVE_STD_NS_BEG _GLIBCXX_BEGIN_NAMESPACE(std)
   #define BOOST_MOVE_STD_NS_END _GLIBCXX_END_NAMESPACE
#elif defined(BOOST_DINKUMWARE_STDLIB)
   #define BOOST_MOVE_STD_NS_BEG _STD_BEGIN
   #define BOOST_MOVE_STD_NS_END _STD_END
#else
   #define BOOST_MOVE_STD_NS_BEG namespace std {
   #define BOOST_MOVE_STD_NS_END }
#endif

//To be used inside BOOST_MOVE_STD_NS_BEG/END, only for types that libstdc++ (new ABI)
//declares in the inline namespace std::__cxx11 (basic_string, list...)
#if defined(BOOST_GNU_STDLIB) && defined(_GLIBCXX_BEGIN_NAMESPACE_CXX11)  //GCC >= 5
   #if defined(__clang__) && _GLIBCXX_USE_CXX11_ABI
      #define BOOST_MOVE_STD_NS_CXX11_BEG inline _GLIBCXX_BEGIN_NAMESPACE_CXX11
   #else
      #define BOOST_MOVE_STD_NS_CXX11_BEG _GLIBCXX_BEGIN_NAMESPACE_CXX11
   #endif
   #define BOOST_MOVE_STD_NS_CXX11_END _GLIBCXX_END_NAMESPACE_CXX11
#else
   #define BOOST_MOVE_STD_NS_CXX11_BEG
   #define BOOST_MOVE_STD_NS_CXX11_END
#endif

#if defined(_MSC_VER) && (_MSC_VER >= 1915)
   #define BOOST_MOVE_STD_NS_MSVC_WARNING_PUSH
   #pragma warning (push)
   #pragma warning (disable : 4643) // Forward declaring 'X' in namespace std is not permitted by the C++ Standard
#endif
