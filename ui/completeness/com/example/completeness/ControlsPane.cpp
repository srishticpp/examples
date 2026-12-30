// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The small controls, context help, and drawing exported as SVG.
#include "com/example/completeness/ControlsPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/SimpleDateFormat.hpp"
#include "com/srishticpp/ui/svg/SvgCanvas.hpp"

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
using com::srishticpp::io::File;
using com::srishticpp::io::Files;
using com::srishticpp::ui::svg::SvgCanvas;

void ControlsPane::tick(WeakPointer<LcdNumber> clock) {
   SafePointer<LcdNumber> held = clock.lock();

   if (!held) {
      return;
   }
   held->display(SimpleDateFormat("HH:mm:ss"_s).format(Date()));
   EventQueue::current().invokeLater(Function<void()>([clock]() mutable {
         tick(clock);
      }), Duration::ofMillis(500_sl));
}

SafePointer<Component> ControlsPane::make(PlaygroundLog log, SafePointer<Component> exported) {
   SafePointer<GroupBox>  proxy   = SafePointer<GroupBox>::create("Use a proxy"_s);
   SafePointer<TextField> address = SafePointer<TextField>::create("proxy.example:8080"_s);
   SafePointer<CheckBox>  local   = SafePointer<CheckBox>::create("Not for local addresses"_s);

   proxy->setCheckable(true);
   proxy->content()->addChild(SafePointer<Component>(address));
   proxy->content()->addChild(SafePointer<Component>(local));
   proxy->setHelpText("Sends every request through the server named here. Unchecked, requests go direct."_s);
   proxy->setChangeListener(Function<void(sbool)>([log](sbool on) mutable {
         log.note(on ? "Proxy on: its fields are enabled"_s : "Proxy off: its fields are disabled"_s);
      }));
   SafePointer<GroupBox> margins = SafePointer<GroupBox>::create("Margins"_s);

   margins->content()->addChild(SafePointer<Component>(SafePointer<TextField>::create("2 cm"_s)));

   SafePointer<Hyperlink> help = SafePointer<Hyperlink>::create("Learn more about proxies"_s,
                                                                "https://example.com/proxies"_s);
   SafePointer<Hyperlink> forgot = SafePointer<Hyperlink>::create("Forgot your password?"_s);

   auto onForgot = Function<void(SafePointer<Event>)>([log](SafePointer<Event> e) mutable {
         e->consume(); // the application's own action: nothing is opened
         log.note("Hyperlink: the application handled it"_s);
      });

   (void)forgot->addEventListener(EventType::ACTION, onForgot);
   SafePointer<CommandLinkButton> save = SafePointer<CommandLinkButton>::create(
      "Save the changes"_s, "Keep what you typed and close the file."_s);
   SafePointer<CommandLinkButton> discard = SafePointer<CommandLinkButton>::create(
      "Discard them"_s, "Close the file as it was when it was last saved. What you typed is lost."_s);

   (void)save->addEventListener(EventType::ACTION, PaneSupport::onEvent(Function<void()>([log]() mutable {
         log.note("Command link: save"_s);
      })));
   (void)discard->addEventListener(EventType::ACTION, PaneSupport::onEvent(Function<void()>([log]() mutable {
         log.note("Command link: discard"_s);
      })));
   save->setHelpText("Writes the document and closes it."_s);

   SafePointer<LcdNumber> clock = SafePointer<LcdNumber>::create(8_si);
   SafePointer<LcdNumber> hex   = SafePointer<LcdNumber>::create(4_si);

   clock->setHelpText("The time now, in seven-segment digits."_s);
   tick(WeakPointer<LcdNumber>(clock));
   hex->setMode(LcdNumber::Mode::HEXADECIMAL);
   hex->display(48879_sl);   // BEEF

   SafePointer<Row> tools = SafePointer<Row>::create(8.0_sd);

   auto onWhatsThis = Function<void()>([tools, log]() mutable {
         ContextHelp::enter(PaneSupport::ownerOf(SafePointer<Component>(tools)));
         log.note("Context help: press any control to read about it, Escape to stop"_s);
      });

   tools->addChild(SafePointer<Component>(PaneSupport::button("What's this?"_s, onWhatsThis)));
   auto onExport = Function<void()>([exported, log]() mutable {
         const Rectangle place = exported->bounds();

         if (place.width() <= 0.0_sd || place.height() <= 0.0_sd) {
            log.note("Open the Charts tab once first, so it has a size"_s);
            return;
         }
         // Recorded once, replayed onto the SVG canvas: what a picture is for.
         PictureRecorder recorder;
         // A tab view hides the page of a tab that is not in front, and a hidden component paints nothing -- which
         // from this tab is always the charts' page. What the page holds is painted in its place.
         Container *page = Class::tryCast<Container>(exported.getPointer());

         if (exported->isVisible() || page == null) {
            exported->paint(recorder);
         } else {
            for (sint i = 0_si; i < page->childCount(); ++i) {
               page->childAt(i)->paint(recorder);
            }
         }
         const Picture picture = recorder.finish();
         SvgCanvas svg(Size(place.width(), place.height()));

         picture.replay(svg);
         // A new file for every export, so none replaces another.
         const File written = Files::createTempFile("srishti-charts-"_s, ".svg"_s);

         Files::writeString(written, svg.toSvg());
         log.note(String::format("Wrote {} drawing operations to {}"_s, picture.commandCount(),
                                 written.getAbsolutePath()));
      });

   tools->addChild(SafePointer<Component>(PaneSupport::button("Export the charts as SVG"_s, onExport)));

   SafePointer<Column> left = SafePointer<Column>::create(12.0_sd);

   left->addChild(SafePointer<Component>(proxy));
   left->addChild(SafePointer<Component>(margins));
   left->addChild(SafePointer<Component>(help));
   left->addChild(SafePointer<Component>(forgot));
   SafePointer<Column> right = SafePointer<Column>::create(12.0_sd);

   right->addChild(SafePointer<Component>(save));
   right->addChild(SafePointer<Component>(discard));
   right->addChild(SafePointer<Component>(clock));
   right->addChild(SafePointer<Component>(hex));
   SafePointer<Row> both = SafePointer<Row>::create(24.0_sd);

   both->addChild(PaneSupport::grown(SafePointer<Component>(left)));
   both->addChild(PaneSupport::grown(SafePointer<Component>(right)));
   SafePointer<Column> page = SafePointer<Column>::create(16.0_sd);

   // A little room under the tab strip, which the first row would otherwise touch.
   tools->setLayoutParameters(tools->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(tools));
   page->addChild(SafePointer<Component>(both));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
