// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the three views that show a document rather than a control.
//
// MarkdownView takes Markdown and lays it out. HtmlView takes a fragment of
// HTML and does the same, with no loader and no scripting -- what a help page
// or a formatted report wants. WebView is the one with pages: it has an
// address, a history, links that can be followed, and a loader the application
// supplies, so a whole documentation set can be browsed without a browser.
//
// One tab each, and the same document written three ways, so the difference
// between them is the difference between the views.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::documents {

/** @brief Shows the three views that display a document rather than a control. */
class DocumentViewsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Documents"_s);

      shell->setSubtitle("MarkdownView, HtmlView, and the WebView with pages in it"_s);

      SafePointer<TabView> tabs = SafePointer<TabView>::create();

      tabs->setLayoutParameters(tabs->layoutParameters().withGrow(1.0_sd)
                                .withMargin(Insets(12.0_sd)));
      tabs->addTab(Tab("markdown"_s, "MarkdownView"_s, markdown(shell)));
      tabs->addTab(Tab("html"_s, "HtmlView"_s, html(shell)));
      tabs->addTab(Tab("web"_s, "WebView"_s, web(shell)));
      shell->setContent(tabs);
      shell->setStatusText("Three views of one document: written, formatted, and "
                           "browsed"_s);
      shell->setCentredBounds(980.0_sd, 780.0_sd);
      shell->open();
   }

