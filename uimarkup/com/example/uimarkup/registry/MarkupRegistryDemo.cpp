// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: what markup knows about a component, read from its reflection.
//
// MarkupRegistry reads each component's SR_CLASS and SA_Ui* annotations once and answers a UiComponentType: its
// tag, its namespace, and its attributes in the order they are applied. AttributeApplier then converts every
// attribute of an element before it calls a single setter. Framework controls and the application's own go through
// the same path; this program registers Rating and applies attributes to both controls.
//
// Components live on the UI thread, so the work runs on the headless backend, which opens no window.
#include "com/example/uimarkup/registry/Rating.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/AttributeApplier.hpp"
#include "com/srishticpp/ui/markup/MarkupNamespaces.hpp"
#include "com/srishticpp/ui/markup/MarkupRegistry.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::markup;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::layout::Column;

namespace com::example::uimarkup::registry {

class MarkupRegistryDemo {
public:
   static void main(sunused const Array<String>& args) {
      const UiComponentType rating = MarkupRegistry::registerComponent<Rating>();
      // find() answers any tag -- a component or a window -- as a UiTagType; asComponent() reads a component's.
      const UiComponentType label = MarkupRegistry::find(MarkupNamespaces::FRAMEWORK, "Label"_s).get().asComponent();

      System::out.formatln("<{}> is in {}"_s, label.localName(), label.namespaceUri());
      System::out.formatln("<{}> is in {}"_s, rating.localName(), rating.namespaceUri());
      System::out.print("Rating's attributes, in the order they are applied:"_s);
      for (const UiAttribute& attribute : rating.attributes()) {
         System::out.print(" "_s + attribute.name());
      }
      System::out.println();

      UiTest::run(Function<SafePointer<Component>()>([]() {
            return(SafePointer<Component>(SafePointer<Column>::create()));
         }), Function<void(UiRobot)>([&](UiRobot) {
            SafePointer<Component> heading = label.create();

            AttributeApplier::apply(heading.get(), label, Array<Pair<String, String> >::of(
                                       Pair<String, String>("text"_s, "Reviews"_s),
                                       Pair<String, String>("heading"_s, "true"_s)));
            System::out.formatln("Label: text=\"{}\" heading={}"_s, Class::cast<Label>(heading)->text(),
                                 Class::cast<Label>(heading)->isHeading());

            // Written stars first, applied maximum first: 8 stars are valid once the maximum is 10.
            SafePointer<Rating> stars = Class::cast<Rating>(rating.create());

            AttributeApplier::apply(stars.get(), rating, Array<Pair<String, String> >::of(
                                       Pair<String, String>("stars"_s, "8"_s),
                                       Pair<String, String>("maximum"_s, "10"_s)));
            System::out.formatln("Rating: stars={} maximum={}"_s, stars->stars(), stars->maximum());

            // Every attribute is converted before any setter runs, so a bad value changes nothing.
            try {
               AttributeApplier::apply(stars.get(), rating, Array<Pair<String, String> >::of(
                                          Pair<String, String>("maximum"_s, "3"_s),
                                          Pair<String, String>("stars"_s, "many"_s)));
            } catch (const IllegalArgumentException& refused) {
               System::out.formatln("Refused: {}"_s, refused.getMessage());
            }
            System::out.formatln("Unchanged: stars={} maximum={}"_s, stars->stars(), stars->maximum());
         }));
   }
};
} // namespace com::example::uimarkup::registry

SRISHTI_MAIN(com::example::uimarkup::registry::MarkupRegistryDemo)
