// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The helpers every pane of the playground shares.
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

Function<void(SafePointer<Event>)> PaneSupport::onEvent(Function<void()> action) {
   return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
         action.apply();
      }));
}

SafePointer<Button> PaneSupport::button(const String& text, Function<void()> action) {
   SafePointer<Button> made = SafePointer<Button>::create(text);

   (void)made->addEventListener(EventType::ACTION, onEvent(action));
   return(made);
}

SafePointer<Component> PaneSupport::grown(SafePointer<Component> component) {
   component->setLayoutParameters(component->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(component);
}

SafePointer<Component> PaneSupport::padded(SafePointer<Component> component) {
   SafePointer<Column> holder = SafePointer<Column>::create();

   component->setLayoutParameters(component->layoutParameters().withMargin(Insets(12.0_sd)));
   holder->addChild(component);
   return(SafePointer<Component>(holder));
}

/** project: src (main.cpp, util.cpp, ui (window.cpp)), docs (guide, api), README. */
SafePointer<DefaultTreeModel<String> > PaneSupport::project() {
   SafePointer<DefaultTreeModel<String> > model = SafePointer<DefaultTreeModel<String> >::create("project"_s);

   model->add("project"_s, "src"_s);
   model->add("project"_s, "docs"_s);
   model->add("project"_s, "README"_s);
   model->add("src"_s, "main.cpp"_s);
   model->add("src"_s, "util.cpp"_s);
   model->add("src"_s, "ui"_s);
   model->add("ui"_s, "window.cpp"_s);
   model->add("docs"_s, "guide"_s);
   model->add("docs"_s, "api"_s);
   return(model);
}

Window PaneSupport::ownerOf(const SafePointer<Component>& inside) {
   return(Application::windowContaining(inside));
}
} // namespace com::example::completeness