private:
   /** @brief Markdown as it is written, laid out as it reads. */
   static SafePointer<Component> markdown(SafePointer<SrishtiWindow> shell) {
      SafePointer<MarkdownView> view = SafePointer<MarkdownView>::create();

      // GitHub's extensions on top of CommonMark -- tables, task lists, struck
      // text -- which is what most Markdown in the wild is written in.
      view->setDialect(MarkdownDialect::GITHUB_FLAVORED);
      view->setFindEnabled(true);
      view->setText(
         "# Licence terms\n\n"
         "A licence is **signed**, *verified*, and then written out. The terms\n"
         "below are the ones an issuer sets.\n\n"
         "## The term\n\n"
         "| Field | Meaning |\n"
         "| --- | --- |\n"
         "| `validFrom` | The first instant the licence is good for |\n"
         "| `validUntil` | The last one |\n"
         "| `maxMachines` | How many machines may hold it at once |\n\n"
         "## What is checked\n\n"
         "- [x] The signature verifies against the public key\n"
         "- [x] The term has not lapsed\n"
         "- [ ] ~~The machine count is enforced offline~~\n\n"
         "> Times are stored and signed in UTC (RFC 3339).\n\n"
         "```json\n"
         "{ \"validUntil\": \"2027-08-22T23:59:00Z\", \"maxMachines\": 5 }\n"
         "```\n\n"
         "The find bar is on: press the primary key with F over this view.\n"_s);
      SafePointer<Row> dialect = SafePointer<Row>::create(8.0_sd);

      dialect->addChild(SafePointer<Label>::create("Dialect"_s));
      dialect->addChild(dialects(shell, view, "GitHub flavoured"_s,
                                 MarkdownDialect::GITHUB_FLAVORED));
      dialect->addChild(dialects(shell, view, "CommonMark only"_s,
                                 MarkdownDialect::COMMON_MARK));
      return(framed(shell, "MarkdownView -- setText, a dialect, and a find bar"_s,
                    SafePointer<Component>(view), SafePointer<Component>(dialect)));
   }

   /** @brief One button that puts the view into a dialect and says so. */
   static SafePointer<Component> dialects(SafePointer<SrishtiWindow> shell,
                                          SafePointer<MarkdownView> view, const String& caption,
                                          MarkdownDialect dialect) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>(
                                        [shell, view, caption, dialect](SafePointer<Event>) mutable {
            view->setDialect(dialect);
            shell->setStatusText("Markdown dialect: "_s + caption);
         }));
      return(button);
   }

   /** @brief A fragment of HTML, laid out with no loader and no scripting. */
   static SafePointer<Component> html(SafePointer<SrishtiWindow> shell) {
      SafePointer<HtmlView> view = SafePointer<HtmlView>::create();

      view->setHtml(
         "<h1>Licence terms</h1>"
         "<p>A licence is <b>signed</b>, <i>verified</i>, and then written out.</p>"
         "<h2>The term</h2>"
         "<table>"
         "<tr><th>Field</th><th>Meaning</th></tr>"
         "<tr><td><code>validFrom</code></td><td>The first instant it is good for</td></tr>"
         "<tr><td><code>validUntil</code></td><td>The last one</td></tr>"
         "<tr><td><code>maxMachines</code></td><td>How many machines may hold it</td></tr>"
         "</table>"
         "<h2>What is checked</h2>"
         "<ul>"
         "<li>The signature verifies against the public key</li>"
         "<li>The term has not lapsed</li>"
         "</ul>"
         "<p style=\"color:#8a6d00\">Times are stored and signed in UTC (RFC 3339).</p>"
         "<pre>{ \"validUntil\": \"2027-08-22T23:59:00Z\" }</pre>"_s);

      SafePointer<Row> scale = SafePointer<Row>::create(8.0_sd);

      scale->addChild(SafePointer<Label>::create("Text scale"_s));
      scale->addChild(scaler(shell, "Smaller"_s, 0.9_sd,
                             Function<void(sdouble)>([view](sdouble value) mutable {
            view->setTextScale(value);
         })));
      scale->addChild(scaler(shell, "Normal"_s, 1.0_sd,
                             Function<void(sdouble)>([view](sdouble value) mutable {
            view->setTextScale(value);
         })));
      scale->addChild(scaler(shell, "Larger"_s, 1.3_sd,
                             Function<void(sdouble)>([view](sdouble value) mutable {
            view->setTextScale(value);
         })));
      return(framed(shell, "HtmlView -- a fragment, taken as given, with no loader"_s,
                    SafePointer<Component>(view), SafePointer<Component>(scale)));
   }

   /**
    * @brief A page, its address, its history, and the loader behind its links.
    *
    * @details The loader is the whole of the difference: a WebView asks for a
    * page and the application answers, so a documentation set that lives in
    * memory, in a jar, or behind an HTTP client is browsed the same way.
    */
   static SafePointer<Component> web(SafePointer<SrishtiWindow> shell) {
      SafePointer<WebView> view = SafePointer<WebView>::create();

      view->setFindEnabled(true);
      view->setPageLoader(Function<void(WebPageRequest, Function<void(WebPageReply)>)>(
                             [](WebPageRequest request, Function<void(WebPageReply)> deliver) mutable {
            const String href = request.href();

            if (href.equals("terms"_s)) {
               deliver.apply(WebPageReply::page(href, page("The term"_s,
                                                           "<p>A term runs from one instant to another, and both are signed.</p>"
                                                           "<p><a href=\"home\">Back to the licence</a> &middot; "
                                                           "<a href=\"checks\">What is checked</a></p>"_s)));
               return;
            }
            if (href.equals("checks"_s)) {
               deliver.apply(WebPageReply::page(href, page("What is checked"_s,
                                                           "<ul><li>The signature verifies</li><li>The term has not lapsed</li></ul>"
                                                           "<p><a href=\"home\">Back to the licence</a></p>"_s)));
               return;
            }
            if (href.equals("home"_s)) {
               deliver.apply(WebPageReply::page(href, home()));
               return;
            }
            // Anything else is a page this application does not have, which is
            // a failure the view shows rather than a silence it hangs on.
            deliver.apply(WebPageReply::failure(href, "No such page: "_s + href));
         }));
      view->loadHtml(home(), "home"_s);

      SafePointer<Row>    bar     = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> back    = SafePointer<Button>::create("Back"_s);
      SafePointer<Button> forward = SafePointer<Button>::create("Forward"_s);
      SafePointer<Button> reload  = SafePointer<Button>::create("Reload"_s);

      (void)back->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([view](SafePointer<Event>) mutable {
            view->goBack();
         }));
      (void)forward->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([view](SafePointer<Event>) mutable {
            view->goForward();
         }));
      (void)reload->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([view](SafePointer<Event>) mutable {
            view->reload();
         }));

      // Where the view is, said by the view: an address bar that guessed would
      // be wrong the moment a link was followed.
      view->setNavigationAction(Function<void()>([shell, view, back, forward]() mutable {
            back->setEnabled(view->canGoBack());
            forward->setEnabled(view->canGoForward());
            shell->setStatusText(String::format(
                                    "{}  --  {}{}"_s,
                                    view->title(), view->url(), (view->isLoading() ? "  (loading)"_s : String::EMPTY)));
         }));
      back->setEnabled(false);
      forward->setEnabled(false);
      bar->addChild(back);
      bar->addChild(forward);
      bar->addChild(reload);
      bar->addChild(SafePointer<Label>::create("Follow the links in the page"_s));
      return(framed(shell, "WebView -- pages, history, and a loader you supply"_s,
                    SafePointer<Component>(view), SafePointer<Component>(bar)));
   }

   static String home() {
      return(page("Licence terms"_s,
                  "<p>A licence is <b>signed</b>, <i>verified</i>, and then written out.</p>"
                  "<p>Read on:</p>"
                  "<ul>"
                  "<li><a href=\"terms\">The term</a></li>"
                  "<li><a href=\"checks\">What is checked</a></li>"
                  "<li><a href=\"missing\">A page that is not here</a></li>"
                  "</ul>"_s));
   }

   static String page(const String& title, const String& body) {
      return(String::format("<title>{}</title><h1>{}</h1>{}"_s, title, title, body));
   }

   /** @brief One tab: what the view is, the view itself, and its own controls. */
   static SafePointer<Component> framed(SafePointer<SrishtiWindow> shell, const String& said,
                                        SafePointer<Component> view,
                                        SafePointer<Component> controls) {
      SafePointer<Column> column  = SafePointer<Column>::create(10.0_sd);
      SafePointer<Label>  caption = SafePointer<Label>::create(said);

      caption->setSecondary(true);
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd)
                                  .withMargin(Insets(12.0_sd)));
      column->addChild(caption);
      column->addChild(controls);

      // The document scrolls; the caption and the controls above it do not.
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(view);

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      scroll->setLayoutParameters(scroll->layoutParameters().withGrow(1.0_sd));
      column->addChild(scroll);
      (void)shell;
      return(column);
   }

   static SafePointer<Component> scaler(SafePointer<SrishtiWindow> shell, const String& caption,
                                        sdouble scale, Function<void(sdouble)> apply) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      auto onPressed = Function<void(SafePointer<Event>)>([shell, caption, scale, apply](SafePointer<Event>) mutable {
            apply.apply(scale);
            shell->setStatusText("Text scale: "_s + caption);
         });

      (void)button->addEventListener(EventType::ACTION, onPressed);
      return(button);
   }
};
} // namespace com::example::ui::documents

SRISHTI_UI_MAIN(com::example::ui::documents::DocumentViewsDemo)
