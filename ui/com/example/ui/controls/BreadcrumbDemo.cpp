// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: saying where the reader is by saying how they got there.
//
// A Breadcrumb is the trail of places behind the one the reader is looking at.
// The last segment is where they are; every segment before it is one press
// from being where they are again. The control never changes the trail itself
// on a press -- it says which segment was pressed, and what that means is the
// application's: here it walks back up a tree of licences.
//
// Drag the window narrower and the trail drops its middle for an ellipsis,
// keeping the two ends: where the reader is, and where the trail began.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/BreadcrumbParts.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Saying where the reader is by saying how they got there. */
class BreadcrumbDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Trails"_s);

      shell->setSubtitle("Where the reader is, said by how they got there"_s);

      BreadcrumbParts parts;

      parts.addToPath("Licences"_s);
      parts.setTrail(SafePointer<Breadcrumb>::create());
      parts.setHost(SafePointer<Column>::create(0.0_sd));
      parts.setSummary(note(String::EMPTY));
      parts.getHost()->setLayoutParameters(parts.getHost()->layoutParameters().withGrow(1.0_sd));

      // The trail says which segment was pressed; walking back up to it is
      // this application's answer to that.
      (void)parts.getTrail()->addEventListener(EventType::ACTION,
                                               Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            const sint chosen = parts.getTrail()->selectedIndex();

            if (chosen < 0_si) {
               return;
            }
            DynamicArray<String> kept;

            for (sint i = 0_si; i <= chosen; ++i) {
               kept.add(parts.getPath()[i]);
            }
            parts.setPath(kept);
            reload(parts);
         }));

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(note("Press a place in the list twice to go into it, and a "
                          "place in the trail to come back out."_s));
      body->addChild(SafePointer<Component>(parts.getTrail()));
      body->addChild(SafePointer<Component>(parts.getHost()));
      body->addChild(SafePointer<Component>(parts.getSummary()));
      reload(parts);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Narrow the window: the trail drops its middle and "
                           "keeps both ends"_s);
      shell->setCentredBounds(820.0_sd, 600.0_sd);
      shell->open();
   }

private:
   /** @brief What lies inside @p path, which is nothing at the leaves. */
   static Array<String> childrenOf(const DynamicArray<String>& path) {
      if (path.size() == 1_si) {
         return(Array<String>::of("2026"_s, "2025"_s, "2024"_s));
      }
      if (path.size() == 2_si) {
         return(Array<String>::of("January"_s, "February"_s, "March"_s,
                                  "April"_s, "May"_s, "June"_s,
                                  "July"_s, "August"_s));
      }
      if (path.size() == 3_si) {
         return(Array<String>::of("SRI-4417"_s, "SRI-4418"_s, "SRI-4501"_s,
                                  "SRI-4502"_s));
      }
      return(Array<String>());
   }

   static Array<String> pathOf(const DynamicArray<String>& values) {
      DynamicArray<String> result(values.size());

      for (sint i = 0_si; i < values.size(); ++i) {
         result.add(values[i]);
      }
      return(result.releaseAsArray());
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief Shows whatever the current path holds, or says it holds nothing. */
   static void reload(BreadcrumbParts parts) {
      const Array<String> inside = childrenOf(parts.getPath());

      parts.getTrail()->setPath(pathOf(parts.getPath()));
      parts.getHost()->clearChildren();
      if (inside.length() == 0_si) {
         SafePointer<EmptyState> empty = SafePointer<EmptyState>::create(
            "Nothing inside "_s + parts.getPath()[parts.getPath().size() - 1_si],
            "A licence is the end of the trail. Press a place above to go back up."_s);

         empty->setLayoutParameters(empty->layoutParameters().withGrow(1.0_sd));
         parts.getHost()->addChild(SafePointer<Component>(empty));
         parts.getSummary()->setText("At a licence, three places deep"_s);
         return;
      }
      parts.setChildren(SafePointer<ListView<String> >::create(
                           SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(inside))));
      parts.getChildren()->setLayoutParameters(
         parts.getChildren()->layoutParameters().withGrow(1.0_sd));
      // A double press goes in, which is what a list of places has always meant.
      auto onOpen = Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            const Optional<String> chosen = parts.getChildren()->selectedItem();

            if (chosen.isPresent()) {
               parts.addToPath(chosen.get());
               reload(parts);
            }
         });

      (void)parts.getChildren()->addEventListener(EventType::ACTION, onOpen);
      parts.getHost()->addChild(SafePointer<Component>(parts.getChildren()));
      parts.getSummary()->setText(String::format(
                                     "{} inside {}"_s,
                                     inside.length(), parts.getPath()[parts.getPath().size() - 1_si]));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::BreadcrumbDemo)
