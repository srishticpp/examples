// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Validate: check untrusted structured text before deeper processing.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/validate/JsonValidator.hpp"
#include "com/srishticpp/validate/PathValidator.hpp"
#include "com/srishticpp/validate/XmlValidator.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::validate;

namespace com::example::validate::structured {

/**
 * @brief Checks JSON, XML and path syntax before the text is processed further.
 */
class StructuredDataValidationDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String path = "assets/images/logo.png"_s;
      const String json = "{\"enabled\":true}"_s;
      const String xml  = "<settings><enabled>true</enabled></settings>"_s;

      if (PathValidator::isSafePath(path)) {
         System::out.println("Traversal-free relative path: "_s + path);
      }
      if (JsonValidator::isValidJsonObject(json)) {
         System::out.println("Valid JSON object: "_s + json);
      }
      if (XmlValidator::isValidXml(xml)) {
         System::out.println("Valid secure-subset XML: "_s + xml);
      }
   }
};
} // namespace com::example::validate::structured

SRISHTI_MAIN(com::example::validate::structured::StructuredDataValidationDemo)
