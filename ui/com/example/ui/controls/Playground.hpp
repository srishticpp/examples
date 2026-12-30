// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: everything BrowserViewPlayground's controls share -- the view, its address bar, the log -- and what they do to it.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_PLAYGROUND_HPP
#define COM_EXAMPLE_UI_CONTROLS_PLAYGROUND_HPP

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/**
 * @brief Everything BrowserViewPlayground's controls share, and what they do to the view.
 *
 * @details One instance lives for the whole run, held by main() and reached weakly by every control's action, so a
 * control holding its listener does not keep the playground and its page alive for good. Copies share one state,
 * but the program still holds the playground through a SafePointer: a WeakPointer can only observe an owning
 * SafePointer, and the weak reference is what lets the page and its window go. Not synchronized; touched only on
 * the UI thread.
 */
class Playground final : public DefaultObject {
public:
   /** @brief Makes a playground with no controls yet and no stall asked about. */
   Playground();

   /** @brief Makes the null-state playground. */
   Playground(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~Playground() override;

   /** @brief Whether this is the null-state playground. */
   sbool isNull() const override;

   /** @brief The playground's window. */
   SafePointer<SrishtiWindow> getShell() const;

   /** @brief Sets the playground's window. */
   void setShell(SafePointer<SrishtiWindow> value);

   /** @brief The browser view the controls drive. */
   SafePointer<BrowserView> getView() const;

   /** @brief Sets the browser view the controls drive. */
   void setView(SafePointer<BrowserView> value);

   /** @brief The address bar. */
   SafePointer<TextField> getAddress() const;

   /** @brief Sets the address bar. */
   void setAddress(SafePointer<TextField> value);

   /** @brief The box of script run in the page. */
   SafePointer<TextArea> getScript() const;

   /** @brief Sets the box of script run in the page. */
   void setScript(SafePointer<TextArea> value);

   /** @brief The log of what the view reported. */
   SafePointer<TextArea> getLog() const;

   /** @brief Sets the log of what the view reported. */
   void setLog(SafePointer<TextArea> value);

   /** @brief The line that names the engine's state. */
   SafePointer<Label> getState() const;

   /** @brief Sets the line that names the engine's state. */
   void setState(SafePointer<Label> value);

   /** @brief The line that shows the page's address. */
   SafePointer<Label> getUrl() const;

   /** @brief Sets the line that shows the page's address. */
   void setUrl(SafePointer<Label> value);

   /** @brief The line that shows the page's title. */
   SafePointer<Label> getTitle() const;

   /** @brief Sets the line that shows the page's title. */
   void setTitle(SafePointer<Label> value);

   /** @brief The line of loading, history and responsiveness flags. */
   SafePointer<Label> getFlags() const;

   /** @brief Sets the line of loading, history and responsiveness flags. */
   void setFlags(SafePointer<Label> value);

   /** @brief The line that names the page's problem, if any. */
   SafePointer<Label> getError() const;

   /** @brief Sets the line that names the page's problem, if any. */
   void setError(SafePointer<Label> value);

   /** @brief The Back button. */
   SafePointer<Button> getBack() const;

   /** @brief Sets the Back button. */
   void setBack(SafePointer<Button> value);

   /** @brief The Forward button. */
   SafePointer<Button> getForward() const;

   /** @brief Sets the Forward button. */
   void setForward(SafePointer<Button> value);

   /**
    * @brief Offers to restart a page that stopped answering. "Wait" leaves it to come back by itself, and asks again
    *        ten seconds later if it has not, as a browser does; a page that answered meanwhile is not
    *        asked about.
    */
   static void askToRestart(WeakPointer<BrowserView> weakView, WeakPointer<SrishtiWindow> weakShell,
                            SafePointer<sint> stall, sint at);

   /** @brief Adds @p line to the log, unless it repeats the last one. */
   void log(const String& line);

   /** @brief Shows the view's state, address, title and problems, and offers a restart when the page stalls. */
   void refresh();

   /** @brief Loads the address typed in the bar. */
   void go();

   /** @brief Runs the Script box in the page and logs its answer; @p self is this playground's own handle. */
   void runScript(SafePointer<Playground> self);

   /** @brief Opens a framework menu over the page; @p self is this playground's own handle. */
   void openMenu(SafePointer<Playground> self);

   /** @brief Opens a real message dialog, which must stand above the page. */
   void openDialog();

   /** @brief Moves the keyboard into the page. */
   void focusPage();

   /** @brief Moves the keyboard back to the address bar. */
   void focusAddress();

private:
   /** @brief The name of @p state, as the state line shows it. */
   static String stateName(BrowserEngineState state);

   /** @brief Waits for a dialog's answer off the UI thread and hands it back to the UI thread. */
   static void whenAnswered(CompletableFuture<DialogResult> pending, Function<void(DialogResult)> then);

   /** @brief An address as typed: a bare host means https, and an `about:` or `data:` address is kept as it is. */
   static String addressFrom(const String& typed);

   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_PLAYGROUND_HPP
