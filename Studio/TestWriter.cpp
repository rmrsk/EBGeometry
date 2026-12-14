// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Tests of ebgstudio's writer (Writer.hpp): the viewer's edits of a domain written into a copy of a model, as
// the viewer makes them (a clicked surface, a renamed group, a new domain), then read again; undo and redo; no write
// over a file changed on disk; and no write at all when one of its files cannot be written.

#include "Document.hpp"
#include "Writer.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <unistd.h>
#endif

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

using namespace EBGeometry;

namespace {

using T = double;

// A fresh copy of the test model, its model.ebg and the setup.ebg that includes it.
std::string
copyOfWire(const std::string& a_name)
{
  namespace fs = std::filesystem;

  const fs::path to = fs::temp_directory_path() / ("ebgstudio-writer-" + a_name);

  fs::remove_all(to);
  fs::create_directories(to);

  for (const char* file : {"model.ebg", "setup.ebg"}) {
    fs::copy_file(fs::path(EBGEOMETRY_TEST_DATA_DIR) / "language" / "wire" / file, to / file);
  }

  return to.string();
}

std::string
text(const std::string& a_path)
{
  return Studio::readFile(a_path).value_or("");
}

} // namespace

TEST_CASE("Writer: a clicked surface without a label is named, and the group is written by the name", "[Studio]")
{
  const std::string folder = copyOfWire("click");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  // The viewer adds a group "walls" holding the piece of the wire's surface between the core and the gas, as a click
  // makes it.
  RegionNames names = model.names();
  DomainSetup setup = model.domain("flow").setup();

  const uint32_t walls = setup.addSurfaceGroup();

  SurfaceRef<T> piece;

  piece.m_surface        = 1; // the cylinder, the object's second leaf
  piece.m_ownerRegion    = 2;
  piece.m_neighborRegion = 1;

  setup.add(walls, SurfaceSelector::piece(piece));
  names.setSurfaceGroup(0, walls, "walls");

  const std::string question = writer.edited(names, setup);

  CHECK_THAT(question, Catch::Matchers::StartsWith("Name the cylinder at"));
  CHECK_THAT(question, Catch::Matchers::EndsWith("model.ebg:4"));

  CHECK(writer.named("wire").empty());

  // The label after the cylinder's call, the group at the end of the domain, the rest as written.
  CHECK_THAT(text(folder + "/model.ebg"),
             Catch::Matchers::ContainsSubstring("wire = cylinder((0, 0, -1), (0, 0, 1), 0.2).label(\"wire\")\n"));
  CHECK(text(folder + "/setup.ebg") == R"(ebg 1

include("model.ebg")

material air { density = 1.2 }

domain flow {
  subdomain fluid = gas
  # where the air enters
  group inflow = label("inlet") { velocity = (1, 0, 0) }
  group far = remaining()
  group walls = label("wire", between = (core, gas))
}
)");

  // The model reads, and the group holds the piece.
  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  const Language::ModelDomain& flow = again.domain("flow");

  REQUIRE(flow.getNumSurfaceGroups() == 3U);
  CHECK(flow.surfaceGroupName(2) == "walls");
  CHECK(flow.surfaceGroupProperties(0).vector<T>("velocity") == Vec3T<T>(1, 0, 0));

  piece.m_surfaceLabel = again.index().findSurfaceLabel("wire");

  CHECK(flow.setup().surfaceGroupOf(piece) == 2U);

  // Undo restores both files; redo writes them again.
  const std::string written = text(folder + "/setup.ebg");

  CHECK(writer.undo());
  CHECK(text(folder + "/setup.ebg") == text(std::string(EBGEOMETRY_TEST_DATA_DIR) + "/language/wire/setup.ebg"));
  CHECK(text(folder + "/model.ebg") == text(std::string(EBGEOMETRY_TEST_DATA_DIR) + "/language/wire/model.ebg"));
  CHECK(writer.redo());
  CHECK(text(folder + "/setup.ebg") == written);
  CHECK_FALSE(writer.redo());
}

TEST_CASE("Writer: a renamed group keeps its properties; an unchanged one is kept as written", "[Studio]")
{
  const std::string folder = copyOfWire("rename");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  RegionNames names = model.names();

  names.setSurfaceGroup(0, 0, "entry");

  CHECK(writer.edited(names, model.domain("flow").setup()).empty());

  // The renamed group is written anew where it was, with its comment and properties; the other is kept as written.
  CHECK(text(folder + "/setup.ebg") == R"(ebg 1

include("model.ebg")

material air { density = 1.2 }

domain flow {
  subdomain fluid = gas
  # where the air enters
  group entry = label("inlet") { velocity = (1, 0, 0) }
  group far = remaining()
}
)");
}

TEST_CASE("Writer: through a store of its own, edits and undo change the store's texts, not the files", "[Studio]")
{
  const std::string folder    = copyOfWire("store");
  const std::string setupFile = folder + "/setup.ebg";
  const std::string onDisk    = text(setupFile);

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(setupFile, pool);

  // The setup file held in memory, as ebgstudio's document holds the model's main file.
  std::string held = onDisk;

  Studio::Store store;

  store.m_read = [&](const std::string& a_file) -> std::optional<std::string> {
    return (a_file == setupFile) ? std::optional<std::string>(held) : Studio::readFile(a_file);
  };
  store.m_write = [&](const Studio::Texts& a_files, const Studio::Texts&) {
    for (const auto& [file, written] : a_files) {
      REQUIRE(file == setupFile);

      held = written.value_or("");
    }

    return true;
  };

  Studio::Writer<T> writer(setupFile);

  writer.setStore(store);
  writer.attach(model);

  RegionNames names = model.names();

  names.setSurfaceGroup(0, 0, "entry");

  CHECK(writer.edited(names, model.domain("flow").setup()).empty());

  CHECK(held.find("group entry = label(\"inlet\")") != std::string::npos);
  CHECK(text(setupFile) == onDisk);

  // Undone, the store holds the text as read; the file was never touched.
  CHECK(writer.undo());
  CHECK(held == onDisk);
  CHECK(text(setupFile) == onDisk);
}

