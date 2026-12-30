// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/PanelParts.hpp"

#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/LayoutParameters.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui::layout;
using Alignment = com::srishticpp::ui::layout::LayoutParameters::Alignment;

SafePointer<Label> PanelParts::heading(const String& text) {
   SafePointer<Label> label = SafePointer<Label>::create(text);

   label->setHeading(true);
   return(label);
}

SafePointer<Label> PanelParts::note(const String& text) {
   SafePointer<Label> label = SafePointer<Label>::create(text);

   label->setSecondary(true);
   return(label);
}

SafePointer<Component> PanelParts::lines(const Array<String>& lines) {
   SafePointer<Column> column = SafePointer<Column>::create(2.0_sd);

   for (sint i = 0_si; i < lines.length(); ++i) {
      column->addChild(SafePointer<Component>(note(lines[i])));
   }
   return(SafePointer<Component>(column));
}

SafePointer<Component> PanelParts::natural(SafePointer<Component> component) {
   component->setLayoutParameters(component->layoutParameters().withAlignment(Alignment::START, Alignment::START));
   return(component);
}

SafePointer<Component> PanelParts::captioned(SafePointer<Component> component, const String& caption) {
   return(captioned(component, note(caption)));
}

SafePointer<Component> PanelParts::captioned(SafePointer<Component> component, SafePointer<Label> under) {
   SafePointer<Column> pair = SafePointer<Column>::create(6.0_sd);

   component->setLayoutParameters(component->layoutParameters().withAlignment(Alignment::CENTER, Alignment::START));
   under->setLayoutParameters(under->layoutParameters().withAlignment(Alignment::CENTER, Alignment::START));
   pair->addChild(component);
   pair->addChild(SafePointer<Component>(under));
   return(SafePointer<Component>(pair));
}
} // namespace com::example::iconplayground
