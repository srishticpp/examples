// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/AtLeast.hpp"

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

struct AtLeast::Data {
   SafePointer<Component> dContent;
   sdouble                dMinimum = 0.0_sd;
};

SafePointer<Component> AtLeast::of(SafePointer<Component> content, sdouble minimumHeight) {
   content.requireNonNull("content");
   SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create();

   scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   SafePointer<AtLeast> held = SafePointer<AtLeast>::create(content, minimumHeight);

   held->addChild(content);   // once a handle holds it: a container takes children only then
   scroll->setContent(SafePointer<Component>(held));
   scroll->setLayoutParameters(scroll->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(SafePointer<Component>(scroll));
}

AtLeast::AtLeast(SafePointer<Component> content, sdouble minimumHeight) : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dMinimum = minimumHeight;
}

AtLeast::~AtLeast() = default;

Size AtLeast::onMeasure(Constraints constraints) {
   const sdouble width = constraints.hasBoundedWidth() ? constraints.maximumWidth() : 0.0_sd;

   (void)mData->dContent->measure(Constraints::tight(Size(width, mData->dMinimum)));
   return(constraints.constrain(Size(width, mData->dMinimum)));
}

void AtLeast::onArrange(Rectangle localBounds) {
   (void)mData->dContent->measure(Constraints::tight(Size(localBounds.width(), localBounds.height())));
   mData->dContent->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}
} // namespace com::example::modelview
