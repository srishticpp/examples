// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a YouTube video as one small section of an ordinary form.
//
// Everything here is a normal framework control in a FormLayout except one row,
// which holds a BrowserView. The view takes all the room it is offered, so that
// row gives it a box of a fixed height, and the form places the box like any
// other field. Choosing another workshop points the same view at another video.
//
// Nothing starts the web engine by hand: the view starts it when the window
// shows, and the status line reports it when the machine has none.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/VideoBox.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A YouTube video as one small section of an ordinary form. */
class BrowserViewFormDemo {
public:
   static void main(const Array<String>& args) {
      // An open window does not keep its shell: main() does, for as long as the application runs. Every listener
      // below reaches the shell weakly, so held only by this setup function it would be gone when setup returned.
      SafePointer<SrishtiWindow> owner{ null };

      // A browser view keeps its pages' cookies and sign-ins for the application, under the application's own
      // identifier; one with none refuses to start.
      Application::setId("com.srishticpp.examples.browserviewform"_s);
      // Said before run(): Linux chooses its window backend then, and a page can be shown only on X11.
      Application::setBrowserViewExpected(true);
      Application::run(args, Function<void()>([&owner]() {
            const Array<String> workshops = Array<String>::of(
               "Character animation"_s, "Visual storytelling"_s, "Visual effects"_s);
            const Array<String> videos = Array<String>::of(
               "aqz-KE-bpKQ"_s, "eRsGyueVLvQ"_s, "R6MlUcmOul8"_s);

            SafePointer<SrishtiWindow>     shell    = SafePointer<SrishtiWindow>::create("Workshop sign-up"_s);
            SafePointer<TextField>         name     = SafePointer<TextField>::create();
            SafePointer<ComboBox<String> > workshop = SafePointer<ComboBox<String> >::create(
               SafePointer<StringListModel>::create(workshops));
            SafePointer<CheckBox>    watched = SafePointer<CheckBox>::create("I have watched the introduction"_s);
            SafePointer<BrowserView> video   = SafePointer<BrowserView>::create();
            SafePointer<FormLayout>  form    = SafePointer<FormLayout>::create();

            owner = shell;

            // The player's "More videos" and its suggestions open YouTube in a new window: they go to the reader's own
            // browser, and the form keeps its video.
            video->setNewWindowPolicy(BrowserNewWindowPolicy::IN_DEFAULT_BROWSER);
            workshop->selectIndex(0_si);
            form->setNameWidth(150.0_sd);
            form->setFieldWidth(VideoBox::FIELD_WIDTH);

            form->addHeading("Your details"_s);
            form->addRow("Name"_s, SafePointer<Component>(name), String::EMPTY, true);
            form->addRow("Email"_s, SafePointer<Component>(SafePointer<TextField>::create()));

            form->addHeading("Workshop"_s);
            form->addRow("Workshop"_s, SafePointer<Component>(workshop), String::EMPTY, true);
            form->addRow("Introduction"_s, VideoBox::of(SafePointer<Component>(video)),
                         "A short film from the workshop's subject"_s);
            form->addRow(String::EMPTY, SafePointer<Component>(watched));

            SafePointer<Button> signUp  = SafePointer<Button>::create("Sign up"_s);
            SafePointer<Row>    actions = SafePointer<Row>::create(10.0_sd);

            signUp->setPrimary(true);
            actions->addChild(signUp);
            form->addSpanning(SafePointer<Component>(actions));

            // Every capture below is weak: each control holds its listeners, and the window holds the controls,
            // so a strong capture of any of them would keep the whole form, and the video's engine, for good.
            const WeakPointer<SrishtiWindow>    weakShell(shell);
            const WeakPointer<BrowserView>      weakVideo(video);
            const WeakPointer<ComboBox<String> > weakWorkshop(workshop);

            (void)signUp->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                              [weakShell, name, watched](SafePointer<Event>) mutable {
               SafePointer<SrishtiWindow> liveShell = weakShell.lock();

               if (!liveShell) {
                  return;
               }
               if (name->text().isEmpty()) {
                  liveShell->setStatusText("Enter your name to sign up"_s);
               } else if (!watched->isSelected()) {
                  liveShell->setStatusText("Watch the introduction first"_s);
               } else {
                  liveShell->setStatusText("Signed up: "_s + name->text());
               }
            }));

            // One view, pointed at the video for whichever workshop is chosen.
            Function<void()> showChosen([weakWorkshop, weakVideo, videos]() {
               SafePointer<ComboBox<String> > liveWorkshop = weakWorkshop.lock();
               SafePointer<BrowserView>       liveVideo    = weakVideo.lock();

               if (liveWorkshop && liveVideo) {
                  liveVideo->loadHtml(playerPage(videos[liveWorkshop->selectedIndex()]), appAddress());
               }
            });

            (void)workshop->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                [showChosen](SafePointer<Event>) mutable {
               showChosen.apply();
            }));

            // Only trouble reaches the status line: the video says what it is doing on its own.

            video->setChangeAction(Function<void()>([weakShell, weakVideo]() {
               SafePointer<SrishtiWindow> liveShell = weakShell.lock();
               SafePointer<BrowserView>   liveVideo = weakVideo.lock();

               if (!liveShell || !liveVideo) {
                  return;
               }
               if (liveVideo->engineState() == BrowserEngineState::UNAVAILABLE) {
                  liveShell->setStatusText("The video cannot be shown: "_s + liveVideo->failureReason());
               } else if (!liveVideo->navigationError().isEmpty()) {
                  liveShell->setStatusText(liveVideo->navigationError());
               }
            }));

            SafePointer<Column> page = SafePointer<Column>::create(0.0_sd);

            // On what is scrolled rather than on the scroll view: a viewport ignores its content's margin.
            form->setLayoutParameters(form->layoutParameters().withMargin(Insets(16.0_sd)));
            page->addChild(SafePointer<Component>(form));

            // The form scrolls when the window is short, and the video scrolls and clips with it.
            SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(page);

            scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
            shell->setContent(SafePointer<Component>(scroll));
            shell->setCentredBounds(760.0_sd, 680.0_sd);
            shell->open();
            showChosen.apply();
         }));
   }

private:
   // YouTube will not play for a page with no origin (its "Error 153"), and asks an
   // application to identify itself by an address built from its own id. No server
   // answers this address: the view shows the page below as if it came from there.
   static String appAddress() {
      return("https://com.example.workshop/"_s);
   }

   /** @brief A page that is nothing but YouTube's player, filling the view. */
   static String playerPage(const String& video) {
      return("<!doctype html><style>html,body{margin:0;height:100%;overflow:hidden;background:#000}"
             "iframe{border:0;width:100%;height:100%}</style>"
             "<iframe src='https://www.youtube.com/embed/"_s + video + "' title='Workshop introduction' "
             "allow='autoplay; encrypted-media; picture-in-picture' allowfullscreen></iframe>"_s);
   }
};
} // namespace com::example::ui::controls

SRISHTI_MAIN(com::example::ui::controls::BrowserViewFormDemo)
