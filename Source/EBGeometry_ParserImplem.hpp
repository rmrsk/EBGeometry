// SPDX-FileCopyrightText: 2022 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ParserImplem.hpp
 * @brief  Implementation of EBGeometry_Parser.hpp
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_PARSERIMPLEM_HPP
#define EBGEOMETRY_PARSERIMPLEM_HPP

// Std includes
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <locale>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

// Our includes
#include "EBGeometry_Math.hpp"
#include "EBGeometry_Parser.hpp"
#include "EBGeometry_Soup.hpp"

namespace EBGeometry {

inline Parser::FileType
Parser::getFileType(const std::string& a_filename)
{
  auto ft = Parser::FileType::Unsupported;

  const std::string ext = a_filename.substr(a_filename.find_last_of('.') + 1);

  if (ext == "stl" || ext == "STL") {
    ft = Parser::FileType::STL;
  }
  else if (ext == "ply" || ext == "PLY") {
    ft = Parser::FileType::PLY;
  }
  else if (ext == "vtk" || ext == "VTK") {
    ft = Parser::FileType::VTK;
  }
  else if (ext == "obj" || ext == "OBJ") {
    ft = Parser::FileType::OBJ;
  }

  return ft;
}

inline static Parser::Encoding
Parser::getFileEncoding(const std::string& a_filename)
{
  Parser::Encoding encoding = Parser::Encoding::Unknown;

  const Parser::FileType ft = Parser::getFileType(a_filename);

  switch (ft) {
  case Parser::FileType::STL: {
    std::ifstream is(a_filename, std::istringstream::in | std::ios::binary);
    is.imbue(std::locale::classic());

    if (is.good()) {
      char chars[256];
      is.read(chars, 256);

      std::string buffer(chars, static_cast<size_t>(is.gcount()));
      std::transform(buffer.begin(), buffer.end(), buffer.begin(), ::tolower);

      if (buffer.find("solid") != std::string::npos && buffer.find('\n') != std::string::npos &&
          buffer.find("facet") != std::string::npos && buffer.find("normal") != std::string::npos) {

        encoding = Parser::Encoding::ASCII;
      }
      else {
        encoding = Parser::Encoding::Binary;
      }
    }

    break;
  }
  case Parser::FileType::PLY: {
    std::ifstream is(a_filename, std::istringstream::in | std::ios::binary);
    is.imbue(std::locale::classic());
    if (is.good()) {

      std::string line;
      std::string str1;
      std::string str2;

      // Ignore first line.
      std::getline(is, line);
      std::getline(is, line);

      std::stringstream ss(line);
      ss.imbue(std::locale::classic());

      ss >> str1 >> str2;

      if (str2 == "ascii") {
        encoding = Parser::Encoding::ASCII;
      }
      else if (str2 == "binary_little_endian") {
        encoding = Parser::Encoding::Binary;
      }
      else if (str2 == "binary_big_endian") {
        encoding = Parser::Encoding::Binary;
      }
    }

    break;
  }
  case Parser::FileType::VTK: {
    std::ifstream is(a_filename, std::istringstream::in | std::ios::binary);
    is.imbue(std::locale::classic());
    if (is.good()) {

      std::string line;
      std::string str1;

      // Read first line (version identifier)
      std::getline(is, line);
      std::getline(is, line); // header/title
      std::getline(is, line); // format line

      std::stringstream ss(line);
      ss.imbue(std::locale::classic());

      ss >> str1;

      if (str1 == "ASCII") {
        encoding = Parser::Encoding::ASCII;
      }
      else if (str1 == "BINARY") {
        encoding = Parser::Encoding::Binary;
      }
    }

    break;
  }
  case Parser::FileType::OBJ: {
    // Wavefront OBJ is a plain-text (ASCII) format.
    encoding = Parser::Encoding::ASCII;

    break;
  }
  default: {
    break;
  }
  }

  return encoding;
}

namespace ParserDetail {

/**
 * @brief Open a file for reading, or throw.
 * @details Every stream the readers parse numbers from is imbued with the classic "C" locale (here and where each is
 * declared), so that a program's global C++ locale (std::locale::global) with a decimal comma cannot make "0.5" read
 * as 0.
 * @param[in] a_filename File to open.
 * @param[in] a_mode     Open mode.
 * @return The open stream.
 * @throws Parser::ParseError if the file cannot be opened.
 */
inline std::ifstream
open(const std::string& a_filename, const std::ios::openmode a_mode = std::ios::in)
{
  std::ifstream stream(a_filename, a_mode);
  stream.imbue(std::locale::classic());

  if (!stream.is_open()) {
    throw Parser::ParseError(a_filename, 0, "cannot open the file");
  }

  return stream;
}

/**
 * @brief Throw for a file whose encoding could not be determined.
 * @param[in] a_filename File being read.
 * @throws Parser::ParseError always.
 */
[[noreturn]] inline void
unknownEncoding(const std::string& a_filename)
{
  throw Parser::ParseError(a_filename, 0, "cannot determine whether the file is ASCII or binary");
}

/**
 * @brief Parse a non-negative count from a header token, or throw.
 * @param[in] a_token    Token to parse.
 * @param[in] a_filename File being read.
 * @param[in] a_line     Line the token is on.
 * @param[in] a_what     What the count counts, for the message.
 * @return The count.
 * @throws Parser::ParseError if the token is not a non-negative integer.
 */
inline size_t
parseCount(const std::string& a_token, const std::string& a_filename, const size_t a_line, const char* a_what)
{
  size_t count    = 0;
  size_t consumed = 0;

  try {
    count = std::stoull(a_token, &consumed);
  } catch (const std::logic_error&) {
    consumed = 0;
  }

  if (a_token.empty() || consumed != a_token.size() || a_token[0] == '-') {
    throw Parser::ParseError(
      a_filename, a_line, std::string("the ") + a_what + " count '" + a_token + "' is not a number");
  }

  return count;
}

/**
 * @brief How many elements to reserve for a count read from a file header.
 * @details A corrupted header can declare any count; reserving it outright could throw
 * std::bad_alloc before the reader notices the file is too short. Reserving at most about a million
 * elements keeps the common case fast, and larger meshes simply grow.
 * @param[in] a_declared Count declared by the file.
 * @return The number of elements to reserve.
 */
inline size_t
reserveHint(const size_t a_declared) noexcept
{
  return Math::min(a_declared, size_t(1) << 20);
}

/**
 * @brief The face groups a reader collects as it reads: the group of each face read, by name.
 * @details Internal helper; not part of the public API.
 */
struct GroupReader
{
  /**
   * @brief The groups read so far.
   */
  FaceGroups m_groups;

  /**
   * @brief The current group, which the next faces are in; FaceGroups::None for none.
   */
  uint32_t m_current = FaceGroups::None;

  /**
   * @brief Each name's group, so that a file with many groups is read in linear time.
   */
  std::unordered_map<std::string, uint32_t> m_index;

  /**
   * @brief Start a group: the faces read next are in the group of this name (none for an empty name).
   * @param[in] a_name The name, trimmed.
   */
  void
  start(const std::string& a_name)
  {
    if (a_name.empty()) {
      m_current = FaceGroups::None;

      return;
    }

    const auto [entry, added] = m_index.emplace(a_name, static_cast<uint32_t>(m_groups.m_names.size()));

    if (added) {
      m_groups.m_names.push_back(a_name);
    }

    m_current = entry->second;
  }

  /**
   * @brief Record a face read: it is in the current group.
   */
  void
  face()
  {
    m_groups.m_group.push_back(m_current);
  }

  /**
   * @brief The groups, or none if no face is in a named group.
   * @return The groups.
   */
  FaceGroups
  take()
  {
    return m_groups.empty() ? FaceGroups{} : std::move(m_groups);
  }
};

/**
 * @brief The rest of a line after its keyword, trimmed of white space and of a trailing comment.
 * @details Internal helper; not part of the public API.
 * @param[in,out] a_stream The line, read up to and including its keyword.
 * @return The rest.
 */
[[nodiscard]] inline std::string
restOfLine(std::stringstream& a_stream)
{
  std::string rest;

  std::getline(a_stream, rest);

  const size_t comment = rest.find('#');

  if (comment != std::string::npos) {
    rest.erase(comment);
  }

  const size_t first = rest.find_first_not_of(" \t\r");
  const size_t last  = rest.find_last_not_of(" \t\r");

  return (first == std::string::npos) ? std::string() : rest.substr(first, last - first + 1);
}

/**
 * @brief Assemble what a reader read into a clean PolygonSoup.
 * @details A property with the wrong number of values (a VTK file whose CELL_DATA also covers lines
 * or vertices, say) cannot be aligned with the faces or vertices, and is dropped with a warning.
 * @tparam T Floating-point precision.
 * @param[in] a_filename         File read, the soup's identifier.
 * @param[in] a_vertices         Vertex coordinates, as read.
 * @param[in] a_facets           Faces, as read.
 * @param[in] a_vertexProperties Per-vertex properties, as read.
 * @param[in] a_faceProperties   Per-face properties, as read.
 * @param[in] a_groups           The faces' named groups, as read; empty for none.
 * @return The soup, cleaned (see PolygonSoup::clean()).
 * @throws Parser::ParseError if the soup fails Soup::isValid().
 */
template <typename T>
PolygonSoup<T>
makeSoup(const std::string&                    a_filename,
         std::vector<Vec3T<T>>                 a_vertices,
         std::vector<std::vector<size_t>>      a_facets,
         std::map<std::string, std::vector<T>> a_vertexProperties,
         std::map<std::string, std::vector<T>> a_faceProperties,
         FaceGroups                            a_groups = FaceGroups{})
{
  PolygonSoup<T> soup(a_filename, std::move(a_vertices), std::move(a_facets));

  if (!a_groups.empty()) {
    soup.setFaceGroups(std::move(a_groups));
  }

  for (auto& property : a_vertexProperties) {
    if (property.second.size() == soup.numVertices()) {
      soup.setVertexProperty(property.first, std::move(property.second));
    }
    else {
      std::cerr << "Parser - warning: '" << a_filename << "': skipping vertex property '" << property.first
                << "', which has " << property.second.size() << " values for " << soup.numVertices() << " vertices\n";
    }
  }

  for (auto& property : a_faceProperties) {
    if (property.second.size() == soup.numFacets()) {
      soup.setFaceProperty(property.first, std::move(property.second));
    }
    else {
      std::cerr << "Parser - warning: '" << a_filename << "': skipping face property '" << property.first
                << "', which has " << property.second.size() << " values for " << soup.numFacets() << " faces\n";
    }
  }

  const size_t numRemoved = soup.clean();

  if (numRemoved > 0) {
    std::cerr << "Parser - removed " << numRemoved << " degenerate (zero-area) faces from '" << a_filename
              << "', merging T-junction fillers into their neighbors\n";
  }

  return soup;
}

} // namespace ParserDetail

template <typename T>
[[nodiscard]] PolygonSoup<T>
Parser::readSTL(const std::string& a_filename)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readSTL requires T to be a floating-point type");

