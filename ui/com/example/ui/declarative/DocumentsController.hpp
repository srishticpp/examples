// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DocumentsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's text and document views page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/LogView.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/WebPageReply.hpp"
#include "com/srishticpp/ui/control/WebPageRequest.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::LogView;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::WebPageReply;
using com::srishticpp::ui::control::WebPageRequest;
/// @endcond

/**
 * What the documents page binds to: the code, the diff's draft, the web page's address and the PDF's zoom, and the
 * handlers the views call. The web view's pages are served from memory; nothing is fetched.
 */
class DocumentsController : public PlaygroundBench {
public:
   DocumentsController();

   /// Closes the log's observers of the sources.
   ~DocumentsController() override;

   /// The code view's text, both ways.
   Property<String> codeProperty();

   /// The diff's modified side, both ways.
   Property<String> draftProperty();

   /// The web view's address, both ways.
   Property<String> addressProperty();

   /// The PDF viewer's zoom, both ways.
   Property<sdouble> zoomProperty();

   /// The log view the page appends to.
   SafePointer<LogView> trace() const;

   /// Injection point of the log view.
   void setTrace(SafePointer<LogView> value);

   /// The scroll view around the wide, unwrapped code.
   SafePointer<ScrollView> wideScroll() const;

   /// Injection point of the wide code's scroll view, which Reset puts back at its start edge.
   void setWideScroll(SafePointer<ScrollView> value);

   /// The web view's page loader: answers from the page's own pages.
   void loadPage(WebPageRequest request, Function<void(WebPageReply)> deliver);

   /// A link the Markdown or the PDF names, which the page only logs.
   void followLink(String href);

   /// The web view went somewhere.
   void navigated();

   /// The browser view changed.
   void browserChanged();

   /// Appends a line to the log view.
   void appendLine();

   /// Goes to the web view's second page.
   void secondPage();

protected:
   void resetValues() override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSCONTROLLER_HPP
