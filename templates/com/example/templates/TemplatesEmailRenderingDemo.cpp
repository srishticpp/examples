// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti templates: render a subject, a text body, and an HTML body from one
// model.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/templates/MemoryTemplateLoader.hpp"
#include "com/srishticpp/templates/TemplateEngine.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::templates;

namespace com::example::templates {

/// Renders an email's subject, text body and HTML body from one model.
class TemplatesEmailRenderingDemo {
public:

   static void main(sunused const Array<String>& args) {
      SafePointer<MemoryTemplateLoader> loader =
         SafePointer<MemoryTemplateLoader>::create();

      // A subject is a one-line text template. Text templates use {% %}
      // directives and write values unescaped, because there is no markup to
      // break.
      loader->put("mail/welcome-subject.txt"_s,
                  "Welcome to Srishti, {{ user.name }}"_s);

      loader->put("mail/welcome.txt"_s,
                  "Hello {{ user.name }},\n"
                  "\n"
                  "Your account is ready. Verify it here:\n"
                  "{{ verificationUrl }}\n"
                  "\n"
                  "{% if user.trialDays %}"
                  "Your trial runs for {{ user.trialDays }} days.\n"
                  "{% else %}"
                  "Your subscription is active.\n"
                  "{% endif %}"
                  "\n"
                  "-- The Srishti team\n"_s);

      // The same data in HTML. The link is escaped for a URL-bearing
      // attribute and its scheme is checked; the name is escaped for element
      // text.
      loader->put("mail/welcome.html"_s,
                  "<html><body>\n"
                  "<p>Hello {{ user.name }},</p>\n"
                  "<p>Your account is ready.</p>\n"
                  "<p><a href=\"{{ verificationUrl }}\">Verify your account</a></p>\n"
                  "<!--#if user.trialDays-->\n"
                  "<p>Your trial runs for {{ user.trialDays }} days.</p>\n"
                  "<!--#else-->\n"
                  "<p>Your subscription is active.</p>\n"
                  "<!--#endif-->\n"
                  "</body></html>\n"_s);

      TemplateEngine engine = TemplateEngine::newBuilder()
                              .loader(loader)
                              .strictVariables(true)
                              .build();

      const TemplateModel model = welcomeModel();

      System::out.println("Subject: "_s.concat(
                             engine.render("mail/welcome-subject.txt"_s,
                                           model)));
      System::out.println("--- text/plain ---"_s);
      System::out.println(engine.render("mail/welcome.txt"_s, model));
      System::out.println("--- text/html ---"_s);
      System::out.println(engine.render("mail/welcome.html"_s, model));
   }

private:

   static TemplateModel welcomeModel() {
      TemplateModel user;

      user.set("name"_s, "Ada & Grace"_s)
      .set("trialDays"_s, 14_sl);

      TemplateModel model;

      model.set("user"_s, user)
      .set("verificationUrl"_s,
           "https://example.com/verify?token=a%20b&id=7"_s);
      return(model);
   }
};
} // namespace com::example::templates

SRISHTI_MAIN(com::example::templates::TemplatesEmailRenderingDemo)
