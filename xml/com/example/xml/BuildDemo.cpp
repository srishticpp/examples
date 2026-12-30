// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti XML: build an XmlDocument/XmlElement tree by hand and serialize it.
//
// Where ParseDemo reads existing XML, this demo is the assembly line for the
// angle-bracket world: create an XmlElement, snap attributes on with
// setAttribute(...), nest child elements with addElement(...), then ask the
// tree to render itself via toXml() / Xml::stringifyPretty(...). Think of it as
// stacking labelled boxes inside boxes, then printing the shipping manifest.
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
 * @brief Builds an XmlElement tree by hand and serializes it compact and indented.
 */
class BuildDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A <title> leaf carrying text content.
      XmlElement title("title"_s);

      title.setText("The Srishti Way"_s);

      // A <book> element with an attribute and the nested <title> child.
      XmlElement book("book"_s);
      book.setAttribute("id"_s, "b1"_s);
      book.addElement(title);

      // Wrap the root element in a document so it can be serialized as a whole.
      XmlDocument doc(book);

      System::out.println("compact = "_s + book.toXml());
      System::out.println("pretty  ="_s);
      System::out.println(Xml::stringifyPretty(doc));
   }
};
} // namespace com::example::xml

SRISHTI_MAIN(com::example::xml::BuildDemo)
