// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a copy that says it happened.
//
// A CopyButton writes its text to the clipboard and then shows a green tick
// for a moment, so the reader knows without pasting somewhere to find out.
// One copies a fixed text; one reads a field at the press, so it copies what
// the field says by then and copies nothing -- no tick, no ACTION -- when the
// field is blank; one carries a label. The last has a confirmation of its own
// and a listener that reports the copy, which ACTION only announces when a
// copy was made.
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

/** @brief A copy that says it happened. */
class CopyButtonDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column> root = SafePointer<Column>::create(16.0_sd);

      root->setLayoutParameters(root->layoutParameters().withMargin(Insets(24.0_sd)));

      // A fixed text: what a schema or a snippet beside its source needs.
      SafePointer<CopyButton> snippet = SafePointer<CopyButton>::create(
         "SafePointer<CopyButton> copy = SafePointer<CopyButton>::create(text);"_s);

      snippet->setTooltip("Copy snippet"_s);
      snippet->setAccessibleName("Copy snippet"_s);
      root->addChild(row("Copy a fixed text"_s, snippet));

      // Text read at the press: the field's, whatever it says by then.
      SafePointer<TextField>  field   = SafePointer<TextField>::create("https://example.org/"_s);
      SafePointer<CopyButton> address = SafePointer<CopyButton>::create();

      address->setContentSupplier(Function<String()>([field]() mutable {
            const String text = field->text();

            return(text.isNull() ? String::EMPTY : text.trim());
         }));
      address->setTooltip("Copy address"_s);
      address->setAccessibleName("Copy address"_s);

      SafePointer<Row> live = row("Copy what the field says"_s, field);

      live->addChild(address);
      root->addChild(live);

      // A label beside the glyph, a longer tick, and a listener that reports
      // the copy -- ACTION fires only when something was copied.
      SafePointer<CopyButton> labelled = SafePointer<CopyButton>::create(
         "Copy link"_s, "https://example.org/docs"_s);
      SafePointer<Label> status = SafePointer<Label>::create("Nothing copied yet."_s);

      labelled->setConfirmation(Duration::ofSeconds(3_sl));
      labelled->addEventListener(
         EventType::ACTION, Function<void(SafePointer<Event>)>([status](SafePointer<Event>) mutable {
            status->setText("Link copied to the clipboard."_s);
         }));

      SafePointer<Row> reported = row("With a label"_s, labelled);

      reported->addChild(status);
      root->addChild(reported);

      Window window = Window::builder().title("Copy button"_s)
                      .bounds(Rectangle(120.0_sd, 120.0_sd, 640.0_sd, 260.0_sd))
                      .content(root).build();

      window.show();
   }

private:
   static SafePointer<Row> row(String caption, SafePointer<Component> control) {
      SafePointer<Row> line = SafePointer<Row>::create(12.0_sd);

      line->addChild(SafePointer<Label>::create(caption));
      line->addChild(control);
      return(line);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::CopyButtonDemo)