TEST_CASE("Writer: surface groups without a domain make a new one, named when asked", "[Studio]")
{
  const std::string folder = copyOfWire("new");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  // Names without domains, and one group holding the gas's surfaces.
  RegionNames names(model.index());
  DomainSetup setup;

  const uint32_t group = setup.addSurfaceGroup();

  setup.add(group, SurfaceSelector::region(1));
  names.setSurfaceGroup(group, "gas walls");

  CHECK(writer.edited(names, setup) == "Name the new domain");
  CHECK(writer.named("heat").empty());

  CHECK_THAT(text(folder + "/setup.ebg"),
             Catch::Matchers::EndsWith("}\n\ndomain heat {\n  group gas_walls = region(gas)\n}\n"));

  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  CHECK(again.getNumDomains() == 2U);
}

TEST_CASE("Writer: a file with CRLF line endings keeps them on every line, the new ones too", "[Studio]")
{
  // The test model as an editor on Windows saves it.
  const std::string folder = copyOfWire("crlf");

  for (const char* file : {"/model.ebg", "/setup.ebg"}) {
    const std::string lf = text(folder + file);

    std::string crlf;

    for (const char c : lf) {
      crlf += (c == '\n') ? std::string("\r\n") : std::string(1, c);
    }

    std::ofstream(folder + file, std::ios::binary) << crlf;
  }

  const std::string model = text(folder + "/model.ebg");

  Pool pool(hostMemoryResource());

  const auto read = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(read);

  RegionNames names(read.index());
  DomainSetup setup;

  const uint32_t group = setup.addSurfaceGroup();

  setup.add(group, SurfaceSelector::region(1));
  names.setSurfaceGroup(group, "gas walls");

  writer.newDomainName("heat");

  CHECK(writer.edited(names, setup).empty());

  const std::string written = text(folder + "/setup.ebg");

  CHECK_THAT(written, Catch::Matchers::EndsWith("}\r\n\r\ndomain heat {\r\n  group gas_walls = region(gas)\r\n}\r\n"));
  CHECK(Studio::withOneLineEnding(written) == written);
  CHECK(text(folder + "/model.ebg") == model);

  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  CHECK(again.getNumDomains() == 2U);
}

TEST_CASE("Document: a saved text with CRLF line endings has them on every line, and is read again", "[Studio]")
{
  namespace fs = std::filesystem;

  const fs::path folder = fs::temp_directory_path() / "ebgstudio-document-crlf";

  fs::remove_all(folder);
  fs::create_directories(folder);

  const std::string file = (folder / "model.ebg").string();

  std::ofstream(file, std::ios::binary) << "ebg 1\r\nobject sphere((0, 0, 0), 1)\r\n";

  Studio::Document document;
  std::string      error;

  REQUIRE(document.open(file, error));

  // A line typed in the editor ends in LF.
  document.setText(document.text() + "# typed\n");

  const uint64_t typed = document.generation();

  REQUIRE(document.save(error));

  CHECK(text(file) == "ebg 1\r\nobject sphere((0, 0, 0), 1)\r\n# typed\r\n");
  CHECK(document.text() == text(file));
  CHECK_FALSE(document.modified());
  CHECK(document.generation() != typed);

  // A save that fails leaves the text as typed.
  document.setText(document.text() + "# again\n");

  const std::string unsaved = document.text();

  CHECK_FALSE(document.saveAs((folder / "missing" / "model.ebg").string(), error));
  CHECK(document.text() == unsaved);

  // A text with LF line endings is saved as it is, and not read again for it.
  std::ofstream(file, std::ios::binary) << "ebg 1\nobject sphere((0, 0, 0), 1)\n";

  REQUIRE(document.open(file, error));

  document.setText(document.text() + "# typed\n");

  const uint64_t lf = document.generation();

  REQUIRE(document.save(error));

  CHECK(text(file) == "ebg 1\nobject sphere((0, 0, 0), 1)\n# typed\n");
  CHECK(document.generation() == lf);
}

TEST_CASE("Writer: a text with any CRLF line ending gets CRLF on every line, one without keeps LF", "[Studio]")
{
  CHECK(Studio::withOneLineEnding("a\nb\n") == "a\nb\n");
  CHECK(Studio::withOneLineEnding("a\r\nb\nc\n") == "a\r\nb\r\nc\r\n");
  CHECK(Studio::withOneLineEnding("\na\r\n") == "\r\na\r\n");
  CHECK(Studio::withOneLineEnding("") == "");
}

TEST_CASE("Writer: a new domain takes the name given beforehand, kept apart from the model's names", "[Studio]")
{
  const std::string folder = copyOfWire("named-domain");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  RegionNames names(model.index());
  DomainSetup setup;

  const uint32_t group = setup.addSurfaceGroup();

  setup.add(group, SurfaceSelector::region(1));
  names.setSurfaceGroup(group, "gas walls");

  // "air" is a value and a material of the model already: the domain is written as air_2, with no question.
  writer.newDomainName("air");

  CHECK(writer.edited(names, setup).empty());
  CHECK_THAT(text(folder + "/setup.ebg"),
             Catch::Matchers::EndsWith("}\n\ndomain air_2 {\n  group gas_walls = region(gas)\n}\n"));

  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  CHECK(again.getNumDomains() == 2U);
  CHECK(again.domain(1).name() == "air_2");
}

TEST_CASE("Writer: a subdomain is added after the domain's last, and a model without the domain gets it", "[Studio]")
{
  const std::string folder = copyOfWire("subdomain");

  Pool pool(hostMemoryResource());

  const std::string setupFile = folder + "/setup.ebg";
  const auto        model     = Language::read<T>(setupFile, pool);

  // Into the domain flow, after its subdomain fluid's line.
  const auto into = Studio::subdomainEdit(model, "flow", "core", "core", setupFile);

  REQUIRE(into.has_value());

  std::string text = Studio::readFile(setupFile).value_or("");

  text.replace(into->m_begin, into->m_end - into->m_begin, into->m_text);

  CHECK(text.find("  subdomain fluid = gas\n  subdomain core = core\n") != std::string::npos);

  // A domain the model does not have: added, holding the subdomain, at the end of the file named.
  const auto added = Studio::subdomainEdit(model, "heat", "solid", "core", setupFile);

  REQUIRE(added.has_value());
  CHECK(added->m_text == "\ndomain heat {\n  subdomain solid = core\n}\n");
  CHECK(added->m_begin == Studio::readFile(setupFile).value_or("").size());

  // Nor a domain, nor a file the model reads: nothing.
  CHECK_FALSE(Studio::subdomainEdit(model, "heat", "solid", "core", folder + "/other.ebg").has_value());

  // The edited text reads, with the subdomain in the domain.
  REQUIRE(Studio::Writer<T>::writeFiles({{setupFile, text}}, {{setupFile, Studio::readFile(setupFile)}}));

  const auto again = Language::read<T>(setupFile, pool);

  CHECK(again.domain("flow").getNumSubdomains() == 2U);
  CHECK(again.domain("flow").subdomainName(1) == "core");
}

