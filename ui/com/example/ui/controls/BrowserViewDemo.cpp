// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a real web page in a framework window.
//
// BrowserView runs the page in the web engine the platform provides, so scripts
// and styles work and nothing of a browser ships with the program. The engine
// may be missing, so the status line reads engineState() and says what happened
// rather than assuming a page will appear.
//
// The page is drawn over the framework's window: the menu here cuts through it,
// and any other control placed on top of it would be hidden behind it.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A real web page in a framework window. */
class BrowserViewDemo {
public:
   static void main(const Array<String>& args) {
      // An open window does not keep its shell: main() does, for as long as the application runs. Every action
      // below reaches the shell weakly, so held only by this setup function it would be gone when setup returned.
      SafePointer<SrishtiWindow> owner{ null };

      // A browser view keeps its pages' cookies and sign-ins for the application, under the application's own
      // identifier; one with none refuses to start.
      Application::setId("com.srishticpp.examples.browserview"_s);
      // Said before run(): Linux chooses its window backend then, and a page can be shown only on X11.
      Application::setBrowserViewExpected(true);
      Application::run(args, Function<void()>([&owner]() {
            SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Browser view"_s);

            owner = shell;
            SafePointer<BrowserView>   view = SafePointer<BrowserView>::create();
            // The buttons wrap and the address has a line of its own, so all of it fits a phone's width.
            SafePointer<WrapLayout>    bar  = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
            SafePointer<Row>           line = SafePointer<Row>::create(8.0_sd);
            SafePointer<Column>        body = SafePointer<Column>::create(8.0_sd);

            bar->addChild(SafePointer<Component>(button("Back"_s, Function<void()>([view]() mutable {
               view->goBack();
            }))));
            bar->addChild(SafePointer<Component>(button("Forward"_s, Function<void()>([view]() mutable {
               view->goForward();
            }))));
            bar->addChild(SafePointer<Component>(button("Reload"_s, Function<void()>([view]() mutable {
               view->reload();
            }))));
            // The address bar: Enter goes where it says, and it follows the page as it navigates.
            SafePointer<TextField>       address = SafePointer<TextField>::create("https://example.com/"_s);
            const WeakPointer<TextField> weakAddress(address); // the field holds its listener

            address->setLayoutParameters(address->layoutParameters().withGrow(1.0_sd));
            (void)address->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                               [view, weakAddress](SafePointer<Event>) mutable {
               SafePointer<TextField> liveAddress = weakAddress.lock();

               if (liveAddress && !liveAddress->text().trim().isEmpty()) {
                  view->load(addressFrom(liveAddress->text()));
               }
            }));
            line->addChild(SafePointer<Component>(address));
            line->addChild(SafePointer<Component>(button("Go"_s, Function<void()>([view, address]() mutable {
               if (!address->text().trim().isEmpty()) {
                  view->load(addressFrom(address->text()));
               }
            }))));
            bar->addChild(SafePointer<Component>(button("Hide or show"_s, Function<void()>([view]() mutable {
               view->setVisible(!view->isVisible());
            }))));

            view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd));
            // Weak: the view holds its action, and a strong capture of it, its window or the address bar -- whose own
            // listener holds the view -- would never let any of them go.
            const WeakPointer<SrishtiWindow> weakShell(shell);
            const WeakPointer<BrowserView>   weakView(view);
            SafePointer<String>             shownUrl = SafePointer<String>::create(String::EMPTY);

            view->setChangeAction(Function<void()>([weakShell, weakView, weakAddress, shownUrl]() mutable {
               SafePointer<SrishtiWindow> liveShell   = weakShell.lock();
               SafePointer<BrowserView>   liveView    = weakView.lock();
               SafePointer<TextField>     liveAddress = weakAddress.lock();

               if (!liveShell || !liveView || !liveAddress) {
                  return;
               }
               liveShell->setStatusText(statusOf(liveView));
               // Only when the page moved: what is being typed in the bar is not overwritten.
               if (!liveView->url().isEmpty() && !liveView->url().equals(shownUrl.get())) {
                  shownUrl.get() = liveView->url();
                  liveAddress->setText(shownUrl.get());
                  liveAddress->select(0_si, 0_si); // a long address reads from its start, as a browser's does
               }
            }));
            body->addChild(SafePointer<Component>(bar));
            body->addChild(SafePointer<Component>(line));
            body->addChild(SafePointer<Component>(view));
            shell->setContent(SafePointer<Component>(body));
            shell->setStatusText(statusOf(view));
            shell->setCentredBounds(1000.0_sd, 720.0_sd);
            shell->open();
            view->load("https://example.com/"_s);
         }));
   }

private:
   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
      return(made);
   }

   static String statusOf(SafePointer<BrowserView> view) {
      if (view->engineState() == BrowserEngineState::UNAVAILABLE) {
         return("No web engine: "_s + view->failureReason());
      }
      if (view->engineState() == BrowserEngineState::STARTING) {
         return("Starting the web engine"_s);
      }
      if (!view->navigationError().isEmpty()) {
         return(view->navigationError());
      }
      return(view->isLoading() ? "Loading "_s + view->url() : view->title());
   }

   /** @brief An address as typed: a bare host such as `example.com` means https, and an `about:` or `data:` address is
    *         kept as it is. */
   static String addressFrom(const String& typed) {
      const String trimmed = typed.trim();
      const sbool  whole   = trimmed.contains("://"_s) || trimmed.startsWith("about:"_s) ||
                             trimmed.startsWith("data:"_s);

      return(whole ? trimmed : "https://"_s + trimmed);
   }
};
} // namespace com::example::ui::controls

SRISHTI_MAIN(com::example::ui::controls::BrowserViewDemo)