  // Storage for vertices and facets. Note that we do not care about the triangle normals when reading the file
  // since they are always recalculated within EBGeometry.
  std::vector<Vec3T<T>>            vertices;
  std::vector<std::vector<size_t>> facets;
  ParserDetail::GroupReader        groups;

  const Parser::Encoding encoding = Parser::getFileEncoding(a_filename);

  switch (encoding) {
  case Parser::Encoding::ASCII: {
    std::ifstream filestream = ParserDetail::open(a_filename);

    // One pass over the lines: a 'solid' line starts a solid, named by the rest of the line, a 'facet'
    // line starts a new facet, 'vertex' lines add to the current facet, and 'endsolid' ends the solid.
    // Blank lines, 'outer loop'/'endloop'/'endfacet', and anything outside a solid are ignored. Every
    // solid is read, and each named solid is a face group. A file that ends inside a solid is rejected:
    // it is almost certainly truncated, and a partial mesh would give wrong signs silently.
    bool        inSolid    = false;
    bool        inFacet    = false;
    size_t      lineNumber = 0;
    std::string line;

    // One stream for every line, reset to each in turn: constructing a stream per line would cost as much
    // as reading the numbers.
    std::stringstream sstream;
    sstream.imbue(std::locale::classic());

    while (std::getline(filestream, line)) {
      lineNumber++;

      sstream.str(line);
      sstream.clear();

      std::string keyword;

      sstream >> keyword;

      if (keyword == "solid") {
        // A solid that starts before the previous one has ended ends it: some exporters leave out 'endsolid'.
        if (inFacet) {
          throw ParseError(a_filename, lineNumber, "a solid starts inside a facet");
        }

        inSolid = true;

        groups.start(ParserDetail::restOfLine(sstream));
      }
      else if (!inSolid) {
        continue;
      }
      else if (keyword == "endsolid") {
        if (inFacet) {
          throw ParseError(a_filename, lineNumber, "the solid ends inside a facet");
        }

        inSolid = false;
      }
      else if (keyword == "facet") {
        if (inFacet) {
          throw ParseError(a_filename, lineNumber, "a facet starts before the previous one has ended");
        }

        facets.emplace_back();
        facets.back().reserve(3);
        groups.face();

        inFacet = true;
      }
      else if (keyword == "endfacet") {
        // A facet with more vertices is usually the sign of a damaged 'endfacet' line, after which the
        // next facet's vertices were read into this one.
        if (!inFacet || facets.back().size() != 3) {
          throw ParseError(a_filename,
                           lineNumber,
                           "the facet ending here has " + std::to_string(inFacet ? facets.back().size() : 0) +
                             " vertices; an STL facet has exactly 3");
        }

        inFacet = false;
      }
      else if (keyword == "vertex" && inFacet) {
        T x;
        T y;
        T z;

        sstream >> x >> y >> z;

        if (sstream.fail()) {
          throw ParseError(a_filename, lineNumber, "malformed vertex line '" + line + "'");
        }

        vertices.emplace_back(Vec3T<T>(x, y, z));
        facets.back().emplace_back(vertices.size() - 1);
      }
    }

    if (inSolid && !facets.empty()) {
      throw ParseError(a_filename, lineNumber, "the file ends without 'endsolid'; it is probably truncated");
    }

    break;
  }
  case Parser::Encoding::Binary: {
    std::ifstream fstream = ParserDetail::open(a_filename, std::ios::in | std::ios::binary);

    // An 80-byte header, a uint32 triangle count, then 50 bytes per triangle: a normal and three
    // vertices (12 float32 values) followed by a 2-byte "attribute byte count". The standard says the
    // attribute is zero, but some exporters store a color in it; it carries no geometry and is
    // ignored. The normal is recomputed from the vertices.
    fstream.seekg(0, std::ios::end);

    const std::streamoff fileSize = fstream.tellg();

    fstream.seekg(0, std::ios::beg);

    char header[80];
    char countBytes[4];

    fstream.read(header, 80);
    fstream.read(countBytes, 4);

    if (!fstream) {
      throw ParseError(a_filename, 0, "the binary file is too short to hold an STL header");
    }

    uint32_t numTriangles;
    std::memcpy(&numTriangles, countBytes, 4);

    const std::streamoff expectedSize = 84 + 50 * static_cast<std::streamoff>(numTriangles);

    if (fileSize < expectedSize) {
      throw ParseError(a_filename,
                       0,
                       "the binary file declares " + std::to_string(numTriangles) + " triangles but is truncated (" +
                         std::to_string(fileSize) + " bytes, expected " + std::to_string(expectedSize) + ")");
    }

    vertices.reserve(3 * static_cast<size_t>(numTriangles));
    facets.reserve(numTriangles);

    char record[50];

    for (uint32_t i = 0; i < numTriangles; i++) {
      fstream.read(record, 50);

      std::vector<size_t> facet;

      facet.reserve(3);

      for (int v = 0; v < 3; v++) {
        float xyz[3];

        std::memcpy(xyz, record + 12 * (v + 1), 12);

        vertices.emplace_back(Vec3T<T>(static_cast<T>(xyz[0]), static_cast<T>(xyz[1]), static_cast<T>(xyz[2])));
        facet.emplace_back(vertices.size() - 1);
      }

      facets.emplace_back(std::move(facet));
    }

    if (!fstream) {
      throw ParseError(a_filename, 0, "cannot read the binary file");
    }

    break;
  }
  default: {
    // Either the file does not exist or its first bytes were unreadable.
    ParserDetail::open(a_filename, std::ios::in | std::ios::binary);
    ParserDetail::unknownEncoding(a_filename);
  }
  }

  return ParserDetail::makeSoup<T>(a_filename, std::move(vertices), std::move(facets), {}, {}, groups.take());
}

template <typename T>
[[nodiscard]] std::vector<PolygonSoup<T>>
Parser::readSTL(const std::vector<std::string>& a_filenames)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readSTL requires T to be a floating-point type");
  std::vector<PolygonSoup<T>> soups;

  soups.reserve(a_filenames.size());
  for (const auto& f : a_filenames) {
    soups.emplace_back(Parser::readSTL<T>(f));
  }

  return soups;
}