TEST_CASE("Writer: a second domain is added empty at the end of the main file, and reads", "[Studio]")
{
  const std::string folder = copyOfWire("domain-add");

  Pool pool(hostMemoryResource());

  const std::string setupFile = folder + "/setup.ebg";
  const auto        model     = Language::read<T>(setupFile, pool);

  // A domain of a name the model has: nothing. Nor into a file the model does not read.
  CHECK_FALSE(Studio::domainAddition(model, "flow", setupFile).has_value());
  CHECK_FALSE(Studio::domainAddition(model, "heat", folder + "/other.ebg").has_value());

  const auto added = Studio::domainAddition(model, "heat", setupFile);

  REQUIRE(added.has_value());
  CHECK(added->m_text == "\ndomain heat {\n}\n");

  std::string text = Studio::readFile(setupFile).value_or("");

  CHECK(added->m_begin == text.size());

  text.replace(added->m_begin, added->m_end - added->m_begin, added->m_text);

  REQUIRE(Studio::Writer<T>::writeFiles({{setupFile, text}}, {{setupFile, Studio::readFile(setupFile)}}));

  // Both domains read; the new one is empty, and the first keeps its subdomains.
  const auto again = Language::read<T>(setupFile, pool);

  CHECK(again.getNumDomains() == model.getNumDomains() + 1U);
  CHECK(again.domain("heat").getNumSubdomains() == 0U);
  CHECK(again.domain("flow").getNumSubdomains() == model.domain("flow").getNumSubdomains());
}

TEST_CASE("Writer: a domain reset takes out its conditions, or everything in it, and reads", "[Studio]")
{
  const std::string folder = copyOfWire("domain-reset");

  Pool pool(hostMemoryResource());

  const std::string setupFile = folder + "/setup.ebg";
  const auto        model     = Language::read<T>(setupFile, pool);
  const std::string original  = Studio::readFile(setupFile).value_or("");

  // Applied back to front, so that each edit's offsets still index the text.
  const auto applied = [&original](std::vector<Language::TextEdit> a_edits) {
    std::sort(a_edits.begin(), a_edits.end(), [](const auto& a, const auto& b) { return a.m_begin > b.m_begin; });

    std::string text = original;

    for (const Language::TextEdit& e : a_edits) {
      text.replace(e.m_begin, e.m_end - e.m_begin, e.m_text);
    }

    return text;
  };

  // A domain the model does not have: nothing to take out.
  CHECK(Studio::domainReset(model, "heat", false).empty());

  // The conditions: the subdomains kept.
  const std::string conditions = applied(Studio::domainReset(model, "flow", false));

  CHECK(conditions.find("group") == std::string::npos);
  CHECK(conditions.find("velocity") == std::string::npos);
  CHECK(conditions.find("subdomain fluid = gas") != std::string::npos);

  REQUIRE(Studio::Writer<T>::writeFiles({{setupFile, conditions}}, {{setupFile, original}}));

  const auto kept = Language::read<T>(setupFile, pool);

  CHECK(kept.domain("flow").getNumSubdomains() == model.domain("flow").getNumSubdomains());
  CHECK(kept.domain("flow").setup().getNumSurfaceGroups() == 0U);

  // Everything: the domain left empty, and still read.
  const std::string all = applied(Studio::domainReset(model, "flow", true));

  CHECK(all.find("subdomain") == std::string::npos);

  REQUIRE(Studio::Writer<T>::writeFiles({{setupFile, all}}, {{setupFile, conditions}}));

  const auto empty = Language::read<T>(setupFile, pool);

  CHECK(empty.domain("flow").getNumSubdomains() == 0U);
}

namespace {

// A model of a labeled duct and an unlabeled post, written to a folder of its own.
std::string
labeledModel(const std::string& a_name)
{
  namespace fs = std::filesystem;

  const fs::path folder = fs::temp_directory_path() / ("ebgstudio-writer-" + a_name);

  fs::remove_all(folder);
  fs::create_directories(folder);

  std::ofstream(folder / "model.ebg", std::ios::binary)
    << "ebg 1\n"
       "duct = box((0, 0, 0), (4, 1, 1)).label(\"wall\")\n"
       "post = cylinder((1, 0.5, 0), (1, 0.5, 1), 0.2).label(\"pin\", cap1 = \"top\")\n"
       "object overlay {\n"
       "  region air = duct\n"
       "  region solid = post\n"
       "}\n"
       "duct.label(xmax = \"outlet\")\n"
       "domain flow {\n"
       "  subdomain air = air\n"
       "  group walls = label(\"wall\") { velocity = 0 }\n"
       "}\n";

  return (folder / "model.ebg").string();
}

// The text with the edits made, back to front so that each one's offsets still index it.
std::string
applied(std::string a_text, std::vector<Language::TextEdit> a_edits)
{
  std::sort(a_edits.begin(), a_edits.end(), [](const auto& a, const auto& b) { return a.m_begin > b.m_begin; });

  for (const Language::TextEdit& e : a_edits) {
    a_text.replace(e.m_begin, e.m_end - e.m_begin, e.m_text);
  }

  return a_text;
}

// The index among the model's shapes of the one built by a call of a_shape.
template <class M>
uint32_t
siteOf(const M& a_model, const std::string& a_shape)
{
  for (uint32_t s = 0; s < a_model.shapes().size(); s++) {
    if (a_model.shapes()[s].m_shape == a_shape) {
      return s;
    }
  }

  return 0xFFFFFFFFU;
}

} // namespace

