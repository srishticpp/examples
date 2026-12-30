// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti JSON: parse a document, read a field, and pretty-print it.
//
// Think of the `json` module as a librarian for structured text: hand it a
// string of JSON and it hands back a navigable document (`JsonElement`) whose
// objects, arrays, and values you can read by name -- then re-shelve it neatly
// formatted on request.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;

namespace com::example::json {

class ParseDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String text(R"({"name":"Ada","year":1815})");

      JsonElement  parsed = Json::parse(text);
      const String name   = parsed.asObject().getString("name"_s);

      System::out.println("name = "_s + name);
      System::out.println(Json::pretty(text));
   }
};
} // namespace com::example::json

SRISHTI_MAIN(com::example::json::ParseDemo)
