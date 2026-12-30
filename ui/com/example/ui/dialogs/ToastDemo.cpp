// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: telling the reader something without stopping them.
//
// A dialog stops the reader and waits to be answered; a status line says
// something nobody looks at. A Toast is what belongs between them: it floats
// over the bottom of the window, says what just happened, and takes itself
// away. One of them can carry an action, which is what makes an undoable
// thing safe to do without asking first -- the operation runs, the toast says
// it ran, and Undo takes it back.
#include "com/example/ui/dialogs/ToastParts.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::dialogs {

/** @brief Raises toasts of each severity and timing, and one that undoes a removal. */
class ToastDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Toasts"_s);

      shell->setSubtitle("What just happened, said over the window and taken away "
                         "again"_s);

      ToastParts parts;

      parts.addServer("build-01.example.com"_s);
      parts.addServer("build-02.example.com"_s);
      parts.addServer("docs.example.com"_s);
      parts.addServer("licence.example.com"_s);
      parts.setList(SafePointer<ListView<String> >::create());
      parts.setSeconds(SafePointer<NumericField>::create(3.0_sd));
      parts.setStays(SafePointer<Switch>::create("Stay until dismissed"_s));
      parts.setSummary(note(String::EMPTY));
      parts.getSeconds()->setRange(1.0_sd, 30.0_sd);
      parts.getList()->setLayoutParameters(parts.getList()->layoutParameters().withGrow(1.0_sd));

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(note("Every button here raises a toast. Press a toast to send "
                          "it away early; press its action to answer it."_s));
      body->addChild(kinds(parts));
      body->addChild(timing(parts));
      body->addChild(removal(parts));
      body->addChild(SafePointer<Component>(parts.getList()));
      body->addChild(SafePointer<Component>(parts.getSummary()));
      reload(parts);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("A toast never takes the keyboard: keep typing while "
                           "one is up"_s);
      shell->setCentredBounds(820.0_sd, 620.0_sd);
      shell->open();
   }

private:
   /** @brief One button for each severity a toast can carry. */
   static SafePointer<Component> kinds(ToastParts parts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(raiser(parts, "Something happened"_s,
                           "Configuration reloaded"_s, MessageType::INFORMATION));
      row->addChild(raiser(parts, "Something worked"_s,
                           "Licence signed and saved"_s, MessageType::SUCCESS));
      row->addChild(raiser(parts, "Something is off"_s,
                           "Two servers did not answer in time"_s,
                           MessageType::WARNING));
      row->addChild(raiser(parts, "Something failed"_s,
                           "Could not write to the licence store"_s,
                           MessageType::ERROR));
      return(SafePointer<Component>(row));
   }

   /** @brief How long the next toast stands. */
   static SafePointer<Component> timing(ToastParts parts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(SafePointer<Component>(SafePointer<Label>::create("Seconds"_s)));
      row->addChild(SafePointer<Component>(parts.getSeconds()));
      row->addChild(SafePointer<Component>(parts.getStays()));
      return(SafePointer<Component>(row));
   }

   /** @brief The undoable thing: taken away, said so, and put back. */
   static SafePointer<Component> removal(ToastParts parts) {
      SafePointer<Row>    row    = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> remove = SafePointer<Button>::create("Remove the selected "
                                                               "server"_s);

      (void)remove->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([parts, remove](SafePointer<Event>) mutable {
            const sint chosen = parts.getList()->selectionModel().selectedIndex();

            if (chosen < 0_si || chosen >= parts.getServers().size()) {
               raise(parts, SafePointer<Component>(remove), "Nothing is selected"_s,
                     MessageType::WARNING);
               return;
            }
            parts.setRemoved(parts.getServers()[chosen]);
            parts.setRemovedAt(chosen);
            parts.removeServerAt(chosen);
            reload(parts);

            SafePointer<Toast> toast = SafePointer<Toast>::create(
               parts.getRemoved() + " removed"_s, MessageType::SUCCESS);

            // The whole point of an action: the removal happened, and taking it
            // back costs one press rather than a dialog that asked first.
            toast->setDuration(standing(parts));
            toast->setAction("Undo"_s, Function<void()>([parts]() mutable {
               if (parts.getRemovedAt() < 0_si) {
                  return;
               }
               DynamicArray<String> servers = parts.getServers();

               insertAt(servers, parts.getRemovedAt(), parts.getRemoved());
               parts.setServers(servers);
               parts.setRemovedAt(-1_si);
               reload(parts);
            }));
            toast->show(Application::windowContaining(SafePointer<Component>(remove)));
         }));
      row->addChild(SafePointer<Component>(remove));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> raiser(ToastParts parts, const String& label,
                                        const String& message, MessageType kind) {
      SafePointer<Button> button = SafePointer<Button>::create(label);

      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([parts, button, message, kind](
                                                                           SafePointer<Event>) mutable {
            raise(parts, SafePointer<Component>(button), message, kind);
         }));
      return(SafePointer<Component>(button));
   }

   /** @brief Puts @p value back at @p index, which is what Undo means here. */
   static void insertAt(DynamicArray<String>& values, sint index, const String& value) {
      DynamicArray<String> rebuilt;

      for (sint i = 0_si; i < values.size(); ++i) {
         if (i == index) {
            rebuilt.add(value);
         }
         rebuilt.add(values[i]);
      }
      if (index >= values.size()) {
         rebuilt.add(value);
      }
      values = rebuilt;
   }

   static Array<String> namesOf(const DynamicArray<String>& values) {
      DynamicArray<String> result(values.size());

      for (sint i = 0_si; i < values.size(); ++i) {
         result.add(values[i]);
      }
      return(result.releaseAsArray());
   }

   static void reload(ToastParts parts) {
      parts.setModel(SafePointer<StringListModel>::create(namesOf(parts.getServers())));
      parts.getList()->setModel(SafePointer<ListModel<String> >(parts.getModel()));
      parts.getSummary()->setText(String::valueOf(parts.getServers().size()) +
                                  " servers configured"_s);
   }

   /** @brief How long a toast should stand, as the two controls say. */
   static Duration standing(ToastParts parts) {
      if (parts.getStays()->isSelected()) {
         // Zero stands until something takes it away.
         return(Duration::ofMillis(0_sl));
      }
      return(Duration::ofMillis(static_cast<slong>(parts.getSeconds()->value() * 1000.0_sd)));
   }

   static void raise(ToastParts parts, SafePointer<Component> anchor, const String& message,
                     MessageType kind) {
      SafePointer<Toast> toast = SafePointer<Toast>::create(message, kind);

      toast->setDuration(standing(parts));
      toast->show(Application::windowContaining(anchor));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::dialogs

SRISHTI_UI_MAIN(com::example::ui::dialogs::ToastDemo)
