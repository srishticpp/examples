// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti templates: render an HTML page, with escaping decided by context.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/templates/MemoryTemplateLoader.hpp"
#include "com/srishticpp/templates/TemplateEngine.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::templates;

namespace com::example::templates {

/// Renders an HTML page whose interpolations are escaped for their context.
class TemplatesHtmlPageDemo {
public:

   static void main(sunused const Array<String>& args) {
      // A raw template opens in a browser with no directive text visible,
      // because every directive is an HTML comment.
      const String page = "<!DOCTYPE html>\n"
                          "<html>\n"
                          "<head>\n"
                          "    <title>{{ title }}</title>\n"
                          "</head>\n"
                          "<body>\n"
                          "    <h1>Hello, {{ user.name }}</h1>\n"
                          "    <!--#if user.authenticated-->\n"
                          "    <p>Welcome back.</p>\n"
                          "    <!--#else-->\n"
                          "    <a href=\"{{ loginUrl }}\">Sign in</a>\n"
                          "    <!--#endif-->\n"
                          "    <ul>\n"
                          "    <!--#for item in items-->\n"
                          "        <li>{{ item.name }} &mdash; {{ item.price | currency(\"USD\") }}</li>\n"
                          "    <!--#else-->\n"
                          "        <li>No items found.</li>\n"
                          "    <!--#endfor-->\n"
                          "    </ul>\n"
                          "</body>\n"
                          "</html>\n"_s;

      SafePointer<MemoryTemplateLoader> loader =
         SafePointer<MemoryTemplateLoader>::create();

      loader->put("dashboard.html"_s, page);

      TemplateEngine engine = TemplateEngine::newBuilder()
                              .loader(loader)
                              .locale(Locale("en"_s))
                              .build();

      System::out.println("--- signed in, with items ---"_s);
      System::out.println(engine.render("dashboard.html"_s,
                                        signedInModel()));

      System::out.println("--- signed out, no items ---"_s);
      System::out.println(engine.render("dashboard.html"_s,
                                        signedOutModel()));
   }

private:

   static TemplateModel signedInModel() {
      TemplateModel user;

      // The name carries markup. It is escaped for the element text it lands
      // in without the template author doing anything.
      user.set("name"_s, "Ada <Lovelace> & Co."_s)
      .set("authenticated"_s, true);

      Array<TemplateValue> items = Array<TemplateValue>::of(TemplateValue::ofModel(item("Widget"_s, 42_sl)),
                                                            TemplateValue::ofModel(item("Gadget \"Pro\""_s, 1299_sl)));

      TemplateModel model;

      model.set("title"_s, "Dashboard"_s)
      .set("user"_s, user)
      .set("items"_s, items)
      .set("loginUrl"_s, "/login"_s);
      return(model);
   }

   static TemplateModel signedOutModel() {
      TemplateModel user;

      user.set("name"_s, "guest"_s)
      .set("authenticated"_s, false);

      TemplateModel model;

      model.set("title"_s, "Dashboard"_s)
      .set("user"_s, user)
      .set("items"_s, Array<TemplateValue>())
      .set("loginUrl"_s, "/login"_s);
      return(model);
   }

   static TemplateModel item(const String& name, slong price) {
      TemplateModel entry;

      entry.set("name"_s, name).set("price"_s, price);
      return(entry);
   }
};
} // namespace com::example::templates

SRISHTI_MAIN(com::example::templates::TemplatesHtmlPageDemo)