TEST_CASE("Writer: a surface or one of its parts is labeled, relabeled and unlabeled where the text labels it",
          "[Studio]")
{
  const std::string file = labeledModel("labels");
  const std::string text = Studio::readFile(file).value_or("");

  Pool pool(hostMemoryResource());

  const auto     model = Language::read<T>(file, pool);
  const uint32_t duct  = siteOf(model, "box");
  const uint32_t post  = siteOf(model, "cylinder");

  REQUIRE(duct < model.shapes().size());
  REQUIRE(post < model.shapes().size());

  // A part not labeled yet: a label chained after the call's own.
  const std::string inlet = applied(text, Studio::surfaceLabelEdit(model, duct, "xmin", "inlet"));

  CHECK(inlet.find("box((0, 0, 0), (4, 1, 1)).label(\"wall\").label(xmin = \"inlet\")\n") != std::string::npos);

  // A part labeled already, by a statement of its own: changed in place, and taken out with its line.
  const std::string exit = applied(text, Studio::surfaceLabelEdit(model, duct, "xmax", "exit"));

  CHECK(exit.find("duct.label(xmax = \"exit\")\n") != std::string::npos);
  CHECK(applied(text, Studio::surfaceLabelEdit(model, duct, "xmax", "")).find("duct.label") == std::string::npos);

  // The whole surface: changed in place; its only argument taken out with its call.
  CHECK(applied(text, Studio::surfaceLabelEdit(model, duct, "", "skin")).find(".label(\"skin\")") != std::string::npos);
  CHECK(applied(text, Studio::surfaceLabelEdit(model, duct, "", "")).find("(4, 1, 1))\n") != std::string::npos);

  // One argument of several: the other kept.
  CHECK(applied(text, Studio::surfaceLabelEdit(model, post, "cap1", "")).find("0.2).label(\"pin\")\n") !=
        std::string::npos);
  CHECK(applied(text, Studio::surfaceLabelEdit(model, post, "", "")).find("0.2).label(cap1 = \"top\")\n") !=
        std::string::npos);

  // Nothing to take out, a label no label can be, or no such shape: no edits.
  CHECK(Studio::surfaceLabelEdit(model, post, "cap2", "").empty());
  CHECK(Studio::surfaceLabelEdit(model, post, "cap2", "a \"quoted\" label").empty());
  CHECK(Studio::surfaceLabelEdit(model, 1000U, "", "x").empty());

  // The new label reads, on the part.
  REQUIRE(Studio::Writer<T>::writeFiles({{file, inlet}}, {{file, text}}));

  const auto  again = Language::read<T>(file, pool);
  const auto& site  = again.shapes()[siteOf(again, "box")];
  const auto  xmin  = std::find(site.m_parts.begin(), site.m_parts.end(), "xmin") - site.m_parts.begin();

  REQUIRE(size_t(xmin) < site.m_partLabels.size());
  CHECK(site.m_partLabels[size_t(xmin)] == "inlet");
}

TEST_CASE("Writer: a condition is given the surfaces of a label, written or not yet", "[Studio]")
{
  const std::string file = labeledModel("selectors");
  const std::string text = Studio::readFile(file).value_or("");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(file, pool);

  // A written group: after its selectors, before its values.
  const auto added = Studio::selectorAddition(model, "flow", "walls", "outlet");

  REQUIRE(added.has_value());
  CHECK(applied(text, {*added}).find("group walls = label(\"wall\"), label(\"outlet\") { velocity = 0 }") !=
        std::string::npos);

  // A group not written yet: on a line of its own, after the domain's last item.
  const auto made = Studio::selectorAddition(model, "flow", "outflow", "outlet");

  REQUIRE(made.has_value());

  const std::string written = applied(text, {*made});

  CHECK(written.find("{ velocity = 0 }\n  group outflow = label(\"outlet\")\n}") != std::string::npos);

  // No such domain: nothing.
  CHECK_FALSE(Studio::selectorAddition(model, "heat", "walls", "outlet").has_value());

  // Both read.
  REQUIRE(Studio::Writer<T>::writeFiles({{file, written}}, {{file, text}}));
  CHECK(Language::read<T>(file, pool).domain("flow").getNumSurfaceGroups() == 2U);
}

TEST_CASE("Writer: a subdomain is taken out with its line, and the rest of the domain kept", "[Studio]")
{
  const std::string folder = copyOfWire("subdomain-out");

  Pool pool(hostMemoryResource());

  const std::string setupFile = folder + "/setup.ebg";
  const auto        model     = Language::read<T>(setupFile, pool);

  const auto out = Studio::subdomainRemoval(model, "flow", "fluid");

  REQUIRE(out.has_value());
  CHECK(out->m_text.empty());

  std::string text = Studio::readFile(setupFile).value_or("");

  text.replace(out->m_begin, out->m_end - out->m_begin, out->m_text);

  CHECK(text.find("subdomain") == std::string::npos);
  CHECK(text.find("domain flow {\n  # where the air enters\n  group inflow") != std::string::npos);

  // No such subdomain, or no such domain: nothing.
  CHECK_FALSE(Studio::subdomainRemoval(model, "flow", "solid").has_value());
  CHECK_FALSE(Studio::subdomainRemoval(model, "heat", "fluid").has_value());
}

TEST_CASE("Writer: a group the language cannot write is left out, and the note says so", "[Studio]")
{
  const std::string folder = copyOfWire("left-out");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  // A new domain: one group holding the gas's surfaces, and two empty ones.
  RegionNames names(model.index());
  DomainSetup setup;

  const uint32_t walls = setup.addSurfaceGroup();
  const uint32_t spare = setup.addSurfaceGroup();
  const uint32_t empty = setup.addSurfaceGroup();

  setup.add(walls, SurfaceSelector::region(1));
  names.setSurfaceGroup(walls, "walls");
  names.setSurfaceGroup(spare, "spare");
  names.setSurfaceGroup(empty, "empty");

  CHECK(writer.edited(names, setup) == "Name the new domain");
  CHECK(writer.named("heat").empty());

  CHECK_THAT(text(folder + "/setup.ebg"), Catch::Matchers::EndsWith("domain heat {\n  group walls = region(gas)\n}\n"));
  CHECK_THAT(writer.note(), Catch::Matchers::StartsWith("changed 1 file(s)"));
  CHECK_THAT(writer.note(),
             Catch::Matchers::EndsWith("left out what the language cannot write (an empty group, a "
                                       "selector, one member of a collection) of spare, empty"));
}

