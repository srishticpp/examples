// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A page that messages the application.
#include "com/example/completeness/BrowserPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::completeness {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::state;

SafePointer<Component> BrowserPane::make(PlaygroundLog log) {
   SafePointer<BrowserView> view  = SafePointer<BrowserView>::create();
   SafePointer<Label>       heard = SafePointer<Label>::create("Messages from the page appear here"_s);

   view->setPrivate(true);   // nothing this page leaves is kept
   view->setMessageHandler(Array<String>::of("null"_s), Function<void(String, String)>(
                              [heard, log](String origin, String message) mutable {
         heard->setText("Page said: "_s + message);
         log.note(String::format("Browser: \"{}\" from {}"_s, message, origin));
      }));
   view->loadHtml("<html><body style='font-family:sans-serif'><h3>A page that talks to the application</h3>"
                  "<button onclick=\"window.srishti.postMessage('clicked at '+new Date().toLocaleTimeString())\">"
                  "Tell the application</button><p id='got'>Nothing from the application yet.</p>"
                  "<script>window.srishti.addEventListener('message',function(e){"
                  "document.getElementById('got').textContent='The application said: '+e.data;"
                  "window.srishti.postMessage('got: '+e.data);});</script>"
                  "</body></html>"_s);
   SafePointer<Row>  controls = SafePointer<Row>::create(8.0_sd);
   SafePointer<sint> sent     = SafePointer<sint>::create(0_si);

   auto onSend = Function<void()>([view, sent, log]() mutable {
         ++sent.get();
         const sbool taken = view->postMessage(String::format("hello number {}"_s, sent.get()));

         log.note(taken ? "Browser: sent"_s : "Browser: this engine carries no messages yet"_s);
      });

   controls->addChild(SafePointer<Component>(PaneSupport::button("Send to the page"_s, onSend)));
   auto onClearCookies = Function<void()>([view, log]() mutable {
         log.note(view->clearCookies() ? "Browser: cookies cleared"_s : "Browser: no engine to ask"_s);
      });

   controls->addChild(SafePointer<Component>(PaneSupport::button("Clear cookies"_s, onClearCookies)));
   controls->addChild(PaneSupport::grown(SafePointer<Component>(heard)));
   SafePointer<Column> page = SafePointer<Column>::create(8.0_sd);

   // A little room under the tab strip, which the first row would otherwise touch.
   controls->setLayoutParameters(controls->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(controls));
   page->addChild(PaneSupport::grown(SafePointer<Component>(view)));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
