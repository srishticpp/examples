// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: skeleton placeholders standing in for a profile while it "loads", then giving way to it.
//
// An avatar-sized disc and three lines of text shimmer for two seconds, the time a slow request might take, and
// are then replaced by the content they stood for, which was already laid out at their size so nothing moves.
// Press Reload to see it again.
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Skeleton placeholders standing in for a profile while it "loads", then giving way to it. */
class SkeletonLoaderDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Row>            profile = SafePointer<Row>::create(14.0_sd);
      SafePointer<SkeletonLoader> picture = SafePointer<SkeletonLoader>::create(
         SafePointer<Component>(SafePointer<Avatar>::create("Ada Lovelace"_s)));
      SafePointer<Column>         about   = SafePointer<Column>::create(6.0_sd);
      SafePointer<SkeletonLoader> text    = SafePointer<SkeletonLoader>::create(SafePointer<Component>(about));
      SafePointer<Button>         reload  = SafePointer<Button>::create("Reload"_s);
      SafePointer<Column>         content = SafePointer<Column>::create(16.0_sd);

      picture->setShape(SkeletonLoader::Shape::CIRCLE);
      about->addChild(SafePointer<Label>::create("Ada Lovelace"_s));
      about->addChild(SafePointer<Label>::create("Mathematician and writer"_s));
      about->addChild(SafePointer<Label>::create("London, 1815 to 1852"_s));
      text->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      profile->addChild(picture);
      profile->addChild(text);

      // The "request": two seconds, then the placeholders give way.
      Function<void()> load([picture, text]() mutable {
                            picture->setLoading(true);
                            text->setLoading(true);
                            EventQueue::current().invokeLater(Function<void()>([picture, text]() mutable {
                                                                               picture->setLoading(false);
                                                                               text->setLoading(false);
               }), Duration::ofSeconds(2_sl));
            });

      load.apply();
      reload->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [load](SafePointer<Event>) mutable {
            load.apply();
         }));
      SafePointer<Row> bar = SafePointer<Row>::create(0.0_sd);

      bar->addChild(reload);
      content->addChild(profile);
      content->addChild(bar);
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(20.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Loading"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 420.0_sd, 220.0_sd))
      .content(page).build().show();
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::SkeletonLoaderDemo)
