// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the dialogs a window opens, and how each one answers.
//
// Dialog is the general one: a title, whatever content the application builds,
// and the actions the reader answers with. Around it stand the ones the
// framework already knows how to draw -- a colour, a file, a directory -- and
// each completes a future rather than blocking, so what came back is read
// after the reader has chosen.
#include "com/example/ui/dialogs/DialogAnswers.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::dialogs {

/** @brief Opens a dialog of its own and each dialog the framework draws, and reports what each answered. */
class DialogsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Dialogs"_s);

      shell->setSubtitle("A dialog of your own, and the ones the framework draws"_s);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(heading("A dialog of your own"_s));
      body->addChild(note("A title, the content you build, and the actions the "
                          "reader answers with."_s));
      body->addChild(own(shell));
      body->addChild(heading("The ones the framework draws"_s));
      body->addChild(note("A colour, a file to open, a file to save, a directory. "
                          "Each answers with what was chosen."_s));
      body->addChild(standard(shell));
      shell->setContent(body);
      shell->setStatusText("Open one, and this line says what came back"_s);
      shell->setCentredBounds(860.0_sd, 520.0_sd);
      shell->open();
   }

private:
   /** @brief The dialog an application builds itself, in its several shapes. */
   static SafePointer<Component> own(SafePointer<SrishtiWindow> shell) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      // One action and nothing to decide: a notice.
      row->addChild(action(shell, "A notice"_s, [](Window owner) {
            Dialog dialog("Discovery finished"_s,
                          SafePointer<Component>(SafePointer<Label>::create(
                                                    "Two servers answered the scan."_s)),
                          Array<DialogAction>::of(DialogAction()));

            return(dialog.show(owner));
         }));

      // Two actions: the affirmative is the default and the other cancels, so
      // Enter and Escape both mean something.
      row->addChild(action(shell, "A question"_s, [](Window owner) {
            Dialog dialog("Remove this server?"_s,
                          SafePointer<Component>(SafePointer<Label>::create(
                                                    "Srishti will stop watching it."_s)),
                          Array<DialogAction>::of(
                             DialogAction("remove"_s, "Remove"_s, true, false),
                             DialogAction("keep"_s, "Keep"_s, false, true)));

            return(dialog.show(owner));
         }));

      // Content is a component, so a dialog is a form when a form is what the
      // question needs -- and the answer is read from the controls, not from
      // the action id alone.
      row->addChild(action(shell, "A form"_s, [](Window owner) {
            SafePointer<Column>    body = SafePointer<Column>::create(8.0_sd);
            SafePointer<TextField> name = SafePointer<TextField>::create(String::EMPTY);

            name->setPlaceholder("api.example.com"_s);
            body->addChild(SafePointer<Label>::create("Server host"_s));
            body->addChild(name);
            body->addChild(SafePointer<CheckBox>::create("Connect on start"_s));

            Dialog dialog("Add a server"_s, SafePointer<Component>(body),
                          Array<DialogAction>::of(
                             DialogAction("add"_s, "Add"_s, true, false),
                             DialogAction("cancel"_s, "Cancel"_s, false, true)));

            return(dialog.show(owner));
         }));

      // A dialog holding a document asks for a size, because left to itself it
      // asks for the document's -- which is the whole screen -- and lets the
      // reader change it.
      row->addChild(action(shell, "A document, sized and resizable"_s, [](Window owner) {
            SafePointer<Column> body = SafePointer<Column>::create(6.0_sd);

            for (sint i = 1_si; i <= 40_si; ++i) {
               body->addChild(SafePointer<Label>::create(
                                 String::format("Line {} of a document nobody wants a screen-tall dialog for."_s, i)));
            }
            SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(body);

            scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
            scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);

            Dialog dialog("Release notes"_s, SafePointer<Component>(scroll),
                          Array<DialogAction>::of(DialogAction()));

            dialog.setPreferredSize(Size(520.0_sd, 360.0_sd));
            dialog.setResizable(true);
            return(dialog.show(owner));
         }));
      return(row);
   }

   /** @brief The dialogs the framework and the desktop already know. */
   static SafePointer<Component> standard(SafePointer<SrishtiWindow> shell) {
      SafePointer<WrapLayout> row    = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<Button>     colour = SafePointer<Button>::create("Choose a colour"_s);

      (void)colour->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([shell](SafePointer<Event>) mutable {
            ColorDialog dialog("Accent"_s, Color::fromArgb(0xff0f8a8a_sui));

            DialogAnswers::answer(shell, "Colour"_s, dialog.show(shell->window()),
                                  Function<String(ColorDialogResult)>([](ColorDialogResult result) {
               return(result.isAccepted() ? result.color().toString() : "cancelled"_s);
            }));
         }));
      row->addChild(colour);

      row->addChild(files(shell, "Open a file"_s,
                          FileDialogMode::OPEN_FILE, String::EMPTY));
      row->addChild(files(shell, "Open several"_s,
                          FileDialogMode::OPEN_FILES, String::EMPTY));
      row->addChild(files(shell, "Save as"_s,
                          FileDialogMode::SAVE_FILE, "notes.txt"_s));
      row->addChild(files(shell, "Choose a directory"_s,
                          FileDialogMode::SELECT_DIRECTORY, String::EMPTY));
      return(row);
   }

   static SafePointer<Component> files(SafePointer<SrishtiWindow> shell, const String& caption,
                                       FileDialogMode mode, const String& suggested) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>(
                                        [shell, caption, mode, suggested](SafePointer<Event>) mutable {
            const FileDialogRequest request(mode, caption, File(null), suggested);

            DialogAnswers::answer(shell, caption, FileDialog::show(shell->window(), request),
                                  Function<String(FileDialogResult)>([](FileDialogResult result) {
               if (!result.isAccepted()) {
                  return("cancelled"_s);
               }
               const Array<File> chosen = result.files();
               StringBuilder written;

               for (sint i = 0_si; i < chosen.length(); ++i) {
                  written.append((written.isEmpty() ? String::EMPTY : ", "_s)).append(chosen[i].getName());
               }
               return(written.toString());
            }));
         }));
      return(button);
   }

   /** @brief A button that opens a dialog and reports the action it answered with. */
   static SafePointer<Component> action(SafePointer<SrishtiWindow> shell, const String& caption,
                                        Function<CompletableFuture<DialogResult>(Window)> open) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      auto onPressed = Function<void(SafePointer<Event>)>([shell, caption, open](SafePointer<Event>) mutable {
            DialogAnswers::answer(shell, caption, open.apply(shell->window()),
                                  Function<String(DialogResult)>([](DialogResult result) {
               return(result.isDismissed() ? "dismissed"_s : result.actionId());
            }));
         });

      (void)button->addEventListener(EventType::ACTION, onPressed);
      return(button);
   }

   static SafePointer<Component> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::dialogs

SRISHTI_UI_MAIN(com::example::ui::dialogs::DialogsDemo)