TEST_CASE("Writer: no write over a file changed on disk since it was read", "[Studio]")
{
  const std::string folder = copyOfWire("changed");

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  // The user saves setup.ebg in an editor after the model was read.
  std::ofstream(folder + "/setup.ebg", std::ios::binary | std::ios::app) << "# edited by hand\n";

  RegionNames names = model.names();

  names.setSurfaceGroup(0, 1, "outer");

  CHECK(writer.edited(names, model.domain("flow").setup()).empty());
  CHECK_THAT(writer.note(), Catch::Matchers::ContainsSubstring("has changed since the model was last read"));
  CHECK_THAT(text(folder + "/setup.ebg"), Catch::Matchers::EndsWith("# edited by hand\n"));
  CHECK_FALSE(writer.undo());
}

TEST_CASE("Writer: a file that is a link is written through it, the link kept", "[Studio]")
{
  namespace fs = std::filesystem;

  const std::string folder = copyOfWire("link");

  // setup.ebg a link to a file kept elsewhere.
  fs::rename(folder + "/setup.ebg", folder + "/shared-setup.ebg");

  // Windows makes links only for some users, and MinGW's standard library not at all.
  std::error_code linked;

  fs::create_symlink("shared-setup.ebg", folder + "/setup.ebg", linked);

  if (linked) {
    SKIP("no symbolic link could be made here: " << linked.message());
  }

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  RegionNames names = model.names();

  names.setSurfaceGroup(0, 1, "outer");

  CHECK(writer.edited(names, model.domain("flow").setup()).empty());
  CHECK(fs::is_symlink(folder + "/setup.ebg"));
  CHECK_THAT(text(folder + "/shared-setup.ebg"), Catch::Matchers::ContainsSubstring("group outer = remaining()"));

  CHECK(writer.undo());
  CHECK(fs::is_symlink(folder + "/setup.ebg"));
  CHECK_THAT(text(folder + "/shared-setup.ebg"), Catch::Matchers::ContainsSubstring("group far = remaining()"));
}

TEST_CASE("Writer: a domain made in the window is added to the file opened, and undone", "[Studio]")
{
  namespace fs = std::filesystem;

  const std::string folder = copyOfWire("made");
  const std::string opened = folder + "/model.ebg";
  const std::string before = text(opened);

  // The model alone, opened without its setup: no materials, no domains.
  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(opened, pool);

  Studio::Writer<T> writer(opened);

  writer.attach(model);

  RegionNames names(model.index());
  DomainSetup setup;

  setup.add(setup.addSurfaceGroup(), SurfaceSelector::region(1));
  names.setSurfaceGroup(0, "walls");

  CHECK(writer.edited(names, setup) == "Name the new domain");
  CHECK(writer.named("flow").empty());
  CHECK(text(opened) == before + "\ndomain flow {\n  group walls = region(gas)\n}\n");

  CHECK(writer.undo());
  CHECK(text(opened) == before);
  CHECK(writer.redo());
  CHECK_THAT(text(opened), Catch::Matchers::EndsWith("domain flow {\n  group walls = region(gas)\n}\n"));
}

TEST_CASE("Writer: what cannot be named where it is made is not written", "[Studio]")
{
  const std::string folder = copyOfWire("refused");

  // Two spheres sharing a label, a box used twice, and the wire as before.
  std::ofstream(folder + "/model.ebg", std::ios::binary) << R"(ebg 1

ball = sphere((3, 0, 0), 0.5).label("wall")
other = sphere((-3, 0, 0), 0.5).label("wall")
block = box((0, 3, 0), (1, 4, 1))

object overlay {
  region gas  = box((-4, -4, -4), (4, 6, 4))
  region core = union(ball, other, block, block.translate((0, 2, 0)))
}
)";
  std::ofstream(folder + "/setup.ebg", std::ios::binary) << "ebg 1\n\ninclude(\"model.ebg\")\n";

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  const std::string before = text(folder + "/model.ebg");

  const auto clickOn = [&](const uint32_t a_surface) {
    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names(model.index());
    DomainSetup setup;

    SurfaceRef<T> piece;

    piece.m_surface        = a_surface;
    piece.m_ownerRegion    = 2;
    piece.m_neighborRegion = 1;

    setup.add(setup.addSurfaceGroup(), SurfaceSelector::piece(piece));
    names.setSurfaceGroup(0, "picked");

    CHECK(writer.edited(names, setup) == "Name the new domain");
    CHECK(writer.named("flow").empty());

    return writer.note();
  };

  // A sphere whose label it shares: a new label would clash with it.
  CHECK_THAT(clickOn(1), Catch::Matchers::ContainsSubstring("is labeled \"wall\" with other shapes"));

  // The box used twice: a label where it is made would name both.
  CHECK_THAT(clickOn(3), Catch::Matchers::ContainsSubstring("is used 2 times"));

  CHECK(text(folder + "/model.ebg") == before);
}

TEST_CASE("Writer: a group naming a region group is kept as written, renamed or not", "[Studio]")
{
  const std::string folder = copyOfWire("region-group");

  // A cable of two regions, and a group naming the interface of the whole cable with the air.
  std::ofstream(folder + "/model.ebg", std::ios::binary) << R"(ebg 1

cable = overlay {
  region jacket = cylinder((0, 0, -1), (0, 0, 1), 0.5) material ptfe
  region core   = cylinder((0, 0, -1), (0, 0, 1), 0.2) material copper
}

object overlay {
  region air   = box((-2, -2, -2), (2, 2, 2)).label(xmin = "inlet") material air
  region cable = cable
}
)";
  std::ofstream(folder + "/setup.ebg", std::ios::binary) << R"(ebg 1

include("model.ebg")

domain flow {
  subdomain fluid = air
  group walls = interface(cable, air) # the cable
  group inflow = label("inlet")
  group far = remaining()
}
)";

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  Studio::Writer<T> writer(folder + "/setup.ebg");

  writer.attach(model);

  RegionNames names = model.names();

  names.setSurfaceGroup(0, 0, "cable_walls");
  names.setSurfaceGroup(0, 2, "outer");

  CHECK(writer.edited(names, model.domain("flow").setup()).empty());

  CHECK(text(folder + "/setup.ebg") == R"(ebg 1

include("model.ebg")

domain flow {
  subdomain fluid = air
  group cable_walls = interface(cable, air) # the cable
  group inflow = label("inlet")
  group outer = remaining()
}
)");
}

