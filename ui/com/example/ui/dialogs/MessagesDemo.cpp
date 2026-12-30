// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: every kind of message a window can put in front of a reader.
//
// A message dialog is one of five things -- an error, a warning, a statement,
// a success, a question -- and the type decides the mark, the colour and the
// word it leads with. On top of that it takes a summary sentence, a list of
// particulars, and the buttons the reader answers with. Each button here opens
// one shape of it, and what the reader chose is reported in the status bar.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::dialogs {

/** @brief Shows each kind of message box and what the reader answered. */
class MessagesDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Messages"_s);

      shell->setSubtitle("Every type, and every shape a message takes"_s);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(heading("The five types"_s));
      body->addChild(note("The type is the whole of the difference: the mark, its "
                          "colour, and the word the dialog leads with."_s));
      body->addChild(types(shell));
      body->addChild(heading("The shapes a message takes"_s));
      body->addChild(note("A summary, a list, both, or neither -- and the buttons "
                          "the reader answers with."_s));
      body->addChild(shapes(shell));
      shell->setContent(body);
      shell->setStatusText("Open one, and this line says which button answered it"_s);
      shell->setCentredBounds(820.0_sd, 520.0_sd);
      shell->open();
   }

private:
   /** @brief One button per message type, each opening its own. */
   static SafePointer<Component> types(SafePointer<SrishtiWindow> shell) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      row->addChild(opens(shell, "Error"_s, MessageType::ERROR,
                          "The licence could not be signed."_s,
                          Array<String>::of("The signing key is not readable."_s,
                                            "Select the key files and try again."_s)));
      row->addChild(opens(shell, "Warning"_s, MessageType::WARNING,
                          "This licence expires in three days."_s,
                          Array<String>::of("Renew it before the term ends."_s)));
      row->addChild(opens(shell, "Information"_s, MessageType::INFORMATION,
                          "Two servers answered the scan."_s,
                          Array<String>()));
      row->addChild(opens(shell, "Success"_s, MessageType::SUCCESS,
                          "The licence was signed and verified."_s,
                          Array<String>::of("Saved to ~/.srishti/exports."_s)));
      row->addChild(opens(shell, "Question"_s, MessageType::QUESTION,
                          "Remove this server?"_s,
                          Array<String>::of("It was added here, so it can be added "
                                            "again."_s)));
      return(row);
   }

   /** @brief The same control asked for in each of the ways it can be. */
   static SafePointer<Component> shapes(SafePointer<SrishtiWindow> shell) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      // A sentence and nothing else: the shortest useful message.
      row->addChild(action(shell, "A summary alone"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            MessageDialog dialog(MessageType::INFORMATION, "Discovery finished"_s,
                                 "Two servers answered."_s, Array<String>(),
                                 Array<MessageDialogButton>::of(MessageDialogButton::OK));

            return(dialog.show(owner));
         })));

      // A list and no summary: the particulars speak for themselves, which is
      // what a refusal usually is.
      row->addChild(action(shell, "A list alone"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            return(MessageDialog::show(owner, MessageType::ERROR,
                                       "This step is not complete"_s,
                                       Array<String>::of("Organization is required."_s,
                                                         "User ID is required."_s,
                                                         "Display Name is required."_s)));
         })));

      // Both, which is the shape a validation refusal wants: one sentence
      // saying what happened, and the particulars under it.
      row->addChild(action(shell, "A summary and a list"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            MessageDialog dialog(MessageType::ERROR, "The licence cannot be signed"_s,
                                 "Three fields are unanswered."_s,
                                 Array<String>::of("Organization is required."_s,
                                                   "User ID is required."_s,
                                                   "Display Name is required."_s),
                                 Array<MessageDialogButton>::of(MessageDialogButton::OK));

            return(dialog.show(owner));
         })));

      // Past roughly eight, the list scrolls rather than growing the window:
      // a hundred particulars is still a dialog.
      row->addChild(action(shell, "A long list, which scrolls"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            DynamicArray<String> many;

            for (sint i = 1_si; i <= 20_si; ++i) {
               many.add(String::format("Row {} was rejected."_s, i));
            }
            DynamicArray<String> detailsBuffer(many.size());
            for (sint i = 0_si; i < many.size(); ++i) {
               detailsBuffer.add(many[i]);
            }
            Array<String> details = detailsBuffer.releaseAsArray();
            MessageDialog dialog(MessageType::WARNING, "Twenty rows were skipped"_s,
                                 "The import finished; these rows did not."_s, details,
                                 Array<MessageDialogButton>::of(MessageDialogButton::CLOSE));

            return(dialog.show(owner));
         })));

      // A question is answered, not acknowledged, so it carries two buttons
      // and the first is the default.
      row->addChild(action(shell, "Yes or No"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            MessageDialog dialog(MessageType::QUESTION, "Remove this server?"_s,
                                 "Srishti will stop watching it."_s, Array<String>(),
                                 Array<MessageDialogButton>::of(MessageDialogButton::YES,
                                                                MessageDialogButton::NO));

            return(dialog.show(owner));
         })));

      // Three answers: what a failure that can be tried again offers.
      row->addChild(action(shell, "Retry, Cancel, Close"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            MessageDialog dialog(MessageType::ERROR, "The server did not answer"_s,
                                 "The handshake timed out after ten seconds."_s,
                                 Array<String>(),
                                 Array<MessageDialogButton>::of(MessageDialogButton::RETRY,
                                                                MessageDialogButton::CANCEL,
                                                                MessageDialogButton::CLOSE));

            return(dialog.show(owner));
         })));

      // The plain constructor: a title, a sentence, and buttons, with no type
      // at all -- what a message was before it had one.
      row->addChild(action(shell, "Untyped"_s,
                           Function<CompletableFuture<DialogResult>(Window)>([](Window owner) {
            MessageDialog dialog("Save the draft?"_s,
                                 "The draft has unsaved changes."_s,
                                 Array<MessageDialogButton>::of(MessageDialogButton::OK,
                                                                MessageDialogButton::CANCEL));

            return(dialog.show(owner));
         })));
      return(row);
   }

   /** @brief A button that opens one typed message and reports the answer. */
   static SafePointer<Component> opens(SafePointer<SrishtiWindow> shell, const String& caption,
                                       MessageType type, const String& summary,
                                       Array<String> details) {
      return(action(shell, caption,
                    Function<CompletableFuture<DialogResult>(Window)>(
                       [type, caption, summary, details](Window owner) {
            MessageDialog dialog(type, caption, summary, details,
                                 Array<MessageDialogButton>::of(MessageDialogButton::OK));

            return (dialog.show(owner));
         })));
   }

   /** @brief A button that opens one message and reports how it was answered. */
   static SafePointer<Component> action(SafePointer<SrishtiWindow> shell, const String& caption,
                                        Function<CompletableFuture<DialogResult>(Window)> open) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      auto onPressed = Function<void(SafePointer<Event>)>([shell, caption, open](SafePointer<Event>) mutable {
            report(shell, caption, open.apply(shell->window()));
         });

      (void)button->addEventListener(EventType::ACTION, onPressed);
      return(button);
   }

   /**
    * @brief Says in the status bar which button answered a message.
    *
    * @details A modal dialog completes a future, and the UI thread is the one
    * running the dialog: waiting on the future there would wait for an answer
    * the reader cannot give. A worker waits instead and hands the answer back
    * to the queue that owns the window, which is where a window may be
    * touched at all.
    */
   static void report(SafePointer<SrishtiWindow> shell, const String& caption,
                      CompletableFuture<DialogResult> chosen) {
      EventQueue          owner   = EventQueue::current();
      SafePointer<Thread> waiting = Thread::of([shell, caption, chosen, owner]() mutable {
            DialogResult result(null);

            try {
               result = chosen.get();
            } catch (const Throwable&) {
               // A dialog that could not complete answers as a dismissal below.
            }
            const String answer = result.isNull() || result.isDismissed() ?
                                  "dismissed"_s : result.actionId();

            owner.invokeLater(Function<void()>([shell, caption, answer]() mutable {
               shell->setStatusText(caption + "  ->  "_s + answer);
            }));
         });

      waiting->start();
      // Nothing waits for this one: it lives exactly as long as the dialog
      // it is watching, and an example that kept a list of them would be
      // teaching bookkeeping rather than dialogs.
      waiting->detach();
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

SRISHTI_UI_MAIN(com::example::ui::dialogs::MessagesDemo)
