// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Compile-only (Windows): EBGeometry.hpp after <windows.h> and <objbase.h>, whose min, max and interface macros it
// must set aside while its headers are read and restore after. It is built without this project's platform flags,
// as a project that pulls EBGeometry in builds it, and so without NOMINMAX, which such a project need not define.
// MSVC's <windows.h> defines min and max in C++; MinGW-w64's defines them for C only, so what is checked is that each
// macro is defined after as it was before.

#include <windows.h>

// After <windows.h>, which it needs.
#include <objbase.h>

#if defined(min)
#define WINDOWS_HEADERS_HAD_MIN
#endif
#if defined(max)
#define WINDOWS_HEADERS_HAD_MAX
#endif
#if !defined(interface)
#error "<objbase.h> did not define interface"
#endif

#include "../EBGeometry.hpp"

#if defined(WINDOWS_HEADERS_HAD_MIN) != defined(min) || defined(WINDOWS_HEADERS_HAD_MAX) != defined(max) || \
  !defined(interface)
#error "EBGeometry.hpp did not restore the macros of <windows.h>"
#endif

#if defined(WINDOWS_HEADERS_HAD_MIN)
int
windowsHeadersMinimum(const int a_a, const int a_b)
{
  return min(a_a, a_b);
}
#endif

EBGeometry::SurfaceSelector
windowsHeadersInterface()
{
#pragma push_macro("interface")
#undef interface
  return EBGeometry::SurfaceSelector::interface(1U, 0U);
#pragma pop_macro("interface")
}
