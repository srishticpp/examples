// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti JSON: build a JSON document programmatically and stringify it.
//
// Where ParseDemo reads existing JSON, this demo is the assembly line: start
// with empty `Json::object()` / `Json::array()` containers, snap typed values
// into them with `put(...)` / `add(...)`, then `Json::stringify(...)` to emit
// compact, deterministic text (or `stringifyPretty` for an indented view).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonArray.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::json;
// lang namespace brings String, System and the `_si` integer literal suffix.
using namespace com::srishticpp::lang;

namespace com::example::json {

class BuildDemo {
public:
   static void main(sunused const Array<String>& args) {
      // An array of language tags, built one element at a time.
      JsonArray languages = Json::array();

      languages.add("C++"_s).add("Ada"_s);

      // A nested object describing a person; values carry their own JSON kind.
      JsonObject person = Json::object();
      person.put("name"_s, "Ada"_s)
      .put("year"_s, 1815_si)
      .put("active"_s, true)
      .put("languages"_s, languages);

      System::out.println("compact = "_s + Json::stringify(person));
      System::out.println("pretty  ="_s);
      System::out.println(Json::stringifyPretty(person));
   }
};
} // namespace com::example::json

SRISHTI_MAIN(com::example::json::BuildDemo)