template <typename T>
[[nodiscard]] PolygonSoup<T>
Parser::readPLY(const std::string& a_filename)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readPLY requires T to be a floating-point type");

  std::vector<Vec3T<T>>                 vertices;
  std::vector<std::vector<size_t>>      facets;
  std::map<std::string, std::vector<T>> vertexProperties;
  std::map<std::string, std::vector<T>> faceProperties;

  const Parser::Encoding encoding = Parser::getFileEncoding(a_filename);

  switch (encoding) {
  case Parser::Encoding::ASCII: {
    std::ifstream filestream(a_filename);
    filestream.imbue(std::locale::classic());

    if (filestream.is_open()) {
      std::string line;
      std::string str1, str2, str3;
      size_t      lineNumber = 0;

      // Storage for header information
      size_t numVertices = 0;
      size_t numFaces    = 0;

      // Property lists for vertices and faces
      std::vector<std::string> vertexPropertyNames;
      std::vector<std::string> vertexPropertyTypes;
      std::vector<std::string> facePropertyNames;
      std::vector<std::string> facePropertyTypes;

      bool readingVertexProperties = false;
      bool readingFaceProperties   = false;

      // Parse header
      while (std::getline(filestream, line)) {
        lineNumber++;

        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());
        sstream >> str1;

        if (str1 == "element") {
          sstream >> str2 >> str3;

          if (str2 == "vertex") {
            numVertices             = ParserDetail::parseCount(str3, a_filename, lineNumber, "vertex");
            readingVertexProperties = true;
            readingFaceProperties   = false;
          }
          else if (str2 == "face") {
            numFaces                = ParserDetail::parseCount(str3, a_filename, lineNumber, "face");
            readingVertexProperties = false;
            readingFaceProperties   = true;
          }
          else {
            readingVertexProperties = false;
            readingFaceProperties   = false;
          }
        }
        else if (str1 == "property") {
          sstream >> str2;

          if (str2 == "list") {
            // List property (e.g., "property list uchar int vertex_indices")
            sstream >> str3; // size type (e.g., uchar)
            std::string indexType;
            sstream >> indexType; // index type (e.g., int)
            std::string propName;
            sstream >> propName;

            if (readingFaceProperties) {
              facePropertyNames.emplace_back(propName);
              facePropertyTypes.emplace_back("list");
            }
          }
          else {
            // Scalar property (e.g., "property float x")
            std::string propName;
            sstream >> propName;

            if (readingVertexProperties) {
              vertexPropertyNames.emplace_back(propName);
              vertexPropertyTypes.emplace_back(str2);
            }
            else if (readingFaceProperties) {
              facePropertyNames.emplace_back(propName);
              facePropertyTypes.emplace_back(str2);
            }
          }
        }
        else if (str1 == "end_header") {
          break;
        }
      }

      // Initialize property storage
      std::map<std::string, std::vector<T>> vertexProps;
      std::map<std::string, std::vector<T>> faceProps;

      for (const auto& propName : vertexPropertyNames) {
        vertexProps[propName] = std::vector<T>();
        vertexProps[propName].reserve(ParserDetail::reserveHint(numVertices));
      }

      for (const auto& propName : facePropertyNames) {
        // Skip list properties for now
        bool isList = false;
        for (size_t i = 0; i < facePropertyNames.size(); i++) {
          if (facePropertyNames[i] == propName && facePropertyTypes[i] == "list") {
            isList = true;
            break;
          }
        }
        if (!isList) {
          faceProps[propName] = std::vector<T>();
          faceProps[propName].reserve(ParserDetail::reserveHint(numFaces));
        }
      }

      vertices.reserve(ParserDetail::reserveHint(numVertices));
      facets.reserve(ParserDetail::reserveHint(numFaces));

      // Find indices of x, y, z properties
      int xIndex = -1, yIndex = -1, zIndex = -1;
      for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
        if (vertexPropertyNames[i] == "x") {
          xIndex = static_cast<int>(i);
        }
        else if (vertexPropertyNames[i] == "y") {
          yIndex = static_cast<int>(i);
        }
        else if (vertexPropertyNames[i] == "z") {
          zIndex = static_cast<int>(i);
        }
      }

      // A record that is missing or cannot be parsed means a truncated or corrupted file.
      bool malformed = false;

      // Read vertex data
      for (size_t v = 0; v < numVertices && !malformed; v++) {
        std::getline(filestream, line);
        lineNumber++;

        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());

        T              x = 0, y = 0, z = 0;
        std::vector<T> propValues(vertexPropertyNames.size());

        for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
          T value;
          sstream >> value;
          propValues[i] = value;

          if (static_cast<int>(i) == xIndex) {
            x = value;
          }
          else if (static_cast<int>(i) == yIndex) {
            y = value;
          }
          else if (static_cast<int>(i) == zIndex) {
            z = value;
          }
        }

        malformed = malformed || !filestream || sstream.fail();

        vertices.emplace_back(Vec3T<T>(x, y, z));

        // Store all vertex properties
        for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
          vertexProps[vertexPropertyNames[i]].emplace_back(propValues[i]);
        }
      }

      // Read face data
      for (size_t f = 0; f < numFaces && !malformed; f++) {
        std::getline(filestream, line);
        lineNumber++;

        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());

        std::vector<T>      scalarPropValues;
        std::vector<size_t> faceIndices;

        for (size_t i = 0; i < facePropertyNames.size(); i++) {
          if (facePropertyTypes[i] == "list") {
            // Read list property (typically vertex_indices or similar)
            size_t numIndices = 0;
            sstream >> numIndices;

            // A face cannot have more corners than the file has vertices.
            if (sstream.fail() || numIndices > numVertices) {
              malformed = true;

              break;
            }

            faceIndices.resize(numIndices);
            for (size_t j = 0; j < numIndices; j++) {
              sstream >> faceIndices[j];
            }
          }
          else {
            // Read scalar property
            T value;
            sstream >> value;
            scalarPropValues.emplace_back(value);
          }
        }

        malformed = malformed || !filestream || sstream.fail();

        if (malformed) {
          break;
        }

        facets.emplace_back(faceIndices);

        // Store scalar face properties
        size_t scalarIdx = 0;
        for (size_t i = 0; i < facePropertyNames.size(); i++) {
          if (facePropertyTypes[i] != "list") {
            faceProps[facePropertyNames[i]].emplace_back(scalarPropValues[scalarIdx]);
            scalarIdx++;
          }
        }
      }

      if (malformed) {
        throw ParseError(a_filename,
                         lineNumber,
                         "the file is truncated or corrupted: the header declares " + std::to_string(numVertices) +
                           " vertices and " + std::to_string(numFaces) +
                           " faces, and this record is missing or unreadable");
      }

      // Keep the properties, skipping the x/y/z coordinates
      for (const auto& propName : vertexPropertyNames) {
        if (propName != "x" && propName != "y" && propName != "z") {
          vertexProperties[propName] = std::move(vertexProps[propName]);
        }
      }

      for (const auto& propName : facePropertyNames) {
        if (faceProps.find(propName) != faceProps.end()) {
          faceProperties[propName] = std::move(faceProps[propName]);
        }
      }

      filestream.close();
    }
    else {
      throw ParseError(a_filename, 0, "cannot open the file");
    }

    break;
  }
  case Parser::Encoding::Binary: {
    std::ifstream filestream(a_filename, std::ios::binary);
    filestream.imbue(std::locale::classic());

    if (filestream.is_open()) {
      std::string line;
      std::string str1, str2, str3;
      size_t      lineNumber = 0;

      // Storage for header information
      size_t numVertices    = 0;
      size_t numFaces       = 0;
      bool   isLittleEndian = true;

      // Property lists for vertices and faces
      std::vector<std::string> vertexPropertyNames;
      std::vector<std::string> vertexPropertyTypes;
      std::vector<std::string> facePropertyNames;
      std::vector<std::string> facePropertyTypes;
      std::vector<std::string> faceListSizeTypes;  // For list properties
      std::vector<std::string> faceListIndexTypes; // For list properties

      bool readingVertexProperties = false;
      bool readingFaceProperties   = false;

      // Parse header (ASCII part)
      while (std::getline(filestream, line)) {
        lineNumber++;

        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());
        sstream >> str1;

        if (str1 == "format") {
          sstream >> str2;
          if (str2 == "binary_big_endian") {
            isLittleEndian = false;
          }
        }
        else if (str1 == "element") {
          sstream >> str2 >> str3;

          if (str2 == "vertex") {
            numVertices             = ParserDetail::parseCount(str3, a_filename, lineNumber, "vertex");
            readingVertexProperties = true;
            readingFaceProperties   = false;
          }
          else if (str2 == "face") {
            numFaces                = ParserDetail::parseCount(str3, a_filename, lineNumber, "face");
            readingVertexProperties = false;
            readingFaceProperties   = true;
          }
          else {
            readingVertexProperties = false;
            readingFaceProperties   = false;
          }
        }
        else if (str1 == "property") {
          sstream >> str2;

          if (str2 == "list") {
            // List property (e.g., "property list uchar int vertex_indices")
            std::string sizeType, indexType, propName;
            sstream >> sizeType >> indexType >> propName;

            if (readingFaceProperties) {
              facePropertyNames.emplace_back(propName);
              facePropertyTypes.emplace_back("list");
              faceListSizeTypes.emplace_back(sizeType);
              faceListIndexTypes.emplace_back(indexType);
            }
          }
          else {
            // Scalar property (e.g., "property float x")
            std::string propName;
            sstream >> propName;

            if (readingVertexProperties) {
              vertexPropertyNames.emplace_back(propName);
              vertexPropertyTypes.emplace_back(str2);
            }
            else if (readingFaceProperties) {
              facePropertyNames.emplace_back(propName);
              facePropertyTypes.emplace_back(str2);
              faceListSizeTypes.emplace_back("");
              faceListIndexTypes.emplace_back("");
            }
          }
        }
        else if (str1 == "end_header") {
          break;
        }
      }

      // Helper lambda to read binary data with endian conversion
      auto readBinaryValue = [&](const std::string& type) -> T {
        union {
          char     bytes[8];
          float    f;
          double   d;
          int32_t  i32;
          uint32_t u32;
          int16_t  i16;
          uint16_t u16;
          int8_t   i8;
          uint8_t  u8;
        } data{};

        if (type == "float") {
          filestream.read(data.bytes, 4);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 4);
          }
          return static_cast<T>(data.f);
        }
        else if (type == "double") {
          filestream.read(data.bytes, 8);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 8);
          }
          return static_cast<T>(data.d);
        }
        else if (type == "int" || type == "int32") {
          filestream.read(data.bytes, 4);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 4);
          }
          return static_cast<T>(data.i32);
        }
        else if (type == "uint" || type == "uint32") {
          filestream.read(data.bytes, 4);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 4);
          }
          return static_cast<T>(data.u32);
        }
        else if (type == "short" || type == "int16") {
          filestream.read(data.bytes, 2);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 2);
          }
          return static_cast<T>(data.i16);
        }
        else if (type == "ushort" || type == "uint16") {
          filestream.read(data.bytes, 2);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + 2);
          }
          return static_cast<T>(data.u16);
        }
        else if (type == "char" || type == "int8") {
          filestream.read(data.bytes, 1);
          return static_cast<T>(data.i8);
        }
        else if (type == "uchar" || type == "uint8") {
          filestream.read(data.bytes, 1);
          return static_cast<T>(data.u8);
        }
        return 0;
      };

      // Helper lambda to read a list count or vertex index. These are read as integers, never through
      // T: a float T cannot represent every index above 2^24. A negative value, or a floating-point
      // list type, is corrupt data and maps to SIZE_MAX, which the count and index checks reject.
      auto readBinarySizeT = [&](const std::string& type) -> size_t {
        union {
          char     bytes[4];
          int32_t  i32;
          uint32_t u32;
          int16_t  i16;
          uint16_t u16;
          int8_t   i8;
          uint8_t  u8;
        } data{};

        int64_t value = -1;

        const auto readSwapped = [&](const std::streamsize a_bytes) {
          filestream.read(data.bytes, a_bytes);
          if (!isLittleEndian) {
            std::reverse(data.bytes, data.bytes + a_bytes);
          }
        };

        if (type == "int" || type == "int32") {
          readSwapped(4);
          value = data.i32;
        }
        else if (type == "uint" || type == "uint32") {
          readSwapped(4);
          value = data.u32;
        }
        else if (type == "short" || type == "int16") {
          readSwapped(2);
          value = data.i16;
        }
        else if (type == "ushort" || type == "uint16") {
          readSwapped(2);
          value = data.u16;
        }
        else if (type == "char" || type == "int8") {
          readSwapped(1);
          value = data.i8;
        }
        else if (type == "uchar" || type == "uint8") {
          readSwapped(1);
          value = data.u8;
        }

        return value < 0 ? Math::Limits<size_t>::max() : static_cast<size_t>(value);
      };

      // Initialize property storage
      std::map<std::string, std::vector<T>> vertexProps;
      std::map<std::string, std::vector<T>> faceProps;

      for (const auto& propName : vertexPropertyNames) {
        vertexProps[propName] = std::vector<T>();
        vertexProps[propName].reserve(ParserDetail::reserveHint(numVertices));
      }

      for (size_t i = 0; i < facePropertyNames.size(); i++) {
        if (facePropertyTypes[i] != "list") {
          faceProps[facePropertyNames[i]] = std::vector<T>();
          faceProps[facePropertyNames[i]].reserve(ParserDetail::reserveHint(numFaces));
        }
      }

      vertices.reserve(ParserDetail::reserveHint(numVertices));
      facets.reserve(ParserDetail::reserveHint(numFaces));

      // Find indices of x, y, z properties
      int xIndex = -1, yIndex = -1, zIndex = -1;
      for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
        if (vertexPropertyNames[i] == "x") {
          xIndex = static_cast<int>(i);
        }
        else if (vertexPropertyNames[i] == "y") {
          yIndex = static_cast<int>(i);
        }
        else if (vertexPropertyNames[i] == "z") {
          zIndex = static_cast<int>(i);
        }
      }

      // Read binary vertex data
      for (size_t v = 0; v < numVertices && filestream; v++) {
        T              x = 0, y = 0, z = 0;
        std::vector<T> propValues(vertexPropertyNames.size());

        for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
          T value       = readBinaryValue(vertexPropertyTypes[i]);
          propValues[i] = value;

          if (static_cast<int>(i) == xIndex) {
            x = value;
          }
          else if (static_cast<int>(i) == yIndex) {
            y = value;
          }
          else if (static_cast<int>(i) == zIndex) {
            z = value;
          }
        }

        vertices.emplace_back(Vec3T<T>(x, y, z));

        // Store all vertex properties
        for (size_t i = 0; i < vertexPropertyNames.size(); i++) {
          vertexProps[vertexPropertyNames[i]].emplace_back(propValues[i]);
        }
      }

      // A face cannot have more corners than the file has vertices; a larger count means corrupted data.
      bool malformed = !filestream;

      // Read binary face data
      for (size_t f = 0; f < numFaces && !malformed; f++) {
        std::vector<T>      scalarPropValues;
        std::vector<size_t> faceIndices;

        for (size_t i = 0; i < facePropertyNames.size(); i++) {
          if (facePropertyTypes[i] == "list") {
            // Read list property
            const size_t numIndices = readBinarySizeT(faceListSizeTypes[i]);

            if (!filestream || numIndices > numVertices) {
              malformed = true;

              break;
            }

            faceIndices.resize(numIndices);
            for (size_t j = 0; j < numIndices; j++) {
              faceIndices[j] = readBinarySizeT(faceListIndexTypes[i]);
            }
          }
          else {
            // Read scalar property
            T value = readBinaryValue(facePropertyTypes[i]);
            scalarPropValues.emplace_back(value);
          }
        }

        malformed = malformed || !filestream;

        if (malformed) {
          break;
        }

        facets.emplace_back(faceIndices);

        // Store scalar face properties
        size_t scalarIdx = 0;
        for (size_t i = 0; i < facePropertyNames.size(); i++) {
          if (facePropertyTypes[i] != "list") {
            faceProps[facePropertyNames[i]].emplace_back(scalarPropValues[scalarIdx]);
            scalarIdx++;
          }
        }
      }

      if (malformed) {
        throw ParseError(a_filename,
                         0,
                         "the binary file is truncated or corrupted: the header declares " +
                           std::to_string(numVertices) + " vertices and " + std::to_string(numFaces) + " faces");
      }

      // Keep the properties, skipping the x/y/z coordinates
      for (const auto& propName : vertexPropertyNames) {
        if (propName != "x" && propName != "y" && propName != "z") {
          vertexProperties[propName] = std::move(vertexProps[propName]);
        }
      }

      for (const auto& propName : facePropertyNames) {
        if (faceProps.find(propName) != faceProps.end()) {
          faceProperties[propName] = std::move(faceProps[propName]);
        }
      }

      filestream.close();
    }
    else {
      throw ParseError(a_filename, 0, "cannot open the file");
    }

    break;
  }
  default: {
    ParserDetail::open(a_filename, std::ios::in | std::ios::binary);
    ParserDetail::unknownEncoding(a_filename);
  }
  }

  return ParserDetail::makeSoup<T>(
    a_filename, std::move(vertices), std::move(facets), std::move(vertexProperties), std::move(faceProperties));
}