TEST_CASE("Writer: a write that cannot write one of its files changes none", "[Studio]")
{
  namespace fs = std::filesystem;

  // The click of the first test: a label in model.ebg and a group in setup.ebg, setup.ebg written second.
  const auto clickAndName = [](const std::string& a_folder) {
    Pool pool(hostMemoryResource());

    const auto model = Language::read<T>(a_folder + "/setup.ebg", pool);

    Studio::Writer<T> writer(a_folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names = model.names();
    DomainSetup setup = model.domain("flow").setup();

    const uint32_t walls = setup.addSurfaceGroup();

    SurfaceRef<T> piece;

    piece.m_surface        = 1;
    piece.m_ownerRegion    = 2;
    piece.m_neighborRegion = 1;

    setup.add(walls, SurfaceSelector::piece(piece));
    names.setSurfaceGroup(0, walls, "walls");

    CHECK_THAT(writer.edited(names, setup), Catch::Matchers::StartsWith("Name the cylinder at"));
    CHECK(writer.named("wire").empty());
    CHECK_THAT(writer.note(), Catch::Matchers::StartsWith("not written"));
    CHECK_FALSE(writer.undo());
  };

  const std::string original = std::string(EBGEOMETRY_TEST_DATA_DIR) + "/language/wire/";

  SECTION("setup.ebg's temporary cannot be made")
  {
    const std::string folder = copyOfWire("unwritable-temporary");

    fs::create_directory(folder + "/setup.ebg.ebgstudio-new");

    clickAndName(folder);

    CHECK(text(folder + "/model.ebg") == text(original + "model.ebg"));
    CHECK(text(folder + "/setup.ebg") == text(original + "setup.ebg"));
    CHECK_FALSE(fs::exists(folder + "/model.ebg.ebgstudio-new"));
  }

  SECTION("setup.ebg is read-only")
  {
    // Root writes a read-only file all the same (Windows has no such user).
#if !defined(_WIN32)
    if (geteuid() == 0) {
      SKIP("running as root");
    }
#endif

    const std::string folder = copyOfWire("read-only");

    fs::permissions(folder + "/setup.ebg", fs::perms::owner_read | fs::perms::group_read | fs::perms::others_read);

    clickAndName(folder);

    fs::permissions(folder + "/setup.ebg", fs::perms::owner_write, fs::perm_options::add);

    CHECK(text(folder + "/model.ebg") == text(original + "model.ebg"));
    CHECK(text(folder + "/setup.ebg") == text(original + "setup.ebg"));
    CHECK_FALSE(fs::exists(folder + "/model.ebg.ebgstudio-new"));
  }
}

TEST_CASE("Writer: a mesh is picked by its face group, or whole without one, and written by its label", "[Studio]")
{
  namespace fs = std::filesystem;

  // An octahedron in a box of air, its faces in two groups (top, bottom), and the same without groups.
  const std::string vertices = "v 1 0 0\nv -1 0 0\nv 0 1 0\nv 0 -1 0\nv 0 0 1\nv 0 0 -1\n";
  const std::string top      = "f 1 3 5\nf 1 6 3\nf 2 5 3\nf 2 3 6\n";
  const std::string bottom   = "f 1 5 4\nf 1 4 6\nf 2 4 5\nf 2 6 4\n";

  const auto folderWith = [&](const std::string& a_name, const std::string& a_mesh) {
    const fs::path to = fs::temp_directory_path() / ("ebgstudio-writer-" + a_name);

    fs::remove_all(to);
    fs::create_directories(to);

    std::ofstream(to / "part.obj", std::ios::binary) << a_mesh;
    std::ofstream(to / "model.ebg", std::ios::binary)
      << "ebg 1\n\nair  = box((-2, -2, -2), (2, 2, 2))\npart = mesh(\"part.obj\")\n\n"
         "object overlay {\n  region gas   = air material air\n  region solid = part "
         "material steel\n}\n";
    std::ofstream(to / "setup.ebg", std::ios::binary)
      << "ebg 1\n\ninclude(\"model.ebg\")\nmaterial air { density = 1.2 }\nmaterial steel { density = 7850 }\n\n"
         "domain flow {\n  subdomain fluid = gas\n  group far = remaining()\n}\n";

    return to.string();
  };

  Pool pool(hostMemoryResource());

  // A piece of the mesh's surface between the solid and the gas, as a click finds it: the mesh is the second leaf.
  SurfaceRef<T> piece;

  piece.m_surface        = 1;
  piece.m_ownerRegion    = 2;
  piece.m_neighborRegion = 1;

  SECTION("with face groups: the group clicked, by its label")
  {
    const std::string folder = folderWith("mesh-groups", vertices + "g top\n" + top + "g bottom\n" + bottom);
    const auto        model  = Language::read<T>(folder + "/setup.ebg", pool);

    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names = model.names();
    DomainSetup setup = model.domain("flow").setup();

    CHECK(names.pickedByLabel(1));
    CHECK_FALSE(names.pickedByLabel(0));

    // What the window picks of a face in the group top: the faces labeled top on this piece.
    SurfaceSelector selector = SurfaceSelector::piece(piece);

    selector.m_label = model.index().findSurfaceLabel("top").value();

    const uint32_t lid = setup.addSurfaceGroup();

    setup.add(lid, selector);
    names.setSurfaceGroup(0, lid, "lid");

    const std::string asked = writer.edited(names, setup);

    CAPTURE(asked);
    CHECK(asked.empty());
    CHECK_THAT(text(folder + "/setup.ebg"),
               Catch::Matchers::ContainsSubstring("group lid = label(\"top\", between = (solid, gas))"));
    CHECK(text(folder + "/model.ebg").find(".label(") == std::string::npos);
  }

  SECTION("without face groups: the whole mesh, named first")
  {
    const std::string folder = folderWith("mesh-plain", vertices + top + bottom);
    const auto        model  = Language::read<T>(folder + "/setup.ebg", pool);

    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names = model.names();
    DomainSetup setup = model.domain("flow").setup();

    CHECK(names.pickedByLabel(1));

    const uint32_t skin = setup.addSurfaceGroup();

    setup.add(skin, SurfaceSelector::piece(piece));
    names.setSurfaceGroup(0, skin, "skin");

    CHECK_THAT(writer.edited(names, setup), Catch::Matchers::StartsWith("Name the mesh at"));
    CHECK(writer.named("hull").empty());
    CHECK_THAT(text(folder + "/model.ebg"),
               Catch::Matchers::ContainsSubstring("part = mesh(\"part.obj\").label(\"hull\")"));
    CHECK_THAT(text(folder + "/setup.ebg"),
               Catch::Matchers::ContainsSubstring("group skin = label(\"hull\", between = (solid, gas))"));
  }
}

TEST_CASE("Writer: a picked level is written by the value making it, or hoisted into one named when asked", "[Studio]")
{
  const std::string folder = copyOfWire("levels");

  // Leaves: the two posts (the frame), then the bolts' two, then their copy's two.
  std::ofstream(folder + "/model.ebg", std::ios::binary) << R"(ebg 1

frame = union(box((-2, -2, -2), (-1, 2, 2)), box((1, -2, -2), (2, 2, 2)))
bolts = union(sphere((0, 0, 1), 0.2), sphere((0, 0, -1), 0.2))

object overlay {
  region gas  = box((-4, -4, -4), (4, 4, 4))
  region core = union(frame, union(bolts, bolts.translate((0, 1, 0))))
}
)";
  std::ofstream(folder + "/setup.ebg", std::ios::binary) << "ebg 1\n\ninclude(\"model.ebg\")\n";

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  const std::string before = text(folder + "/model.ebg");

  const auto pickLevel = [&](const uint32_t a_first, const uint32_t a_count, const std::string& a_name) {
    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names(model.index());
    DomainSetup setup;

    setup.add(setup.addSurfaceGroup(), SurfaceSelector::surfaces(a_first, a_count));
    names.setSurfaceGroup(0, "picked");

    CHECK(writer.edited(names, setup) == "Name the new domain");

    std::string question = writer.named("mech");

    if (!a_name.empty()) {
      CHECK_THAT(question, Catch::Matchers::StartsWith("Name the union at"));

      question = writer.named(a_name);
    }

    CHECK(question.empty());

    return writer.note();
  };

  // The frame (the gas's box is leaf 0): written by its value.
  CHECK_THAT(pickLevel(1, 2, ""), Catch::Matchers::StartsWith("changed"));
  CHECK_THAT(text(folder + "/setup.ebg"),
             Catch::Matchers::ContainsSubstring("domain mech {\n  group picked = surfaces(frame)\n}"));
  CHECK(text(folder + "/model.ebg") == before);

  // One copy of the bolts: their value is used twice, so it would name both.
  CHECK_THAT(pickLevel(3, 2, ""), Catch::Matchers::ContainsSubstring("is used 2 times"));

  // Both copies: a union written inside the core's, hoisted into a value of the name given (kept apart from frame).
  std::ofstream(folder + "/setup.ebg", std::ios::binary) << "ebg 1\n\ninclude(\"model.ebg\")\n";

  const auto fresh = Language::read<T>(folder + "/setup.ebg", pool);

  {
    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(fresh);

    RegionNames names(fresh.index());
    DomainSetup setup;

    setup.add(setup.addSurfaceGroup(), SurfaceSelector::surfaces(3, 4));
    names.setSurfaceGroup(0, "picked");

    CHECK(writer.edited(names, setup) == "Name the new domain");
    CHECK_THAT(writer.named("mech"), Catch::Matchers::EndsWith("model.ebg:8"));
    CHECK(writer.named("frame").empty());
    CHECK_THAT(writer.note(), Catch::Matchers::StartsWith("changed"));
  }

  CHECK(text(folder + "/model.ebg") == R"(ebg 1

frame = union(box((-2, -2, -2), (-1, 2, 2)), box((1, -2, -2), (2, 2, 2)))
bolts = union(sphere((0, 0, 1), 0.2), sphere((0, 0, -1), 0.2))

frame_2 = union(bolts, bolts.translate((0, 1, 0)))
object overlay {
  region gas  = box((-4, -4, -4), (4, 4, 4))
  region core = union(frame, frame_2)
}
)");
  CHECK_THAT(text(folder + "/setup.ebg"), Catch::Matchers::ContainsSubstring("group picked = surfaces(frame_2)"));

  // The model reads again, and the group holds the four bolts' surfaces.
  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  const DomainSetup& mech = again.domain("mech").setup();

  REQUIRE(mech.getNumSelectors() == 1U);
  CHECK(mech.getSelector(0).m_surface == 3U);
  CHECK(mech.getSelector(0).m_numSurfaces == 4U);
}

