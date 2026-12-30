// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Window kinds and an MDI area.
#include "com/example/completeness/WindowsPane.hpp"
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

Rectangle WindowsPane::overOwner(const Window& owner, sdouble across, sdouble down, Size size) {
   const Rectangle around = owner.bounds();

   return(Rectangle(around.x() + (around.width() - size.width()) * across,
                    around.y() + (around.height() - size.height()) * down, size.width(), size.height()));
}

SafePointer<Component> WindowsPane::make(PlaygroundLog log) {
   SafePointer<MdiArea> area  = SafePointer<MdiArea>::create();
   SafePointer<sint>    count = SafePointer<sint>::create(0_si);

   auto onActivated = Function<void(SafePointer<MdiSubWindow>)>([log](SafePointer<MdiSubWindow> active) mutable {
         log.note(active ? "MDI: "_s + active->title() + " in front"_s : "MDI: no windows"_s);
      });

   area->setActivationListener(onActivated);
   const auto addDocument = Function<void()>([area, count]() mutable {
         ++count.get();
         const String title         = String::format("Document {}"_s, count.get());
         SafePointer<TextArea> text = SafePointer<TextArea>::create(title);

         (void)area->addWindow(title, SafePointer<Component>(text));
      });

   for (sint i = 0_si; i < 3_si; ++i) {
      Function<void()> add = addDocument;

      add.apply();
   }
   SafePointer<Row> kinds = SafePointer<Row>::create(8.0_sd);

   // Each kind of window, owned by this one: it stays above it and closes with it.
   kinds->addChild(SafePointer<Component>(PaneSupport::button("Tool window"_s, Function<void()>([kinds, log]() mutable {
         SafePointer<Label> caption = SafePointer<Label>::create("A tool window"_s);
         const Window owner         = PaneSupport::ownerOf(SafePointer<Component>(kinds));
         Window palette             = Window::builder().title("Palette"_s)
                                      .bounds(overOwner(owner, 0.95_sd, 0.3_sd, Size(220.0_sd, 120.0_sd)))
                                      .kind(WindowKind::TOOL).owner(owner)
                                      .content(PaneSupport::padded(SafePointer<Component>(caption)))
                                      .build();

         palette.show();
         log.note("Opened a tool window: slim title, not in the task bar"_s);
      }))));
   auto onDialogWindow = Function<void()>([kinds, log]() mutable {
         SafePointer<TextField> query = SafePointer<TextField>::create("search"_s);
         const Window owner           = PaneSupport::ownerOf(SafePointer<Component>(kinds));
         Window find = Window::builder().title("Find"_s)
                       .bounds(overOwner(owner, 0.5_sd, 0.4_sd, Size(320.0_sd, 120.0_sd)))
                       .kind(WindowKind::DIALOG).owner(owner)
                       .content(PaneSupport::padded(SafePointer<Component>(query)))
                       .build();

         find.show();
         log.note("Opened a dialog window: no minimize or maximize"_s);
      });

   kinds->addChild(SafePointer<Component>(PaneSupport::button("Dialog window"_s, onDialogWindow)));
   auto onPopUpWindow = Function<void()>([kinds, log]() mutable {
         SafePointer<Column> body = SafePointer<Column>::create(6.0_sd);

         body->addChild(SafePointer<Component>(SafePointer<Label>::create("A frameless pop-up"_s)));
         const Window owner = PaneSupport::ownerOf(SafePointer<Component>(kinds));
         Window popup       = Window::builder().title("Pop-up"_s)
                              .bounds(overOwner(owner, 0.5_sd, 0.6_sd, Size(240.0_sd, 120.0_sd)))
                              .kind(WindowKind::POPUP).owner(owner)
                              .content(PaneSupport::padded(SafePointer<Component>(body))).build();

         body->addChild(SafePointer<Component>(PaneSupport::button("Close"_s, Function<void()>([popup]() mutable {
            popup.close();
         }))));
         popup.show();
         log.note("Opened a pop-up window: no frame"_s);
      });

   kinds->addChild(SafePointer<Component>(PaneSupport::button("Pop-up window"_s, onPopUpWindow)));
   SafePointer<Row> arrange = SafePointer<Row>::create(8.0_sd);

   arrange->addChild(SafePointer<Component>(PaneSupport::button("New document"_s, addDocument)));
   arrange->addChild(SafePointer<Component>(PaneSupport::button("Cascade"_s, Function<void()>([area]() mutable {
         area->cascade();
      }))));
   arrange->addChild(SafePointer<Component>(PaneSupport::button("Tile"_s, Function<void()>([area]() mutable {
         area->tile();
      }))));
   SafePointer<Column> page = SafePointer<Column>::create(10.0_sd);

   // A little room under the tab strip, which the first row would otherwise touch.
   kinds->setLayoutParameters(kinds->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(kinds));
   page->addChild(SafePointer<Component>(arrange));
   page->addChild(PaneSupport::grown(SafePointer<Component>(area)));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
