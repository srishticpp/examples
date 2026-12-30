// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a form is two columns, not a stack of labelled boxes.
//
// FormLayout holds every name in one column and every field in the other, so
// the fields begin on one line and end on one line however long a name is and
// however wide the window gets. A hint goes under the field it explains, a
// Browse button stands after the field rather than inside it, a required field
// is marked in the colour its refusal will be, and a heading or a row of
// buttons takes both columns.
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::layout {

/** @brief Lays out a labelled form with FormLayout. */
class FormLayoutDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Forms"_s);

      shell->setSubtitle("One name column, one field column, and the rules that "
                         "keep them"_s);

      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();

      // The two numbers that make a form a form: what the names are held to,
      // and what the fields stop growing at.
      form->setNameWidth(150.0_sd);
      form->setFieldWidth(420.0_sd);

      form->addHeading("Licensee"_s);
      form->addRow("Organization"_s, field("Example Corporation"_s),
                   String::EMPTY, true);
      form->addRow("User ID"_s, field("developer@example.com"_s),
                   "As the customer's runtime reports it"_s, true);
      form->addRow("Display name"_s, field("Example Developer"_s));

      form->addHeading("Licence"_s);
      form->addRow("Licence type"_s, choice(Array<String>::of(
                                               "DEVELOPMENT"_s, "EVALUATION"_s, "DISTRIBUTION"_s)),
                   String::EMPTY, true);
      form->addRow("Maximum machines"_s, field("5"_s), "At least one"_s);
      form->addRow("Issue date"_s, picker());

      form->addHeading("Signing"_s);

      SafePointer<TextField> key = SafePointer<TextField>::create(
         "~/Documents/signing-key.pem"_s);

      // A control after the field: it stands beyond the field's own width,
      // so this row's field still ends where every other field ends. And it
      // does what it says: a button in an example that answers nothing
      // reads as a framework that cannot open a file.
      form->addTrailingRow("Private key"_s, SafePointer<Component>(key),
                           browse(shell, key),
                           "Read only while signing; never written to a licence"_s,
                           true);
      form->addRow("Redistributable"_s,
                   SafePointer<Component>(SafePointer<CheckBox>::create(
                                             "Binaries may be shipped to third parties"_s)));

      SafePointer<Row>    actions = SafePointer<Row>::create(10.0_sd);
      SafePointer<Button> save    = SafePointer<Button>::create("Save"_s);

      save->setPrimary(true);
      actions->addChild(save);
      actions->addChild(SafePointer<Button>::create("Cancel"_s));
      // A row that belongs to the form rather than to any one field.
      form->addSpanning(SafePointer<Component>(actions));

      SafePointer<Column> page = SafePointer<Column>::create(12.0_sd);

      // The margin goes on what is scrolled rather than on the scroll
      // view's content itself: a viewport arranges its content at its own
      // origin, so a margin asked for out there is simply not applied.
      page->setLayoutParameters(page->layoutParameters().withMargin(Insets(16.0_sd)));
      page->addChild(note("Drag the window wider: the fields stop at their reading "
                          "width, and the names hold their column."_s));
      page->addChild(note("Drag it narrower than one name and one field, and the "
                          "form scrolls rather than losing its right-hand edge."_s));
      page->addChild(form);

      SafePointer<Column> body = SafePointer<Column>::create(0.0_sd);

      body->addChild(SafePointer<Component>(page));

      // A form shrinks its field column to whatever room it is given, but
      // there is a width below which a name, a field and a Browse button
      // cannot all fit. Past that the reader has to be able to reach what
      // will not fit, which is what the bars are for.
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(body);

      scroll->setHorizontalPolicy(ScrollBarPolicy::AS_NEEDED);
      scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      shell->setContent(SafePointer<Component>(scroll));
      shell->setStatusText("A required field is marked in the colour its refusal "
                           "will be"_s);
      shell->setCentredBounds(900.0_sd, 700.0_sd);
      shell->open();
   }

private:

   /** @brief The button beside the key field, and what it actually does. */
   static SafePointer<Component> browse(SafePointer<SrishtiWindow> shell,
                                        SafePointer<TextField> field) {
      SafePointer<Button> button = SafePointer<Button>::create("Browse..."_s);

      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([shell, field](SafePointer<Event>) mutable {
            const FileDialogRequest request(FileDialogMode::OPEN_FILE,
                                            "Choose a signing key"_s, File(null),
                                            String::EMPTY);
            // Asked for here, on the thread that owns the window, because that
            // is the only thread allowed to put a dialog up. What it answers
            // is a future, and this thread is then the one thread that must
            // not wait on it: a worker waits, and hands back what came.
            CompletableFuture<FileDialogResult> chosen =
               FileDialog::show(shell->window(), request);
            EventQueue owner            = EventQueue::current();
            SafePointer<Thread> waiting = Thread::of([shell, field, chosen, owner]() mutable {
               String path;
               String failure;

               try {
                  const FileDialogResult answered = chosen.get();

                  if (answered.isAccepted() && answered.files().length() > 0_si) {
                     path = answered.files()[0_si].getPath();
                  }
               } catch (const Throwable& refused) {
                  // Said out loud rather than read as a cancellation: a chooser
                  // that could not open and a reader who chose nothing look the
                  // same from here, and only one of them is a bug.
                  failure = refused.getMessage();
               }
               owner.invokeLater(Function<void()>([shell, field, path, failure]() mutable {
                  if (!failure.isEmpty()) {
                     shell->setStatusText("Could not open the chooser: "_s + failure);
                     return;
                  }
                  if (path.isEmpty()) {
                     shell->setStatusText("No key chosen"_s);
                     return;
                  }
                  field->setText(path);
                  shell->setStatusText("Signing key: "_s + path);
               }));
            });

            waiting->start();
            waiting->detach();
         }));
      return(SafePointer<Component>(button));
   }

   static SafePointer<Component> field(const String& value) {
      return(SafePointer<Component>(SafePointer<TextField>::create(value)));
   }

   static SafePointer<Component> choice(const Array<String>& values) {
      SafePointer<ComboBox<String> > value = SafePointer<ComboBox<String> >::create(
         SafePointer<StringListModel>::create(values));

      // Opened on its first entry rather than on nothing: an empty required
      // field in a demo reads as a control that failed to load.
      value->selectIndex(0_si);
      return(SafePointer<Component>(value));
   }

   static SafePointer<Component> picker() {
      SafePointer<DateTimePicker> value = SafePointer<DateTimePicker>::create();

      value->setValue(Date::now());
      return(SafePointer<Component>(value));
   }

   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(SafePointer<Component>(label));
   }
};
} // namespace com::example::ui::layout

SRISHTI_UI_MAIN(com::example::ui::layout::FormLayoutDemo)