TEST_CASE("Writer: a level hoisted from a call written over several lines, named apart from the built-ins", "[Studio]")
{
  const std::string folder = copyOfWire("chain");

  // Leaves: the gas's box 0, the chain's two boxes 1 and 2, the spheres 3 and 4.
  std::ofstream(folder + "/model.ebg", std::ios::binary) << R"(ebg 1

object overlay {
  region gas  = box((-4, -4, -4), (4, 4, 4))
  region core = union(union(box((0, 0, 0), (1, 1, 1)),   # the base
                            box((0, 0, 1), (1, 1, 2)))
                        .translate((0, 1, 0)),
                      bvh_union(sphere((3, 0, 0), 0.2), sphere((-3, 0, 0), 0.2)))
}
)";
  std::ofstream(folder + "/setup.ebg", std::ios::binary) << "ebg 1\n\ninclude(\"model.ebg\")\n";

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(folder + "/setup.ebg", pool);

  {
    Studio::Writer<T> writer(folder + "/setup.ebg");

    writer.attach(model);

    RegionNames names(model.index());
    DomainSetup setup;

    setup.add(setup.addSurfaceGroup(), SurfaceSelector::surfaces(1, 2));
    names.setSurfaceGroup(0, "pair");

    CHECK(writer.edited(names, setup) == "Name the new domain");
    CHECK_THAT(writer.named("mech"), Catch::Matchers::EndsWith("model.ebg:5"));

    // A built-in's name is not taken: a value named box would hide the shape.
    CHECK(writer.named("box").empty());
    CHECK_THAT(writer.note(), Catch::Matchers::StartsWith("changed"));
  }

  CHECK(text(folder + "/model.ebg") == R"(ebg 1

box_2 = union(box((0, 0, 0), (1, 1, 1)),   # the base
                            box((0, 0, 1), (1, 1, 2)))
                        .translate((0, 1, 0))
object overlay {
  region gas  = box((-4, -4, -4), (4, 4, 4))
  region core = union(box_2,
                      bvh_union(sphere((3, 0, 0), 0.2), sphere((-3, 0, 0), 0.2)))
}
)");

  const auto again = Language::read<T>(folder + "/setup.ebg", pool);

  const DomainSetup& mech = again.domain("mech").setup();

  REQUIRE(mech.getNumSelectors() == 1U);
  CHECK(mech.getSelector(0).m_surface == 1U);
  CHECK(mech.getSelector(0).m_numSurfaces == 2U);
}