template <typename T>
[[nodiscard]] std::vector<PolygonSoup<T>>
Parser::readPLY(const std::vector<std::string>& a_filenames)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readPLY requires T to be a floating-point type");
  std::vector<PolygonSoup<T>> soups;

  soups.reserve(a_filenames.size());
  for (const auto& f : a_filenames) {
    soups.emplace_back(Parser::readPLY<T>(f));
  }

  return soups;
}

template <typename T>
[[nodiscard]] PolygonSoup<T>
Parser::readVTK(const std::string& a_filename)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readVTK requires T to be a floating-point type");

  std::vector<Vec3T<T>>                 vertices;
  std::vector<std::vector<size_t>>      facets;
  std::map<std::string, std::vector<T>> vertexProperties;
  std::map<std::string, std::vector<T>> faceProperties;

  const Parser::Encoding encoding = Parser::getFileEncoding(a_filename);

  switch (encoding) {
  case Parser::Encoding::ASCII: {
    std::ifstream filestream(a_filename, std::ios::binary);
    filestream.imbue(std::locale::classic());

    if (filestream.is_open()) {
      std::string line;

      // Read header (first 4 lines)
      std::getline(filestream, line); // Version identifier (e.g., "# vtk DataFile Version 3.0")
      std::getline(filestream, line); // Title/header comment
      std::getline(filestream, line); // Format (ASCII or BINARY)
      std::getline(filestream, line); // Dataset type (should be POLYDATA)

      size_t numPoints   = 0;
      size_t numPolygons = 0;

      // A section that is shorter than it declares, or that cannot be parsed, means a truncated or
      // corrupted file.
      bool malformed = false;

      // Read POINTS section
      while (!malformed && std::getline(filestream, line)) {
        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());
        std::string keyword;
        sstream >> keyword;

        if (keyword == "POINTS") {
          std::string dataType;
          sstream >> numPoints >> dataType;

          vertices.reserve(ParserDetail::reserveHint(numPoints));

          for (size_t i = 0; i < numPoints; i++) {
            T x = T(0);
            T y = T(0);
            T z = T(0);

            filestream >> x >> y >> z;

            if (!filestream) {
              malformed = true;

              break;
            }

            vertices.emplace_back(Vec3T<T>(x, y, z));
          }
          std::getline(filestream, line); // Consume rest of line after last point
        }
        else if (keyword == "POLYGONS") {
          size_t listSize;
          sstream >> numPolygons >> listSize;

          facets.reserve(ParserDetail::reserveHint(numPolygons));

          // Check if this is the modern format with OFFSETS/CONNECTIVITY
          const std::streampos pos = filestream.tellg();
          std::getline(filestream, line); // Read next line after POLYGONS

          std::stringstream checkStream(line);
          checkStream.imbue(std::locale::classic());
          std::string nextKeyword;
          checkStream >> nextKeyword;

          if (nextKeyword == "OFFSETS") {
            // Modern VTK format with OFFSETS and CONNECTIVITY
            std::vector<size_t> offsets;
            offsets.reserve(ParserDetail::reserveHint(numPolygons));

            // Read offsets - should be exactly numPolygons values
            size_t offset;
            for (size_t i = 0; i < numPolygons; i++) {
              if (!(filestream >> offset)) {
                break;
              }
              offsets.emplace_back(offset);
            }

            if (offsets.size() != numPolygons) {
              malformed = true;

              break;
            }

            // Skip to CONNECTIVITY keyword - it should be on the next line after offsets
            // Since we used >> to read offsets, we may be in the middle of a line
            // Use getline repeatedly until we find CONNECTIVITY
            bool foundConnectivity = false;
            while (std::getline(filestream, line)) {
              std::stringstream ss(line);
              ss.imbue(std::locale::classic());
              std::string token;
              ss >> token;
              if (token == "CONNECTIVITY") {
                foundConnectivity = true;
                break;
              }
              // If line is not empty and not CONNECTIVITY, might be more offsets
              // but we already read numPolygons, so just skip
            }

            if (!foundConnectivity) {
              throw ParseError(a_filename, 0, "the POLYGONS section has OFFSETS but no CONNECTIVITY");
            }

            // Read all connectivity values until we can't read anymore
            // (will stop when it hits a keyword like POINT_DATA or CELL_DATA)
            std::vector<size_t> connectivity;
            size_t              idx;
            while (filestream >> idx) {
              connectivity.emplace_back(idx);
            }
            // Clear the error state so we can continue reading
            filestream.clear();

            // Reconstruct facets from offsets and connectivity
            // For polygon i: vertices are connectivity[offsets[i]] to connectivity[offsets[i+1]-1]
            // For the last polygon: vertices are connectivity[offsets[n-1]] to connectivity[end]
            for (size_t i = 0; i < numPolygons; i++) {
              const size_t        startIdx = offsets[i];
              const size_t        endIdx   = (i + 1 < numPolygons) ? offsets[i + 1] : connectivity.size();
              std::vector<size_t> faceIndices;

              // Skip empty polygons (startIdx >= connectivity.size() or startIdx == endIdx)
              if (startIdx >= connectivity.size() || startIdx >= endIdx) {
                continue;
              }

              for (size_t j = startIdx; j < endIdx; j++) {
                if (j < connectivity.size()) {
                  faceIndices.emplace_back(connectivity[j]);
                }
              }
              if (faceIndices.size() > 0) {
                facets.emplace_back(std::move(faceIndices));
              }
            }
          }
          else {
            // Legacy VTK format - rewind and read old way
            filestream.seekg(pos);

            for (size_t i = 0; i < numPolygons; i++) {
              size_t numIndices = 0;
              filestream >> numIndices;

              // A polygon cannot have more corners than there are points.
              if (!filestream || numIndices > Math::max(numPoints, vertices.size())) {
                malformed = true;

                break;
              }

              std::vector<size_t> faceIndices(numIndices);
              for (size_t j = 0; j < numIndices; j++) {
                filestream >> faceIndices[j];
              }

              if (!filestream) {
                malformed = true;

                break;
              }

              facets.emplace_back(std::move(faceIndices));
            }
            std::getline(filestream, line); // Consume rest of line
          }
        }
        else if (keyword == "POINT_DATA") {
          size_t numData;
          sstream >> numData;

          // Read point data arrays
          for (std::streampos lineStart = filestream.tellg(); std::getline(filestream, line);
               lineStart                = filestream.tellg()) {
            std::stringstream ss(line);
            ss.imbue(std::locale::classic());
            std::string dataKeyword;
            ss >> dataKeyword;

            if (dataKeyword == "SCALARS") {
              std::string arrayName, dataType;
              size_t      numComponents = 1;
              ss >> arrayName >> dataType;

              // Check if there's a number of components
              if (!(ss >> numComponents)) {
                numComponents = 1;
              }

              // Next line should be LOOKUP_TABLE
              std::getline(filestream, line);

              std::vector<T> scalarData;
              scalarData.reserve(ParserDetail::reserveHint(numData));

              for (size_t i = 0; i < numData; i++) {
                T value;
                filestream >> value;
                scalarData.emplace_back(value);

                // Skip additional components if numComponents > 1
                for (size_t j = 1; j < numComponents; j++) {
                  T dummy;
                  filestream >> dummy;
                }
              }
              std::getline(filestream, line); // Consume rest of line

              vertexProperties[arrayName] = std::move(scalarData);
            }
            else if (dataKeyword == "FIELD") {
              // Skip FIELD arrays within POINT_DATA
              std::string fieldName;
              size_t      numArrays;
              ss >> fieldName >> numArrays;
              for (size_t f = 0; f < numArrays; f++) {
                std::string fieldArrayName, dataType;
                size_t      numComponents, numTuples;
                filestream >> fieldArrayName >> numComponents >> numTuples >> dataType;
                std::getline(filestream, line);
                for (size_t v = 0; v < numComponents * numTuples; v++) {
                  std::string dummy;
                  filestream >> dummy;
                }
                std::getline(filestream, line);
              }
            }
            else if (dataKeyword == "CELL_DATA") {
              // Back up - we've hit the next section
              filestream.seekg(lineStart);
              break;
            }
          }
        }
        else if (keyword == "CELL_DATA") {
          size_t numData;
          sstream >> numData;

          // Read cell data arrays
          for (std::streampos lineStart = filestream.tellg(); std::getline(filestream, line);
               lineStart                = filestream.tellg()) {
            std::stringstream ss(line);
            ss.imbue(std::locale::classic());
            std::string dataKeyword;
            ss >> dataKeyword;

            if (dataKeyword == "SCALARS") {
              std::string arrayName, dataType;
              size_t      numComponents = 1;
              ss >> arrayName >> dataType;

              if (!(ss >> numComponents)) {
                numComponents = 1;
              }

              // Next line should be LOOKUP_TABLE
              std::getline(filestream, line);

              std::vector<T> scalarData;
              scalarData.reserve(ParserDetail::reserveHint(numData));

              for (size_t i = 0; i < numData; i++) {
                T value;
                filestream >> value;
                scalarData.emplace_back(value);

                // Skip additional components if numComponents > 1
                for (size_t j = 1; j < numComponents; j++) {
                  T dummy;
                  filestream >> dummy;
                }
              }
              std::getline(filestream, line); // Consume rest of line

              faceProperties[arrayName] = std::move(scalarData);
            }
            else if (dataKeyword == "FIELD") {
              // Skip FIELD arrays within CELL_DATA
              std::string fieldName;
              size_t      numArrays;
              ss >> fieldName >> numArrays;
              for (size_t f = 0; f < numArrays; f++) {
                std::string fieldArrayName, dataType;
                size_t      numComponents, numTuples;
                filestream >> fieldArrayName >> numComponents >> numTuples >> dataType;
                std::getline(filestream, line);
                for (size_t v = 0; v < numComponents * numTuples; v++) {
                  std::string dummy;
                  filestream >> dummy;
                }
                std::getline(filestream, line);
              }
            }
            else if (dataKeyword == "POINT_DATA") {
              // Back up - we've hit the next section
              filestream.seekg(lineStart);
              break;
            }
          }
        }
      }

      if (malformed || vertices.size() != numPoints) {
        throw ParseError(a_filename,
                         0,
                         "the file is truncated or corrupted: it declares " + std::to_string(numPoints) +
                           " points and " + std::to_string(numPolygons) +
                           " polygons, and a section is missing or unreadable");
      }

      filestream.close();
    }
    else {
      throw ParseError(a_filename, 0, "cannot open the file");
    }

    break;
  }
  case Parser::Encoding::Binary: {
    std::ifstream filestream(a_filename, std::ios::binary);
    filestream.imbue(std::locale::classic());

    if (filestream.is_open()) {
      std::string line;

      // Read ASCII header (first 4 lines)
      std::getline(filestream, line); // Version identifier
      std::getline(filestream, line); // Title/header comment
      std::getline(filestream, line); // Format (should be BINARY)
      std::getline(filestream, line); // Dataset type (should be POLYDATA)

      size_t numPoints   = 0;
      size_t numPolygons = 0;

      // Helper lambda to read binary data with big-endian conversion
      // VTK binary files are big-endian by default
      auto readBinaryFloat = [&]() -> float {
        union {
          char  bytes[4];
          float f;
        } data{};
        filestream.read(data.bytes, 4);
        std::reverse(data.bytes, data.bytes + 4); // Convert big-endian to little-endian
        return data.f;
      };

      auto readBinaryDouble = [&]() -> double {
        union {
          char   bytes[8];
          double d;
        } data{};
        filestream.read(data.bytes, 8);
        std::reverse(data.bytes, data.bytes + 8); // Convert big-endian to little-endian
        return data.d;
      };

      auto readBinaryInt = [&]() -> int32_t {
        union {
          char    bytes[4];
          int32_t i;
        } data{};
        filestream.read(data.bytes, 4);
        std::reverse(data.bytes, data.bytes + 4); // Convert big-endian to little-endian
        return data.i;
      };

      // A section that is shorter than it declares, or that cannot be parsed, means a truncated or
      // corrupted file.
      bool malformed = false;

      // Read sections - they are still labeled in ASCII
      while (!malformed && std::getline(filestream, line)) {
        std::stringstream sstream(line);
        sstream.imbue(std::locale::classic());
        std::string keyword;
        sstream >> keyword;

        if (keyword == "POINTS") {
          std::string dataType;
          sstream >> numPoints >> dataType;

          vertices.reserve(ParserDetail::reserveHint(numPoints));

          // After this line, data is binary
          if (dataType == "float") {
            for (size_t i = 0; i < numPoints; i++) {
              T x = static_cast<T>(readBinaryFloat());
              T y = static_cast<T>(readBinaryFloat());
              T z = static_cast<T>(readBinaryFloat());
              vertices.emplace_back(Vec3T<T>(x, y, z));
            }
          }
          else if (dataType == "double") {
            for (size_t i = 0; i < numPoints; i++) {
              T x = static_cast<T>(readBinaryDouble());
              T y = static_cast<T>(readBinaryDouble());
              T z = static_cast<T>(readBinaryDouble());
              vertices.emplace_back(Vec3T<T>(x, y, z));
            }
          }

          if (!filestream) {
            malformed = true;

            break;
          }
        }
        else if (keyword == "POLYGONS") {
          size_t listSize;
          sstream >> numPolygons >> listSize;

          facets.reserve(ParserDetail::reserveHint(numPolygons));

          // Check if this is the modern format with OFFSETS/CONNECTIVITY
          const std::streampos pos = filestream.tellg();
          std::getline(filestream, line); // Read next line

          std::stringstream checkStream(line);
          checkStream.imbue(std::locale::classic());
          std::string nextKeyword;
          checkStream >> nextKeyword;

          if (nextKeyword == "OFFSETS") {
            // Modern VTK format with binary OFFSETS and CONNECTIVITY
            std::string offsetType;
            checkStream >> offsetType;

            std::vector<int64_t> offsets;
            offsets.reserve(ParserDetail::reserveHint(numPolygons));

            // Read binary offsets (typically int64) - exactly numPolygons values
            for (size_t i = 0; i < numPolygons; i++) {
              union {
                char    bytes[8];
                int64_t val;
              } data{};
              filestream.read(data.bytes, 8);
              std::reverse(data.bytes, data.bytes + 8);
              offsets.emplace_back(data.val);
            }

            // Skip empty lines and find the CONNECTIVITY line. There is a trailing
            // newline after the binary offset data that must be consumed first.
            std::string connKeyword, connType;
            while (std::getline(filestream, line)) {
              std::stringstream connStream(line);
              connStream.imbue(std::locale::classic());
              connStream >> connKeyword;
              if (connKeyword == "CONNECTIVITY") {
                connStream >> connType;
                break;
              }
              connKeyword.clear();
            }

            // In the modern VTK format, listSize on the POLYGONS line is the total
            // number of connectivity entries (not numPolygons + connectivity as in legacy).
            const size_t estimatedConnSize = listSize;

            std::vector<int64_t> connectivity;
            connectivity.reserve(ParserDetail::reserveHint(estimatedConnSize));

            for (size_t i = 0; i < estimatedConnSize; i++) {
              union {
                char    bytes[8];
                int64_t val;
              } data{};
              if (filestream.read(data.bytes, 8)) {
                std::reverse(data.bytes, data.bytes + 8);
                connectivity.emplace_back(data.val);
              }
              else {
                break;
              }
            }

            // Reconstruct facets from offsets and connectivity
            for (size_t i = 0; i < numPolygons; i++) {
              const size_t startIdx = static_cast<size_t>(offsets[i]);
              const size_t endIdx   = (i + 1 < numPolygons) ? static_cast<size_t>(offsets[i + 1]) : connectivity.size();
              std::vector<size_t> faceIndices;

              // Skip empty polygons
              if (startIdx >= connectivity.size() || startIdx >= endIdx) {
                continue;
              }

              for (size_t j = startIdx; j < endIdx; j++) {
                if (j < connectivity.size()) {
                  faceIndices.emplace_back(static_cast<size_t>(connectivity[j]));
                }
              }
              if (faceIndices.size() > 0) {
                facets.emplace_back(std::move(faceIndices));
              }
            }
          }
          else {
            // Legacy VTK format - data is binary after POLYGONS line
            filestream.seekg(pos);

            for (size_t i = 0; i < numPolygons; i++) {
              const int32_t numIndices = readBinaryInt();

              // A polygon cannot have more corners than there are points.
              if (!filestream || numIndices < 0 ||
                  static_cast<size_t>(numIndices) > Math::max(numPoints, vertices.size())) {
                malformed = true;

                break;
              }

              std::vector<size_t> faceIndices;
              faceIndices.reserve(ParserDetail::reserveHint(numIndices));

              for (int32_t j = 0; j < numIndices; j++) {
                const int32_t idx = readBinaryInt();
                faceIndices.emplace_back(static_cast<size_t>(idx));
              }

              if (!filestream) {
                malformed = true;

                break;
              }

              facets.emplace_back(std::move(faceIndices));
            }
          }
        }
        else if (keyword == "POINT_DATA") {
          size_t numData;
          sstream >> numData;

          // Read point data arrays
          while (std::getline(filestream, line)) {
            std::stringstream ss(line);
            ss.imbue(std::locale::classic());
            std::string dataKeyword;
            ss >> dataKeyword;

            if (dataKeyword == "SCALARS") {
              std::string arrayName, dataType;
              size_t      numComponents = 1;
              ss >> arrayName >> dataType;

              if (!(ss >> numComponents)) {
                numComponents = 1;
              }

              // Next line should be LOOKUP_TABLE
              std::getline(filestream, line);

              std::vector<T> scalarData;
              scalarData.reserve(ParserDetail::reserveHint(numData));

              // Read binary scalar data
              if (dataType == "float") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryFloat());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryFloat();
                  }
                }
              }
              else if (dataType == "double") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryDouble());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryDouble();
                  }
                }
              }
              else if (dataType == "int") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryInt());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryInt();
                  }
                }
              }

              vertexProperties[arrayName] = std::move(scalarData);
            }
            else if (dataKeyword == "VECTORS" || dataKeyword == "NORMALS") {
              std::string arrayName, dataType;
              ss >> arrayName >> dataType;

              const size_t bytesPerElem = (dataType == "double") ? 8 : 4;
              filestream.seekg(static_cast<std::streamoff>(numData * 3 * bytesPerElem), std::ios_base::cur);
              filestream.get(); // consume trailing '\n'
            }
            else if (dataKeyword == "FIELD") {
              std::string fieldName;
              size_t      numArrays;
              ss >> fieldName >> numArrays;

              for (size_t a = 0; a < numArrays; a++) {
                std::getline(filestream, line);
                std::stringstream as(line);
                as.imbue(std::locale::classic());
                std::string arrayName, dataType;
                size_t      numComponents, numTuples;
                as >> arrayName >> numComponents >> numTuples >> dataType;

                if (dataType == "float") {
                  if (numComponents == 1) {
                    std::vector<T> scalarData;
                    scalarData.reserve(ParserDetail::reserveHint(numTuples));
                    for (size_t i = 0; i < numTuples; i++) {
                      scalarData.emplace_back(static_cast<T>(readBinaryFloat()));
                    }
                    vertexProperties[arrayName] = std::move(scalarData);
                  }
                  else {
                    filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 4), std::ios_base::cur);
                  }
                }
                else if (dataType == "double") {
                  if (numComponents == 1) {
                    std::vector<T> scalarData;
                    scalarData.reserve(ParserDetail::reserveHint(numTuples));
                    for (size_t i = 0; i < numTuples; i++) {
                      scalarData.emplace_back(static_cast<T>(readBinaryDouble()));
                    }
                    vertexProperties[arrayName] = std::move(scalarData);
                  }
                  else {
                    filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 8), std::ios_base::cur);
                  }
                }
                else if (dataType == "int") {
                  if (numComponents == 1) {
                    std::vector<T> scalarData;
                    scalarData.reserve(ParserDetail::reserveHint(numTuples));
                    for (size_t i = 0; i < numTuples; i++) {
                      scalarData.emplace_back(static_cast<T>(readBinaryInt()));
                    }
                    vertexProperties[arrayName] = std::move(scalarData);
                  }
                  else {
                    filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 4), std::ios_base::cur);
                  }
                }
                else if (dataType == "char" || dataType == "unsigned_char") {
                  filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 1), std::ios_base::cur);
                }
                else if (dataType == "short" || dataType == "unsigned_short") {
                  filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 2), std::ios_base::cur);
                }
                else if (dataType == "long" || dataType == "unsigned_long") {
                  filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * 8), std::ios_base::cur);
                }
                else {
                  std::cerr << "Parser::readVTK - Unsupported FIELD data type: " << dataType << "\n";
                  break;
                }

                filestream.get(); // consume trailing '\n' after binary data
              }
            }
            else if (dataKeyword == "CELL_DATA") {
              // Back up - we've hit the next section
              filestream.seekg(-static_cast<int>(line.length()) - 1, std::ios_base::cur);
              break;
            }
          }
        }
        else if (keyword == "CELL_DATA") {
          size_t numData;
          sstream >> numData;

          // Read cell data arrays
          while (std::getline(filestream, line)) {
            std::stringstream ss(line);
            ss.imbue(std::locale::classic());
            std::string dataKeyword;
            ss >> dataKeyword;

            if (dataKeyword == "SCALARS") {
              std::string arrayName, dataType;
              size_t      numComponents = 1;
              ss >> arrayName >> dataType;

              if (!(ss >> numComponents)) {
                numComponents = 1;
              }

              // Next line should be LOOKUP_TABLE
              std::getline(filestream, line);

              std::vector<T> scalarData;
              scalarData.reserve(ParserDetail::reserveHint(numData));

              // Read binary scalar data
              if (dataType == "float") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryFloat());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryFloat();
                  }
                }
              }
              else if (dataType == "double") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryDouble());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryDouble();
                  }
                }
              }
              else if (dataType == "int") {
                for (size_t i = 0; i < numData; i++) {
                  T value = static_cast<T>(readBinaryInt());
                  scalarData.emplace_back(value);

                  // Skip additional components if numComponents > 1
                  for (size_t j = 1; j < numComponents; j++) {
                    readBinaryInt();
                  }
                }
              }

              faceProperties[arrayName] = std::move(scalarData);
            }
            else if (dataKeyword == "FIELD") {
              std::string fieldName;
              size_t      numArrays;
              ss >> fieldName >> numArrays;

              for (size_t a = 0; a < numArrays; a++) {
                std::getline(filestream, line);
                std::stringstream as(line);
                as.imbue(std::locale::classic());
                std::string arrayName, dataType;
                size_t      numComponents, numTuples;
                as >> arrayName >> numComponents >> numTuples >> dataType;

                size_t bytesPerElem = 0;
                if (dataType == "float" || dataType == "int")
                  bytesPerElem = 4;
                else if (dataType == "double")
                  bytesPerElem = 8;
                else if (dataType == "char" || dataType == "unsigned_char")
                  bytesPerElem = 1;
                else if (dataType == "short" || dataType == "unsigned_short")
                  bytesPerElem = 2;
                else if (dataType == "long" || dataType == "unsigned_long")
                  bytesPerElem = 8;

                if (bytesPerElem > 0) {
                  filestream.seekg(static_cast<std::streamoff>(numComponents * numTuples * bytesPerElem),
                                   std::ios_base::cur);
                }
                else {
                  std::cerr << "Parser::readVTK - Unsupported CELL_DATA FIELD type: " << dataType << "\n";
                  break;
                }

                filestream.get(); // consume trailing '\n'
              }
            }
            else if (dataKeyword == "POINT_DATA") {
              // Back up - we've hit the next section
              filestream.seekg(-static_cast<int>(line.length()) - 1, std::ios_base::cur);
              break;
            }
          }
        }
      }

      if (malformed || vertices.size() != numPoints) {
        throw ParseError(a_filename,
                         0,
                         "the binary file is truncated or corrupted: it declares " + std::to_string(numPoints) +
                           " points and " + std::to_string(numPolygons) + " polygons");
      }

      filestream.close();
    }
    else {
      throw ParseError(a_filename, 0, "cannot open the file");
    }

    break;
  }
  default: {
    ParserDetail::open(a_filename, std::ios::in | std::ios::binary);
    ParserDetail::unknownEncoding(a_filename);
  }
  }

  return ParserDetail::makeSoup<T>(
    a_filename, std::move(vertices), std::move(facets), std::move(vertexProperties), std::move(faceProperties));
}

