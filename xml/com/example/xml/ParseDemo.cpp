// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti XML: parse a document, read its structure, and pretty-print it.
//
// The `xml` module mirrors the JSON module's shape: a static `Xml` facade over
// an `XmlDocument` / `XmlElement` tree. Think of it as the same librarian, but
// for angle-bracket documents -- parse the text into a navigable tree, ask the
// root element for its name/attributes/text, then re-shelve it indented.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/xml/Xml.hpp"
#include "com/srishticpp/xml/XmlDocument.hpp"
#include "com/srishticpp/xml/XmlElement.hpp"

using namespace com::srishticpp::xml;
// lang namespace: String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::xml {

/**
 * @brief Parses an XML document, reads its root element, and pretty-prints it.
 */
class ParseDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String text(R"(<greeting lang="en">Hello, Srishti!</greeting>)");

      XmlDocument doc  = Xml::parse(text);
      XmlElement  root = doc.getRootElement();

      System::out.println("element   = "_s + root.getName());
      System::out.println("lang attr = "_s + root.getAttribute("lang"_s));
      System::out.println("text      = "_s + root.getText());

      // Re-serialize with indentation.
      System::out.println(Xml::pretty(text));
   }
};
} // namespace com::example::xml

SRISHTI_MAIN(com::example::xml::ParseDemo)