TEST_CASE("Writer: faces picked on a mesh are written as a part into its parts file, made and named when new",
          "[Studio]")
{
  namespace fs = std::filesystem;

  const fs::path folder = fs::temp_directory_path() / "ebgstudio-writer-faces";

  fs::remove_all(folder);
  fs::create_directories(folder / "meshes");
  fs::copy_file(fs::path(EBGEOMETRY_TEST_DATA_DIR) / "cube_groups.obj", folder / "meshes" / "cube.obj");

  std::ofstream(folder / "model.ebg", std::ios::binary) << "ebg 1\nobject mesh(\"meshes/cube.obj\")\n";

  Pool pool(hostMemoryResource());

  // cube_groups.obj: face 0 bottom, 1 top, 2-4 walls, 5 in no group. Faces 2 and 5 become "inlet": the parts file is
  // made next to the mesh, and the call names it.
  {
    const auto model = Language::read<T>((folder / "model.ebg").string(), pool);

    Studio::Writer<T> writer((folder / "model.ebg").string());

    writer.attach(model);

    CHECK(writer.faceParts(0, {2, 5}, "inlet").empty());
    CHECK(text((folder / "model.ebg").string()) ==
          "ebg 1\nobject mesh(\"meshes/cube.obj\", parts = \"meshes/cube.parts\")\n");
    CHECK_THAT(text((folder / "meshes" / "cube.parts").string()), Catch::Matchers::EndsWith("\ninlet 2 5\n"));

    // A name the language cannot read is refused, and nothing is written.
    CHECK_THAT(writer.faceParts(0, {1}, "out let"), Catch::Matchers::ContainsSubstring("letters, digits"));
  }

  // Read again: the part is read back. Face 5 moved to "outlet", face 2 stays "inlet"; the call is not changed again.
  {
    const auto model = Language::read<T>((folder / "model.ebg").string(), pool);

    CHECK_FALSE(model.index().findSurfaceLabel("inlet").isNone());

    Studio::Writer<T> writer((folder / "model.ebg").string());

    writer.attach(model);

    CHECK(writer.faceParts(0, {5}, "outlet").empty());
    CHECK(text((folder / "model.ebg").string()) ==
          "ebg 1\nobject mesh(\"meshes/cube.obj\", parts = \"meshes/cube.parts\")\n");

    const std::string parts = text((folder / "meshes" / "cube.parts").string());

    CHECK_THAT(parts, Catch::Matchers::ContainsSubstring("\ninlet 2\n"));
    CHECK_THAT(parts, Catch::Matchers::EndsWith("\noutlet 5\n"));

    // Moving every face of a part away drops the part.
    CHECK(writer.faceParts(0, {2}, "outlet").empty());
    const std::string moved = text((folder / "meshes" / "cube.parts").string());

    CHECK(moved.find("inlet") == std::string::npos);
    CHECK_THAT(moved, Catch::Matchers::EndsWith("\noutlet 2 5\n"));

    // Undone: the parts as before.
    CHECK(writer.undo());
    CHECK(text((folder / "meshes" / "cube.parts").string()) == parts);
  }

  // A shape that is no mesh: nothing written.
  std::ofstream(folder / "ball.ebg", std::ios::binary) << "ebg 1\nobject sphere((0, 0, 0), 1)\n";

  const auto ball = Language::read<T>((folder / "ball.ebg").string(), pool);

  Studio::Writer<T> writer((folder / "ball.ebg").string());

  writer.attach(ball);

  CHECK_THAT(writer.faceParts(0, {0}, "inlet"), Catch::Matchers::ContainsSubstring("parts of a mesh"));
}

TEST_CASE("Writer: every built-in shape and operation is made from the arguments a new call starts with, at any size",
          "[Studio]")
{
  Pool pool(hostMemoryResource());

  using Language::ArgKind;
  using Language::BuiltinKind;

  for (const Language::BuiltinSpec& spec : Language::builtins()) {
    const bool operation = spec.m_kind == BuiltinKind::Combination || spec.m_kind == BuiltinKind::Transform ||
                           spec.m_kind == BuiltinKind::Modifier;

    if (spec.m_kind != BuiltinKind::Shape && !operation) {
      continue;
    }

    for (const double size : {1.0, 0.37, 250.0}) {
      const double center[3] = {0.5, -2.0, 10.0};

      std::vector<std::pair<std::string, std::string>> arguments;

      bool complete = true;
      int  operands = 0;

      for (const Language::ArgSpec& arg : spec.m_args) {
        // An operation's operands, which the studio fills with the shapes it applies to: two spheres that overlap.
        if (operation && (arg.m_kind == ArgKind::Shape || arg.m_kind == ArgKind::Shapes)) {
          arguments.emplace_back("", arg.m_kind == ArgKind::Shapes ? "s1, s2" : (operands++ == 0 ? "s1" : "s2"));

          continue;
        }

        const std::string value = Studio::defaultArgument(spec, arg, center, size);

        if (value.empty()) {
          complete = complete && arg.m_optional;
        }
        else {
          arguments.emplace_back(arg.m_name, value);
        }
      }

      // A shape made of others (a convex polyhedron of planes) has no call of its own to start with.
      if (!complete) {
        continue;
      }

      const std::string text = "ebg 1\ns1 = sphere((0, 0, 0), 1)\ns2 = sphere((0.5, 0, 0), 1)\nobject " +
                               Language::callText(spec, arguments) + "\n";

      INFO(text);
      CHECK_NOTHROW(Language::parse<T>(text, "new.ebg", pool));
    }
  }
}
