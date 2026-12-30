// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DocumentsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's text and document views page.
 */
#include "com/example/ui/declarative/DocumentsController.hpp"
#include "com/example/ui/declarative/DocumentsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/CodeView.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::CodeView;

namespace {
const String FIRST_CODE    = "{\n  \"name\": \"playground\",\n  \"views\": 12,\n  \"ready\": true\n}"_s;
const String FIRST_DRAFT   = "keep\nnew line\nsame\n"_s;
const String FIRST_ADDRESS = "app:/home"_s;
} // namespace

struct DocumentsController::Data {
   Property<String>              dCode { FIRST_CODE };
   Property<String>              dDraft { FIRST_DRAFT };
   Property<String>              dAddress { FIRST_ADDRESS };
   Property<sdouble>             dZoom { 0.75_sd };
   WeakPointer<LogView>          dTrace;
   WeakPointer<ScrollView>       dWideScroll;
   /// The wide code's text as the page wrote it, which Reset puts back after the reader has typed in it.
   String                        dWideText;
   sint                          dLines = 0_si;
   /// The log's observers of the sources, which reach this controller: closed when it goes, since a view bound to a
   /// source holds the source after the controller.
   DynamicArray<PropertyBinding> dObservers;
};

DocumentsController::DocumentsController() : PlaygroundBench(DocumentsPage::styleSheet()),
   mData(SafePointer<Data>::create()) {
   // A change the reader makes reaches the log through the bound source, which has it before the view's event.
   mData->dObservers.add(mData->dCode.observe(Function<void(String)>([this](String value) {
         append(String::format("Code: {} characters"_s, value.length()));
      })));
   mData->dObservers.add(mData->dDraft.observe(Function<void(String)>([this](String value) {
         append(String::format("Draft: {} characters"_s, value.length()));
      })));
   mData->dObservers.add(mData->dAddress.observe(Function<void(String)>([this](String value) {
         append("Address: "_s + value);
      })));
   mData->dObservers.add(mData->dZoom.observe(Function<void(sdouble)>([this](sdouble value) {
         append(String::format("Zoom: {:.2f}"_s, value));
      })));
}

DocumentsController::~DocumentsController() {
   for (sint i = 0_si; i < mData->dObservers.size(); ++i) {
      mData->dObservers[i].unbind();
   }
}

Property<String> DocumentsController::codeProperty() {
   return(mData->dCode);
}

Property<String> DocumentsController::draftProperty() {
   return(mData->dDraft);
}

Property<String> DocumentsController::addressProperty() {
   return(mData->dAddress);
}

Property<sdouble> DocumentsController::zoomProperty() {
   return(mData->dZoom);
}

SafePointer<LogView> DocumentsController::trace() const {
   return(mData->dTrace.lock());
}

void DocumentsController::setTrace(SafePointer<LogView> value) {
   mData->dTrace = WeakPointer<LogView>(value);
}

SafePointer<ScrollView> DocumentsController::wideScroll() const {
   return(mData->dWideScroll.lock());
}

void DocumentsController::setWideScroll(SafePointer<ScrollView> value) {
   mData->dWideScroll = WeakPointer<ScrollView>(value);
   SafePointer<CodeView> code = value ? Class::tryCast<CodeView>(value->content()) : SafePointer<CodeView>(null);

   mData->dWideText = code ? code->text() : String::EMPTY;
}

void DocumentsController::loadPage(WebPageRequest request, Function<void(WebPageReply)> deliver) {
   const String href = request.href();

   append("Page asked: "_s + href);
   if (href.equals("app:/second"_s)) {
      deliver.apply(WebPageReply::page(href, "<title>Second</title><h2>Second page</h2>"
                                       "<p>Served from memory. <a href=\"app:/home\">Back home</a>.</p>"_s));
      return;
   }
   deliver.apply(WebPageReply::page("app:/home"_s, "<title>Home</title><h2>Home</h2>"
                                    "<p>The controller serves this page. "
                                    "<a href=\"app:/second\">Second page</a>.</p>"_s));
}

void DocumentsController::followLink(String href) {
   append("Link: "_s + href);
}

void DocumentsController::navigated() {
   append("Web view navigated"_s);
}

void DocumentsController::browserChanged() {
   append("Browser view changed"_s);
}

void DocumentsController::appendLine() {
   SafePointer<LogView> view = mData->dTrace.lock();

   if (!view) {
      return;
   }
   ++mData->dLines;
   view->append(String::format("[{}] a line the application appended"_s, mData->dLines));
   append("Log view: a line appended"_s);
}

void DocumentsController::secondPage() {
   mData->dAddress.set("app:/second"_s);
}

void DocumentsController::resetValues() {
   mData->dCode.set(FIRST_CODE);
   mData->dDraft.set(FIRST_DRAFT);
   mData->dAddress.set(FIRST_ADDRESS);
   mData->dZoom.set(0.75_sd);
   mData->dLines = 0_si;
   SafePointer<LogView> view = mData->dTrace.lock();

   if (view) {
      view->clear();
   }
   // The wide code back at the start of its lines, which is its left end in either direction: code reads left to
   // right, and its line numbers stand at the edge of what shows however far it is scrolled.
   SafePointer<ScrollView> wide = mData->dWideScroll.lock();

   if (wide) {
      SafePointer<CodeView> code = Class::tryCast<CodeView>(wide->content());

      if (code && !mData->dWideText.isEmpty()) {
         code->setText(mData->dWideText);   // what the reader typed in it goes
      }
      wide->scrollTo(0.0_sd, 0.0_sd);
   }
}
} // namespace com::example::ui::declarative
