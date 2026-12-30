// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A traffic light run by a state machine.
#include "com/example/completeness/StatePane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/time/Duration.hpp"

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

SafePointer<Component> StatePane::make(PlaygroundLog log) {
   SafePointer<Label>       light = SafePointer<Label>::create("Stopped"_s);
   SafePointer<ProgressBar> walk  = SafePointer<ProgressBar>::create(0.0_sd, 1.0_sd, 0.0_sd);
   StateMachine             lights;

   light->setHeading(true);
   lights.addState("off"_s);
   lights.addState("running"_s);
   lights.addState("red"_s, "running"_s);
   lights.addState("green"_s, "running"_s);
   lights.addState("amber"_s, "running"_s);
   lights.addTransition("off"_s, "start"_s, "running"_s);
   lights.addTransition("running"_s, "stop"_s, "off"_s);   // from any colour, through their parent
   lights.addTransition("red"_s, "next"_s, "green"_s);
   lights.addTransition("green"_s, "next"_s, "amber"_s);
   lights.addTransition("amber"_s, "next"_s, "red"_s);
   for (const String& colour : Array<String>::of("red"_s, "green"_s, "amber"_s)) {
      StateMachine machine = lights;

      lights.onEntry(colour, Function<void()>([light, colour, machine]() mutable {
            light->setText(colour.toUpperCase());
            machine.postDelayed("next"_s, Duration::ofMillis(colour.equals("amber"_s) ? 800_sl : 1600_sl));
         }));
   }
   lights.onEntry("off"_s, Function<void()>([light]() mutable {
         light->setText("Stopped"_s);
      }));
   // While green the walk sign pulses: started on entry, stopped on the way out.
   lights.animateWhileIn("green"_s, Animation::ofDouble(0.0_sd, 1.0_sd, Duration::ofMillis(800_sl),
                                                        Function<void(sdouble)>([walk](sdouble value) mutable {
         walk->setValue(value);
      })).setRepeatCount(-1_si).setAlternating(true));
   lights.setStateChangeListener(Function<void(String, String)>([log](String from, String to) mutable {
         log.note(String::format("State: {} -> {}"_s, from.isEmpty() ? "start"_s : from, to));
      }));
   lights.start();

   SafePointer<Row> controls = SafePointer<Row>::create(8.0_sd);

   controls->addChild(SafePointer<Component>(PaneSupport::button("Start"_s, Function<void()>([lights]() mutable {
         (void)lights.post("start"_s);
      }))));
   controls->addChild(SafePointer<Component>(PaneSupport::button("Stop"_s, Function<void()>([lights]() mutable {
         (void)lights.post("stop"_s);
      }))));
   SafePointer<Column> page = SafePointer<Column>::create(16.0_sd);

   // A little room under the tab strip, which the first row would otherwise touch.
   controls->setLayoutParameters(controls->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(controls));
   page->addChild(SafePointer<Component>(light));
   page->addChild(SafePointer<Component>(walk));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