template <typename T>
[[nodiscard]] std::vector<PolygonSoup<T>>
Parser::readVTK(const std::vector<std::string>& a_filenames)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readVTK requires T to be a floating-point type");
  std::vector<PolygonSoup<T>> soups;

  soups.reserve(a_filenames.size());
  for (const auto& f : a_filenames) {
    soups.emplace_back(Parser::readVTK<T>(f));
  }

  return soups;
}

template <typename T>
[[nodiscard]] PolygonSoup<T>
Parser::readOBJ(const std::string& a_filename)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readOBJ requires T to be a floating-point type");

  // OBJ stores a single global vertex table; faces reference it by (1-based) index. Texture/normal indices are
  // discarded since EBGeometry recomputes vertex normals when building the DCEL mesh.
  std::vector<Vec3T<T>>            vertices;
  std::vector<std::vector<size_t>> facets;
  ParserDetail::GroupReader        groups;

  std::ifstream filestream = ParserDetail::open(a_filename);

  {
    std::string line;
    size_t      lineNumber = 0;

    // One stream for every line, and one for every face index, each reset to its next string in turn:
    // constructing a stream per line and per index would cost as much as reading the numbers.
    std::stringstream sstream;
    sstream.imbue(std::locale::classic());
    std::stringstream tokstream;
    tokstream.imbue(std::locale::classic());

    while (std::getline(filestream, line)) {
      lineNumber++;

      sstream.str(line);
      sstream.clear();

      std::string keyword;
      sstream >> keyword;

      if (keyword == "v") {
        // Vertex record: v x y z [w]. The optional w coordinate is ignored.
        T x = T(0);
        T y = T(0);
        T z = T(0);

        sstream >> x >> y >> z;

        if (sstream.fail()) {
          throw ParseError(a_filename, lineNumber, "malformed vertex line '" + line + "'");
        }

        vertices.emplace_back(Vec3T<T>(x, y, z));
      }
      else if (keyword == "f") {
        // Face record: f t0 t1 t2 ..., where each token ti is 'v', 'v/vt', 'v/vt/vn', or 'v//vn'. Only the
        // vertex index is used. OBJ indices are 1-based; negative indices count back from the current vertex list.
        std::vector<size_t> facet;
        std::string         token;

        facet.reserve(4);

        while (sstream >> token) {
          // Some exporters end a face line with a comment.
          if (token[0] == '#') {
            break;
          }

          tokstream.str(token.substr(0, token.find('/')));
          tokstream.clear();

          long idx = 0;
          tokstream >> idx;

          // OBJ indices start at 1, so 0 is as invalid as a token that is not a number.
          if (tokstream.fail() || idx == 0) {
            throw ParseError(a_filename, lineNumber, "malformed face index '" + token + "'");
          }

          if (idx > 0) {
            facet.emplace_back(static_cast<size_t>(idx - 1));
          }
          else if (idx < 0) {
            facet.emplace_back(static_cast<size_t>(static_cast<long>(vertices.size()) + idx));
          }
        }

        // Skip degenerate faces (points/lines); polygons with three or more vertices are supported.
        if (facet.size() >= 3) {
          facets.emplace_back(std::move(facet));
          groups.face();
        }
      }
      else if (keyword == "g" || keyword == "o") {
        // A group or an object: the faces after it are in the group of that name (none for no name).
        groups.start(ParserDetail::restOfLine(sstream));
      }
      // All other records (vt, vn, vp, s, usemtl, mtllib, '#' comments, blank lines) are ignored.
    }
  }

  return ParserDetail::makeSoup<T>(a_filename, std::move(vertices), std::move(facets), {}, {}, groups.take());
}

