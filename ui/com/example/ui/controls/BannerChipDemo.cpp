// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: what is still the case, and what is being filtered by.
//
// A Banner says what is still true -- a licence about to expire, servers that
// cannot be reached -- and stays on the page until the application takes it
// away or the reader dismisses it. It carries the actions that would make its
// message stop being true.
//
// A Chip is the token a filter is made of. It toggles like the toggle it is,
// and one the reader added carries a mark that takes it off -- which is a
// different gesture from turning it off, and reports itself differently.
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/BannerChipParts.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief What is still the case, and what is being filtered by. */
class BannerChipDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Banners and chips"_s);

      shell->setSubtitle("What is still the case, and what is being filtered by"_s);

      BannerChipParts parts;

      parts.setChipRow(SafePointer<Row>::create(8.0_sd));
      parts.setAdd(SafePointer<SearchField>::create());
      parts.setSummary(note(String::EMPTY));
      parts.getAdd()->setPlaceholder("Add a filter, then press Enter"_s);

      // A banner carries the thing that would make its message stop being
      // true, and the mark that says the reader has read it.
      parts.setNotice(SafePointer<Banner>::create(
                         "This licence expires in 3 days"_s, MessageType::WARNING));
      parts.getNotice()->setDismissible(true);

      SafePointer<Button> renew = SafePointer<Button>::create("Renew now"_s);

      (void)renew->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            parts.getNotice()->setMessage("Licence renewed until 2027-08-22"_s);
            parts.getNotice()->setKind(MessageType::SUCCESS);
            parts.getNotice()->clearActions();
         }));
      parts.getNotice()->addAction(SafePointer<Component>(renew));

      (void)parts.getAdd()->addEventListener(EventType::ACTION,
                                             Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            addChip(parts, parts.getAdd()->text(), true);
            parts.getAdd()->setText(String::EMPTY);
         }));

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(parts.getNotice()));
      body->addChild(kinds(parts));
      body->addChild(note("Press a chip to turn it off and on; press its mark to "
                          "take it off. The two are different gestures, and they "
                          "report themselves differently."_s));
      body->addChild(SafePointer<Component>(parts.getChipRow()));
      body->addChild(SafePointer<Component>(parts.getAdd()));
      body->addChild(SafePointer<Component>(parts.getSummary()));

      SafePointer<Component> filler = SafePointer<Component>(note(String::EMPTY));

      filler->setLayoutParameters(filler->layoutParameters().withGrow(1.0_sd));
      body->addChild(filler);
      addChip(parts, "region: east"_s, true);
      addChip(parts, "failed only"_s, false);
      addChip(parts, "since Monday"_s, true);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("A banner stays; a toast leaves"_s);
      shell->setCentredBounds(880.0_sd, 560.0_sd);
      shell->open();
   }

private:
   /** @brief Buttons that put the banner into each of its severities. */
   static SafePointer<Component> kinds(BannerChipParts parts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(setter(parts, "Notice"_s, "Two servers are behind by a "
                           "version"_s, MessageType::INFORMATION));
      row->addChild(setter(parts, "Warning"_s, "This licence expires in 3 days"_s,
                           MessageType::WARNING));
      row->addChild(setter(parts, "Failure"_s, "The licence store cannot be "
                           "written to"_s, MessageType::ERROR));
      row->addChild(setter(parts, "Done"_s, "Every server answered"_s,
                           MessageType::SUCCESS));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> setter(BannerChipParts parts, const String& label,
                                        const String& message, MessageType kind) {
      SafePointer<Button> button = SafePointer<Button>::create(label);

      auto pressed = Function<void(SafePointer<Event>)>([parts, message, kind](SafePointer<Event>) mutable {
            parts.getNotice()->setMessage(message);
            parts.getNotice()->setKind(kind);
            // Shown again, because a dismissed banner is hidden rather than gone.
            parts.getNotice()->setVisible(true);
         });

      (void)button->addEventListener(EventType::ACTION, pressed);
      return(SafePointer<Component>(button));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief The line under the filters, saying what they come to. */
   static void describe(BannerChipParts parts) {
      DynamicArray<String> on;

      for (sint i = 0_si; i < parts.getChips().size(); ++i) {
         if (parts.getChips()[i]->isSelected()) {
            on.add(parts.getChips()[i]->text());
         }
      }
      if (on.isEmpty()) {
         parts.getSummary()->setText("No filter: showing every run"_s);
         return;
      }
      StringBuilder said;

      said.append("Filtering by "_s);
      for (sint i = 0_si; i < on.size(); ++i) {
         if (i > 0_si) {
            said.append(", "_s);
         }
         said.append(on[i]);
      }
      parts.getSummary()->setText(said.toString());
   }

   static void forget(BannerChipParts parts, SafePointer<Chip> chip) {
      DynamicArray<SafePointer<Chip> > kept;

      for (sint i = 0_si; i < parts.getChips().size(); ++i) {
         if (!parts.getChips()[i].equals(chip)) {
            kept.add(parts.getChips()[i]);
         }
      }
      parts.setChips(kept);
      (void)parts.getChipRow()->removeChild(SafePointer<Component>(chip));
      describe(parts);
   }

   /** @brief Adds one filter token, removable because the reader added it. */
   static void addChip(BannerChipParts parts, const String& text, sbool selected) {
      if (text.trim().isEmpty()) {
         return;
      }
      SafePointer<Chip> chip = SafePointer<Chip>::create(text.trim());

      chip->setRemovable(true);
      chip->setSelected(selected);
      (void)chip->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([parts, chip](SafePointer<Event> raised) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(raised.getPointer());

            // One listener, two gestures: the mark says which it was.
            if (action != null && action->commandId().equals("chip.remove"_s)) {
               forget(parts, chip);
               return;
            }
            describe(parts);
         }));
      parts.addChip(chip);
      parts.getChipRow()->addChild(SafePointer<Component>(chip));
      describe(parts);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::BannerChipDemo)
