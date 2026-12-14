// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// The few operating-system calls the tests make, under one name on POSIX systems and on Windows: the process id
// (a scratch directory private to one test process) and the file descriptors of the standard streams (to capture
// what a call prints to stderr). Test infrastructure only.

#ifndef EBGEOMETRY_TEST_PLATFORM_HPP
#define EBGEOMETRY_TEST_PLATFORM_HPP

#include <cstdio>

#if defined(_WIN32)
#include <io.h>
#include <process.h>
#else
#include <unistd.h>
#endif

namespace TestPlatform {

/** @brief The file descriptor of stderr. */
inline constexpr int StderrFd = 2;

/** @brief This process's id. */
inline long
processId()
{
#if defined(_WIN32)
  return static_cast<long>(_getpid());
#else
  return static_cast<long>(::getpid());
#endif
}

/** @brief A new descriptor for the file a_fd refers to (dup). */
inline int
duplicate(const int a_fd)
{
#if defined(_WIN32)
  return _dup(a_fd);
#else
  return ::dup(a_fd);
#endif
}

/** @brief Makes a_to refer to the file a_from refers to (dup2). */
inline int
redirect(const int a_from, const int a_to)
{
#if defined(_WIN32)
  return _dup2(a_from, a_to);
#else
  return ::dup2(a_from, a_to);
#endif
}

/** @brief Closes a descriptor. */
inline int
closeDescriptor(const int a_fd)
{
#if defined(_WIN32)
  return _close(a_fd);
#else
  return ::close(a_fd);
#endif
}

/** @brief The descriptor of a C stream (fileno). */
inline int
descriptorOf(std::FILE* a_file)
{
#if defined(_WIN32)
  return _fileno(a_file);
#else
  return ::fileno(a_file);
#endif
}

} // namespace TestPlatform

#endif // EBGEOMETRY_TEST_PLATFORM_HPP