template <typename T>
[[nodiscard]] std::vector<PolygonSoup<T>>
Parser::readOBJ(const std::vector<std::string>& a_filenames)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readOBJ requires T to be a floating-point type");
  std::vector<PolygonSoup<T>> soups;

  soups.reserve(a_filenames.size());
  for (const auto& f : a_filenames) {
    soups.emplace_back(Parser::readOBJ<T>(f));
  }

  return soups;
}

template <typename T>
[[nodiscard]] inline PolygonSoup<T>
Parser::readIntoPolygonSoup(const std::string& a_filename)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readIntoPolygonSoup requires T to be a floating-point type");

  switch (Parser::getFileType(a_filename)) {
  case Parser::FileType::STL: {
    return Parser::readSTL<T>(a_filename);
  }
  case Parser::FileType::PLY: {
    return Parser::readPLY<T>(a_filename);
  }
  case Parser::FileType::VTK: {
    return Parser::readVTK<T>(a_filename);
  }
  case Parser::FileType::OBJ: {
    return Parser::readOBJ<T>(a_filename);
  }
  default: {
    throw ParseError(a_filename, 0, "unsupported file type; the extension must be .stl, .ply, .vtk or .obj");
  }
  }
}

template <typename T>
[[nodiscard]] inline std::vector<PolygonSoup<T>>
Parser::readIntoPolygonSoup(const std::vector<std::string>& a_files)
{
  std::vector<PolygonSoup<T>> soups;

  soups.reserve(a_files.size());
  for (const auto& file : a_files) {
    soups.emplace_back(Parser::readIntoPolygonSoup<T>(file));
  }

  return soups;
}

