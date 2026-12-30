// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti templates: a base layout, header and footer fragments, a content
// block, and user data that stays escaped.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/templates/MemoryTemplateLoader.hpp"
#include "com/srishticpp/templates/TemplateEngine.hpp"
#include "com/srishticpp/templates/TemplateSecurityException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::templates;

namespace com::example::templates {

/// Renders a page through a base layout with header and footer fragments.
class TemplatesLayoutRenderingDemo {
public:

   static void main(sunused const Array<String>& args) {
      SafePointer<MemoryTemplateLoader> loader =
         SafePointer<MemoryTemplateLoader>::create();

      loader->put("layouts/main.html"_s,
                  "<!DOCTYPE html>\n"
                  "<html>\n"
                  "<head><title>{{ title }}</title></head>\n"
                  "<body>\n"
                  "<!--#include \"/fragments/header.html\"-->\n"
                  "<!--#block content-->\n"
                  "<p>This page defined no content.</p>\n"
                  "<!--#endblock-->\n"
                  "<!--#include \"/fragments/footer.html\"-->\n"
                  "</body>\n"
                  "</html>\n"_s);

      loader->put("fragments/header.html"_s,
                  "<header><h1>{{ title }}</h1></header>"_s);
      loader->put("fragments/footer.html"_s,
                  "<footer>&copy; {{ year }} Srishti</footer>"_s);

      loader->put("pages/comment.html"_s,
                  // The leading slash means the loader root. Without it the target
                  // would resolve next to this page, as
                  // "pages/layouts/main.html".
                  "<!--#extends \"/layouts/main.html\"-->\n"
                  "<!--#block content-->\n"
                  "<article>\n"
                  "  <p class=\"author\" title=\"{{ comment.author }}\">"
                  "{{ comment.author }}</p>\n"
                  "  <p>{{ comment.body }}</p>\n"
                  "  <p><a href=\"{{ comment.link }}\">Permalink</a></p>\n"
                  "</article>\n"
                  "<!--#endblock-->\n"_s);

      TemplateEngine engine = TemplateEngine::newBuilder()
                              .loader(loader)
                              .build();

      System::out.println(engine.render("pages/comment.html"_s,
                                        commentModel()));

      // The same page with a hostile link. Nothing about the template
      // changes; the engine refuses the value.
      try {
         engine.render("pages/comment.html"_s, hostileModel());
      } catch (const TemplateSecurityException& failure) {
         System::out.println("--- refused ---"_s);
         System::out.println(failure.getMessage());
      }
   }

private:

   static TemplateModel commentModel() {
      TemplateModel comment;

      comment.set("author"_s, "Ada \"Countess\" Lovelace"_s)
      .set("body"_s, "Note: 3 < 5 && 5 > 3"_s)
      .set("link"_s, "/comments/42"_s);

      TemplateModel model;

      model.set("title"_s, "Comments"_s)
      .set("year"_s, 2026_sl)
      .set("comment"_s, comment);
      return(model);
   }

   static TemplateModel hostileModel() {
      TemplateModel comment;

      comment.set("author"_s, "attacker"_s)
      .set("body"_s, "<script>steal()</script>"_s)
      .set("link"_s, "javascript:steal()"_s);

      TemplateModel model;

      model.set("title"_s, "Comments"_s)
      .set("year"_s, 2026_sl)
      .set("comment"_s, comment);
      return(model);
   }
};
} // namespace com::example::templates

SRISHTI_MAIN(com::example::templates::TemplatesLayoutRenderingDemo)
