// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Shared helpers for death tests: run an operation in a forked child and check that it aborts
// (SIGABRT), which is how EBGEOMETRY_REQUIRE and EBGEOMETRY_EXPECT signal a failed check. Not part of
// the library itself -- test infrastructure only.
//
// EBGEOMETRY_REQUIRE is always on, so its death tests run in every build. EBGEOMETRY_EXPECT is a no-op
// unless EBGEOMETRY_ENABLE_ASSERTIONS is defined, so callers guard those death tests on that macro.
//
// Windows has no fork(): there a death test skips (Catch2's SKIP, which ends the test case), and the rest of the
// suite runs.

#ifndef EBGEOMETRY_TEST_DEATH_HPP
#define EBGEOMETRY_TEST_DEATH_HPP

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <sys/wait.h>
#include <unistd.h>
#endif

#if defined(__linux__)
#include <sys/prctl.h>
#endif

#include <catch2/catch_test_macros.hpp>

// Run a_fn in a forked child. Returns what the child wrote to stderr if it terminated via SIGABRT,
// and std::nullopt otherwise. If the operation wrongly returns without aborting, the child calls
// _exit(0) -- bypassing atexit handlers so a sanitizer leak check on the deliberately-abandoned child
// state is not run.
template <class F>
static std::optional<std::string>
abortMessage(F&& a_fn)
{
#if defined(_WIN32)
  (void)a_fn;

  SKIP("death tests need fork(), which Windows does not have");

  return std::nullopt;
#else
  std::FILE* captured = std::tmpfile();

  if (captured == nullptr) {
    return std::nullopt;
  }

  // Flushed first, or the child would write the parent's buffered output a second time.
  (void)std::fflush(nullptr);

  const pid_t pid = fork();

  if (pid == 0) {
    // Silence the child: the expected diagnostic goes to the capture file, and Catch2's own
    // SIGABRT-handler summary (stdout, reported as a failure of the child's copy of the test) would
    // otherwise clutter the parent test's output and read like a real failure.
    // (Release builds with glibc's fortified headers reject discarding these results via a cast.)
    if (std::freopen("/dev/null", "w", stdout) == nullptr || dup2(fileno(captured), STDERR_FILENO) < 0) {
      _exit(1);
    }

#if defined(__linux__)
    // No core dump for the expected abort: a system crash reporter (apport) can take a second over each one.
    (void)prctl(PR_SET_DUMPABLE, 0, 0, 0, 0);
#endif

    a_fn();

    _exit(0);
  }

  int status = 0;

  (void)waitpid(pid, &status, 0);

  std::string message;

  std::rewind(captured);

  for (int c = std::fgetc(captured); c != EOF; c = std::fgetc(captured)) {
    message.push_back(static_cast<char>(c));
  }

  std::fclose(captured);

  if ((WIFSIGNALED(status) != 0) && (WTERMSIG(status) == SIGABRT)) {
    return message;
  }

  return std::nullopt;
#endif
}

// True iff a_fn aborts (SIGABRT) when run in a forked child.
template <class F>
static bool
aborts(F&& a_fn)
{
  return abortMessage(std::forward<F>(a_fn)).has_value();
}

// True iff a_fn aborts and its stderr output contains a_expected.
template <class F>
static bool
abortsWith(F&& a_fn, const std::string& a_expected)
{
  const auto message = abortMessage(std::forward<F>(a_fn));

  return message.has_value() && message->find(a_expected) != std::string::npos;
}

// One row of a table of death tests: an operation that must abort, and text its message must contain.
struct AbortCase
{
  std::function<void()> m_run;
  std::string           m_message;
};

// Requires each row's operation to abort with its message: one assertion per row, which names the row's message
// when it fails.
static inline void
requireAbortsWith(const std::vector<AbortCase>& a_cases)
{
  for (const auto& row : a_cases) {
    INFO("expected: " << row.m_message);
    REQUIRE(abortsWith(row.m_run, row.m_message));
  }
}

// True iff a_fn, run in a forked child that then exits through std::exit (running the static
// destructors), ends with exit status 0. For checking what happens at program exit, where any failure
// (an abort, a crash, or a nonzero status) counts.
template <class F>
static bool
exitsCleanly(F&& a_fn)
{
#if defined(_WIN32)
  (void)a_fn;

  SKIP("exit tests need fork(), which Windows does not have");

  return false;
#else
  // Flushed first, or the child would write the parent's buffered output a second time.
  (void)std::fflush(nullptr);

  const pid_t pid = fork();

  if (pid == 0) {
    if (std::freopen("/dev/null", "w", stdout) == nullptr || std::freopen("/dev/null", "w", stderr) == nullptr) {
      _exit(1);
    }

    a_fn();

    std::exit(0);
  }

  int status = 0;

  (void)waitpid(pid, &status, 0);

  return (WIFEXITED(status) != 0) && (WEXITSTATUS(status) == 0);
#endif
}

// The name the EBGEOMETRY_EXPECT death tests use.
template <class F>
static bool
abortsUnderAssertions(F&& a_fn)
{
  return aborts(std::forward<F>(a_fn));
}

#endif // EBGEOMETRY_TEST_DEATH_HPP