template <typename T>
[[nodiscard]] inline EBGeometry::DCEL::MeshT<T>
Parser::readIntoDCEL(const std::string& a_filename, Pool& a_pool, const OnDefect a_onDefect)
{
  return Parser::readIntoPolygonSoup<T>(a_filename).convertToDCEL(a_pool, a_onDefect);
}

template <typename T>
[[nodiscard]] inline std::vector<EBGeometry::DCEL::MeshT<T>>
Parser::readIntoDCEL(const std::vector<std::string>& a_files, Pool& a_pool, const OnDefect a_onDefect)
{
  std::vector<EBGeometry::DCEL::MeshT<T>> meshes;

  meshes.reserve(a_files.size());
  for (const auto& file : a_files) {
    meshes.emplace_back(Parser::readIntoDCEL<T>(file, a_pool, a_onDefect));
  }

  return meshes;
}

template <typename T>
[[nodiscard]] inline FlatMeshSDF<T>
Parser::readIntoFlatMeshSDF(const std::string& a_filename, Pool& a_pool, const OnDefect a_onDefect)
{
  const auto mesh = Parser::readIntoDCEL<T>(a_filename, a_pool, a_onDefect);

  return FlatMeshSDF<T>(mesh, a_pool);
}

template <typename T>
[[nodiscard]] inline std::vector<FlatMeshSDF<T>>
Parser::readIntoFlatMeshSDF(const std::vector<std::string>& a_files, Pool& a_pool, const OnDefect a_onDefect)
{
  std::vector<FlatMeshSDF<T>> sdfs;

  sdfs.reserve(a_files.size());
  for (const auto& file : a_files) {
    sdfs.emplace_back(Parser::readIntoFlatMeshSDF<T>(file, a_pool, a_onDefect));
  }

  return sdfs;
}

template <typename T, size_t K>
[[nodiscard]] inline MeshSDF<T, K>
Parser::readIntoMeshSDF(const std::string&      a_filename,
                        Pool&                   a_pool,
                        const BVH::Construction a_construction,
                        const OnDefect          a_onDefect)
{
  return Parser::readIntoMeshSDF<T, K>(
    a_filename, a_pool, a_construction, MeshSDF<T, K>::defaultConstructionOptions(), a_onDefect);
}

