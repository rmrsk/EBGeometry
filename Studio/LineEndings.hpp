// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// The line endings of a model's text as ebgstudio writes it: a file is read as it is, CRLF line endings (as an editor
// on Windows writes them) included, which the language reads as whitespace. What the studio adds to such a text (the
// writer's edits, a line typed in its editor) ends in LF, so before a text is written, a text that has any CRLF line
// ending gets CRLF on every line, instead of a mix of the two.

#ifndef EBGSTUDIO_LINEENDINGS_HPP
#define EBGSTUDIO_LINEENDINGS_HPP

#include <string>

namespace Studio {

// a_text with CRLF line endings throughout when it has any, else as it is.
inline std::string
withOneLineEnding(const std::string& a_text)
{
  if (a_text.find("\r\n") == std::string::npos) {
    return a_text;
  }

  std::string out;

  out.reserve(a_text.size() + a_text.size() / 32);

  for (size_t i = 0; i < a_text.size(); i++) {
    if (a_text[i] == '\n' && (i == 0 || a_text[i - 1] != '\r')) {
      out += '\r';
    }

    out += a_text[i];
  }

  return out;
}

} // namespace Studio

#endif // EBGSTUDIO_LINEENDINGS_HPP
