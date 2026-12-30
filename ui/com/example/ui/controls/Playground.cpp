// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of Playground; Playground.hpp says what it is for.
#include "com/example/ui/controls/Playground.hpp"

#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/time/Duration.hpp"

namespace com::example::ui::controls {

struct Playground::Data {
   SafePointer<SrishtiWindow> dShell;
   SafePointer<BrowserView>   dView;
   SafePointer<TextField>     dAddress;
   SafePointer<TextArea>      dScript;
   SafePointer<TextArea>      dLog;
   SafePointer<Label>         dState;
   SafePointer<Label>         dUrl;
   SafePointer<Label>         dTitle;
   SafePointer<Label>         dFlags;
   SafePointer<Label>         dError;
   SafePointer<Button>        dBack;
   SafePointer<Button>        dForward;
   String                     dLastLine = String::EMPTY;
   String                     dLastUrl  = String::EMPTY;
   // Whether the reader has been asked about the page stopping, so one stall opens one dialog.
   sbool                      dAskedRestart = false;
   // Numbers the stalls: a page that answers again moves it on, which drops a "Wait" check left from before.
   // Its own SafePointer, because a pending "Wait" check holds the counter without holding the playground.
   SafePointer<sint>          dStall = SafePointer<sint>::create(0_si);
};

Playground::Playground() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Playground::Playground(snull) : DefaultObject(null), mData(null) {
}

Playground::~Playground() = default;

sbool Playground::isNull() const {
   return(!mData);
}

SafePointer<SrishtiWindow> Playground::getShell() const {
   return(mData->dShell);
}

void Playground::setShell(SafePointer<SrishtiWindow> value) {
   mData->dShell = value;
}

SafePointer<BrowserView> Playground::getView() const {
   return(mData->dView);
}

void Playground::setView(SafePointer<BrowserView> value) {
   mData->dView = value;
}

SafePointer<TextField> Playground::getAddress() const {
   return(mData->dAddress);
}

void Playground::setAddress(SafePointer<TextField> value) {
   mData->dAddress = value;
}

SafePointer<TextArea> Playground::getScript() const {
   return(mData->dScript);
}

void Playground::setScript(SafePointer<TextArea> value) {
   mData->dScript = value;
}

SafePointer<TextArea> Playground::getLog() const {
   return(mData->dLog);
}

void Playground::setLog(SafePointer<TextArea> value) {
   mData->dLog = value;
}

SafePointer<Label> Playground::getState() const {
   return(mData->dState);
}

void Playground::setState(SafePointer<Label> value) {
   mData->dState = value;
}

SafePointer<Label> Playground::getUrl() const {
   return(mData->dUrl);
}

void Playground::setUrl(SafePointer<Label> value) {
   mData->dUrl = value;
}

SafePointer<Label> Playground::getTitle() const {
   return(mData->dTitle);
}

void Playground::setTitle(SafePointer<Label> value) {
   mData->dTitle = value;
}

SafePointer<Label> Playground::getFlags() const {
   return(mData->dFlags);
}

void Playground::setFlags(SafePointer<Label> value) {
   mData->dFlags = value;
}

SafePointer<Label> Playground::getError() const {
   return(mData->dError);
}

void Playground::setError(SafePointer<Label> value) {
   mData->dError = value;
}

SafePointer<Button> Playground::getBack() const {
   return(mData->dBack);
}

void Playground::setBack(SafePointer<Button> value) {
   mData->dBack = value;
}

SafePointer<Button> Playground::getForward() const {
   return(mData->dForward);
}

void Playground::setForward(SafePointer<Button> value) {
   mData->dForward = value;
}

void Playground::askToRestart(WeakPointer<BrowserView> weakView, WeakPointer<SrishtiWindow> weakShell,
                              SafePointer<sint> stall, sint at) {
   SafePointer<BrowserView>   view  = weakView.lock();
   SafePointer<SrishtiWindow> shell = weakShell.lock();

   if (!view || !shell || stall.get() != at || view->isResponsive()) {
      return;
   }
   SafePointer<Label> question = SafePointer<Label>::create(
      "The page is not responding. Restart it, or wait for it to answer?"_s);
   Dialog dialog("Page not responding"_s, SafePointer<Component>(question),
                 Array<DialogAction>::of(DialogAction("restart"_s, "Restart page"_s, true, false),
                                         DialogAction("wait"_s, "Wait"_s, false, true)));

   whenAnswered(dialog.show(shell->window()), Function<void(DialogResult)>(
                   [weakView, weakShell, stall, at](DialogResult answer) {
         SafePointer<BrowserView> live = weakView.lock();

         if (!live || live->isResponsive()) {
            return;
         }
         if (answer.actionId().equals("restart"_s)) {
            live->restartPage();
            return;
         }
         EventQueue::current().invokeLater(Function<void()>([weakView, weakShell, stall, at]() {
            askToRestart(weakView, weakShell, stall, at);
         }), Duration::ofSeconds(10_sl));
      }));
}

void Playground::log(const String& line) {
   if (line.equals(mData->dLastLine)) {
      return;
   }
   mData->dLastLine = line;
   mData->dLog->setText(mData->dLog->text() + line + "\n"_s);
}

void Playground::refresh() {
   const String state = stateName(mData->dView->engineState());

   mData->dState->setText("Engine: "_s + state);
   mData->dUrl->setText("Address: "_s + mData->dView->url());
   mData->dTitle->setText("Title: "_s + mData->dView->title());
   mData->dFlags->setText(String::format("Loading: {}   Back: {}   Forward: {}   Responsive: {}"_s,
                                         mData->dView->isLoading(), mData->dView->canGoBack(),
                                         mData->dView->canGoForward(), mData->dView->isResponsive()));
   // A page that stopped answering takes no clicks and no reload; "Restart page" brings it back.
   const String stuck   = mData->dView->isResponsive() ? String::EMPTY : "the page stopped responding; Restart page"_s;
   const String failure = !mData->dView->failureReason().isEmpty() ? mData->dView->failureReason() :
                          !stuck.isEmpty() ? stuck : mData->dView->navigationError();

   mData->dError->setText("Problem: "_s + (failure.isEmpty() ? "none"_s : failure));
   if (!mData->dView->isResponsive() && !mData->dAskedRestart) {
      mData->dAskedRestart = true;
      ++mData->dStall.get();
      askToRestart(WeakPointer<BrowserView>(mData->dView), WeakPointer<SrishtiWindow>(mData->dShell),
                   mData->dStall, mData->dStall.get());
   } else if (mData->dView->isResponsive() && mData->dAskedRestart) {
      mData->dAskedRestart = false;
      ++mData->dStall.get();
   }
   mData->dBack->setEnabled(mData->dView->canGoBack());
   mData->dForward->setEnabled(mData->dView->canGoForward());
   // Only a change: what is being typed in the bar must not be overwritten.
   if (!mData->dView->url().equals(mData->dLastUrl)) {
      mData->dLastUrl = mData->dView->url();
      mData->dAddress->setText(mData->dLastUrl);
   }
   mData->dShell->setStatusText(failure.isEmpty() ? state : failure);
   const String where  = mData->dView->isLoading() ? " loading "_s : " at "_s;
   const String reason = failure.isEmpty() ? String::EMPTY : " -- "_s + failure;

   log(String::format("{}{}{}{}"_s, state, where, mData->dView->url(), reason));
}

void Playground::go() {
   const String address = addressFrom(mData->dAddress->text());

   if (!mData->dAddress->text().trim().isEmpty()) {
      mData->dView->load(address);
      refresh();
   }
}

void Playground::runScript(SafePointer<Playground> self) {
   mData->dView->evaluateJavaScript(mData->dScript->text(), Function<void(Result<String, String>)>(
                                       [self](Result<String, String> value) mutable {
         self->log(value.isSuccess() ? "Script: "_s + value.value() : "Script failed: "_s + value.error());
      }));
}

void Playground::openMenu(SafePointer<Playground> self) {
   SafePointer<Menu> menu   = SafePointer<Menu>::create();
   const Point       corner = mData->dView->localToWindow(Point(40.0_sd, 40.0_sd));

   for (sint i = 1_si; i <= 3_si; ++i) {
      const String name = String::format("Menu item {} over the page"_s, i);

      menu->addItem(SafePointer<MenuItem>::create(
                       name, Command(String::format("playground.item{}"_s, i), Function<void()>([self, name]() mutable {
            self->log("Chose: "_s + name);
         }))));
   }
   menu->show(mData->dShell->window(), corner);
}

void Playground::openDialog() {
   (void)MessageDialog::show(mData->dShell->window(), MessageType::INFORMATION, "A real dialog"_s,
                             Array<String>::of("This window must stand above the page."_s));
}

void Playground::focusPage() {
   (void)mData->dShell->window().focusManager().requestFocus(SafePointer<Component>(mData->dView));
}

void Playground::focusAddress() {
   (void)mData->dShell->window().focusManager().requestFocus(SafePointer<Component>(mData->dAddress));
}

String Playground::stateName(BrowserEngineState state) {
   if (state == BrowserEngineState::READY) {
      return("READY"_s);
   }
   return(state == BrowserEngineState::STARTING ? "STARTING"_s : "UNAVAILABLE"_s);
}

void Playground::whenAnswered(CompletableFuture<DialogResult> pending, Function<void(DialogResult)> then) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([pending, then, owner]() mutable {
         DialogResult answer(null);

         try {
            answer = pending.get();
         } catch (const Throwable&) {
            return;      // the dialog could not be shown: there is no answer to hand back
         }
         owner.invokeLater(Function<void()>([then, answer]() mutable {
            then.apply(answer);
         }));
      });

   waiting->start();
   waiting->detach();
}

String Playground::addressFrom(const String& typed) {
   const String trimmed = typed.trim();
   const sbool  whole   = trimmed.contains("://"_s) || trimmed.startsWith("about:"_s) || trimmed.startsWith("data:"_s);

   return(whole ? trimmed : "https://"_s + trimmed);
}
} // namespace com::example::ui::controls