template <typename T, size_t K>
[[nodiscard]] inline MeshSDF<T, K>
Parser::readIntoMeshSDF(const std::string&              a_filename,
                        Pool&                           a_pool,
                        const BVH::Construction         a_construction,
                        const BVH::ConstructionOptions& a_options,
                        const OnDefect                  a_onDefect)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readIntoMeshSDF requires T to be a floating-point type");
  static_assert(K > 0, "Parser::readIntoMeshSDF requires K > 0");

  const auto mesh = Parser::readIntoDCEL<T>(a_filename, a_pool, a_onDefect);

  return MeshSDF<T, K>(mesh, a_pool, a_construction, a_options);
}

template <typename T, size_t K>
[[nodiscard]] inline std::vector<MeshSDF<T, K>>
Parser::readIntoMeshSDF(const std::vector<std::string>& a_files,
                        Pool&                           a_pool,
                        const BVH::Construction         a_construction,
                        const OnDefect                  a_onDefect)
{
  return Parser::readIntoMeshSDF<T, K>(
    a_files, a_pool, a_construction, MeshSDF<T, K>::defaultConstructionOptions(), a_onDefect);
}

template <typename T, size_t K>
[[nodiscard]] inline std::vector<MeshSDF<T, K>>
Parser::readIntoMeshSDF(const std::vector<std::string>& a_files,
                        Pool&                           a_pool,
                        const BVH::Construction         a_construction,
                        const BVH::ConstructionOptions& a_options,
                        const OnDefect                  a_onDefect)
{
  std::vector<MeshSDF<T, K>> sdfs;

  sdfs.reserve(a_files.size());
  for (const auto& file : a_files) {
    sdfs.emplace_back(Parser::readIntoMeshSDF<T, K>(file, a_pool, a_construction, a_options, a_onDefect));
  }

  return sdfs;
}

template <typename T, size_t K, size_t W>
[[nodiscard]] inline TriMeshSDF<T, K, W>
Parser::readIntoTriMeshSDF(const std::string&      a_filename,
                           Pool&                   a_pool,
                           const BVH::Construction a_construction,
                           const OnDefect          a_onDefect)
{
  return Parser::readIntoTriMeshSDF<T, K, W>(
    a_filename, a_pool, a_construction, TriMeshSDF<T, K, W>::defaultConstructionOptions(4), a_onDefect);
}

template <typename T, size_t K, size_t W>
[[nodiscard]] inline TriMeshSDF<T, K, W>
Parser::readIntoTriMeshSDF(const std::string&              a_filename,
                           Pool&                           a_pool,
                           const BVH::Construction         a_construction,
                           const BVH::ConstructionOptions& a_options,
                           const OnDefect                  a_onDefect)
{
  static_assert(std::is_floating_point_v<T>, "Parser::readIntoTriMeshSDF requires T to be a floating-point type");
  static_assert(K > 0, "Parser::readIntoTriMeshSDF requires K > 0");
  static_assert(W > 0, "Parser::readIntoTriMeshSDF requires W > 0");

  const auto triangles = Parser::readIntoTriangles<T>(a_filename, a_onDefect);

  return TriMeshSDF<T, K, W>(triangles, a_pool, a_construction, a_options);
}

template <typename T, size_t K, size_t W>
[[nodiscard]] inline std::vector<TriMeshSDF<T, K, W>>
Parser::readIntoTriMeshSDF(const std::vector<std::string>& a_files,
                           Pool&                           a_pool,
                           const BVH::Construction         a_construction,
                           const OnDefect                  a_onDefect)
{
  return Parser::readIntoTriMeshSDF<T, K, W>(
    a_files, a_pool, a_construction, TriMeshSDF<T, K, W>::defaultConstructionOptions(4), a_onDefect);
}

template <typename T, size_t K, size_t W>
[[nodiscard]] inline std::vector<TriMeshSDF<T, K, W>>
Parser::readIntoTriMeshSDF(const std::vector<std::string>& a_files,
                           Pool&                           a_pool,
                           const BVH::Construction         a_construction,
                           const BVH::ConstructionOptions& a_options,
                           const OnDefect                  a_onDefect)
{
  std::vector<TriMeshSDF<T, K, W>> sdfs;

  sdfs.reserve(a_files.size());
  for (const auto& file : a_files) {
    sdfs.emplace_back(Parser::readIntoTriMeshSDF<T, K, W>(file, a_pool, a_construction, a_options, a_onDefect));
  }

  return sdfs;
}

template <typename T>
[[nodiscard]] inline std::vector<Triangle<T>>
Parser::readIntoTriangles(const std::string& a_filename, const OnDefect a_onDefect)
{
  return Parser::readIntoPolygonSoup<T>(a_filename).convertToTriangles(a_onDefect);
}

template <typename T>
[[nodiscard]] inline std::vector<std::vector<Triangle<T>>>
Parser::readIntoTriangles(const std::vector<std::string>& a_files, const OnDefect a_onDefect)
{
  std::vector<std::vector<Triangle<T>>> triangles;

  triangles.reserve(a_files.size());
  for (const auto& file : a_files) {
    triangles.emplace_back(Parser::readIntoTriangles<T>(file, a_onDefect));
  }

  return triangles;
}

template <typename T>
[[nodiscard]] inline std::vector<SphereCloud::Sphere<T>>
Parser::readSpheres(const std::string& a_filename)
{
  std::ifstream in(a_filename);

  if (!in) {
    throw ParseError(a_filename, 0, "cannot open the file of spheres");
  }

  // One number, the whole word, read in the "C" locale so that a decimal point is a point whatever the process's
  // locale is. A word that is no number (a header's "x", or "nan", which streams do not read) gives false.
  const auto number = [](const std::string& a_word, double& a_value) -> bool {
    std::istringstream word(a_word);

    word.imbue(std::locale::classic());

    return (word >> a_value) && (word >> std::ws).eof();
  };

  // Whether a word is written as a number, read or not: a digit or a point after an optional sign, or nan, inf or
  // infinity in any case. Only a first line with no such word is a header, so that a first sphere of "nan" or
  // "1e999" is reported like any other line's.
  const auto numeric = [](const std::string& a_word) -> bool {
    const size_t start = (a_word[0] == '+' || a_word[0] == '-') ? 1 : 0;

    if (start < a_word.size() && (std::isdigit(static_cast<unsigned char>(a_word[start])) || a_word[start] == '.')) {
      return true;
    }

    std::string rest = a_word.substr(start);

    for (char& c : rest) {
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    return rest == "nan" || rest == "inf" || rest == "infinity";
  };

  std::vector<SphereCloud::Sphere<T>> spheres;

  std::string line;
  size_t      lineNumber = 0;
  bool        sawContent = false;

  while (std::getline(in, line)) {
    lineNumber++;

    const size_t comment = line.find('#');

    if (comment != std::string::npos) {
      line.erase(comment);
    }

    std::replace(line.begin(), line.end(), ',', ' ');

    std::istringstream       fields(line);
    std::vector<std::string> words;
    std::string              word;

    while (fields >> word) {
      words.push_back(word);
    }

    if (words.empty()) {
      continue;
    }

    const bool first = !sawContent;

    sawContent = true;

    double values[4] = {0.0, 0.0, 0.0, 0.0};
    size_t numbers   = 0;
    size_t bad       = words.size();
    bool   header    = first;

    for (size_t i = 0; i < words.size(); i++) {
      double value = 0.0;

      header = header && !numeric(words[i]);

      if (number(words[i], value)) {
        if (numbers < 4) {
          values[numbers] = value;
        }

        numbers++;
      }
      else if (bad == words.size()) {
        bad = i;
      }
    }

    // A first line with no word written as a number is a header (a CSV's column names).
    if (header) {
      continue;
    }

    if (bad < words.size()) {
      throw ParseError(a_filename, lineNumber, "'" + words[bad] + "' is not a finite number");
    }
    if (words.size() != 4) {
      throw ParseError(a_filename,
                       lineNumber,
                       "expected four numbers, x y z r (the center and the radius), not " +
                         std::to_string(words.size()));
    }

    SphereCloud::Sphere<T> sphere;

    sphere.m_center = Vec3T<T>(static_cast<T>(values[0]), static_cast<T>(values[1]), static_cast<T>(values[2]));
    sphere.m_radius = static_cast<T>(values[3]);

    for (size_t i = 0; i < 4; i++) {
      const T value = i < 3 ? sphere.m_center[i] : sphere.m_radius;

      if (!std::isfinite(value)) {
        throw ParseError(a_filename, lineNumber, "'" + words[i] + "' is not a finite number in this precision");
      }
    }

    if (sphere.m_radius < T(0)) {
      throw ParseError(a_filename, lineNumber, "the radius '" + words[3] + "' is negative");
    }

    spheres.push_back(sphere);
  }

  if (in.bad()) {
    throw ParseError(a_filename, lineNumber, "cannot read the file of spheres");
  }
  if (spheres.empty()) {
    throw ParseError(a_filename, 0, "the file has no spheres");
  }

  return spheres;
}

template <typename T, size_t K, size_t W>
[[nodiscard]] inline SphereCloudBVH<T, K, W>
Parser::readIntoSphereCloudBVH(const std::string& a_filename, Pool& a_pool)
{
  return SphereCloudBVH<T, K, W>(a_pool, Parser::readSpheres<T>(a_filename));
}

} // namespace EBGeometry

#endif
