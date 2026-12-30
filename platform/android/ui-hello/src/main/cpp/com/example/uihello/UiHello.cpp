// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The smallest Srishti UI application on a phone: the same main() and the
// same Application::run() a desktop application has, with nothing Android-specific
// in it. The ui backend runs it in com.srishticpp.ui.SrishtiActivity, on a UI
// thread of its own, and the one window it shows fills the activity.
//
// What a phone adds, and this shows:
//   - the platform moves the application to the background and back; a
//     lifecycle listener hears it (save work on BACKGROUND, unasked)
//   - the window has a safe area and a keyboard; content is laid out inside
//     both, and WINDOW_INSETS_CHANGED says when either moves
//   - there is one top-level window, so a dialog is drawn inside it
//   - focusing the text field brings up the on-screen keyboard
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

// The folder is this class's Java package, com::example::uihello.
namespace com::example::uihello {

class UiHello {
public:
   static void main(const Array<String>& args) {
      Application::run(args, Function<void()>([]() {
         // A margin is laid out by the container a component sits in, so the
         // form sits in a column of its own.
         SafePointer<Column> page = SafePointer<Column>::create(0.0_sd);
         SafePointer<Column> root = SafePointer<Column>::create(16.0_sd);

         root->setLayoutParameters(root->layoutParameters().withGrow(1.0_sd).withMargin(Insets(24.0_sd)));
         page->addChild(root);
         root->addChild(SafePointer<Label>::create("Hello from Srishti UI"_s));

         SafePointer<TextField> name = SafePointer<TextField>::create();

         name->setPlaceholder("Your name"_s);
         root->addChild(name);

         SafePointer<Label>  greeting = SafePointer<Label>::create("Type a name and tap Greet."_s);
         SafePointer<Button> greet    = SafePointer<Button>::create("Greet"_s);

         greet->addEventListener(EventType::ACTION,
                                 Function<void(SafePointer<Event>)>([name, greeting](SafePointer<Event>) mutable {
            const String text = name->text().trim();

            greeting->setText(text.isEmpty() ? "Hello, whoever you are."_s : String::format("Hello, {}."_s, text));
         }));
         root->addChild(greet);
         root->addChild(greeting);

         Window window = Window::builder().title("Hello"_s).content(page).build();

         // One top-level window on a phone: the dialog is a layer of this
         // window, and the platform's back gesture closes it.
         SafePointer<Button> about = SafePointer<Button>::create("About"_s);

         about->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([window](SafePointer<Event>) {
            const String where = Application::supportsMultipleWindows()
                                 ? "This platform opens dialogs as windows of their own."_s
                                 : "This platform has one window; the dialog is drawn in it."_s;

            (void)MessageDialog::show(window, MessageType::INFORMATION, "Srishti UI"_s, Array<String>::of(where));
         }));
         root->addChild(about);

         // The application's state as the platform reports it. A phone may end
         // a background application without warning, so BACKGROUND is when a
         // real application saves.
         SafePointer<Label> state = SafePointer<Label>::create(describe(Application::state()));

         (void)Application::addLifecycleListener(Function<void(ApplicationLifecycleEvent)>(
                                                    [state](ApplicationLifecycleEvent change) mutable {
            if (!change.isLowMemory()) {
               state->setText(describe(change.getState()));
            }
         }));
         root->addChild(state);

         // The safe area and the keyboard, kept current: the window lays its
         // content out inside both, so nothing here moves anything by hand.
         SafePointer<Label> insets = SafePointer<Label>::create(describe(window));

         page->addEventListener(EventType::WINDOW_INSETS_CHANGED,
                                Function<void(SafePointer<Event>)>([insets, window](SafePointer<Event>) mutable {
            insets->setText(describe(window));
         }));
         root->addChild(insets);
         window.show();
      }));
   }

private:
   static String describe(ApplicationState state) {
      switch (state) {
         case ApplicationState::ACTIVE:
            return("State: active"_s);

         case ApplicationState::INACTIVE:
            return("State: inactive"_s);

         case ApplicationState::BACKGROUND:
            return("State: in the background"_s);
      }
      return("State: unknown"_s);
   }

   static String describe(const Window& window) {
      const Insets safe     = window.safeAreaInsets();
      const Insets keyboard = window.keyboardInsets();

      return(String::format("Safe area {:.0f} top, {:.0f} bottom; keyboard {:.0f}"_s, safe.top(), safe.bottom(),
                            keyboard.bottom()));
   }
};
} // namespace com::example::uihello

SRISHTI_MAIN(com::example::uihello::UiHello)
