// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DocumentsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's text and document views page: document, resources, registrations, window.
 */

#include "com/example/ui/declarative/DocumentsPage.hpp"
#include "com/example/ui/declarative/DocumentsController.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/BrowserView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::io::ByteArrayInputStream;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::BrowserView;
using com::srishticpp::ui::control::SrishtiWindow;

namespace {
/** A one-page PDF, its cross-reference table counted as it is written. */
Array<subyte> pdf() {
   const String        content("BT /F1 28 Tf 40 130 Td (Batch 12) Tj /F1 16 Tf 0 -40 Td (A PDF resource) Tj ET"_s);
   const Array<String> objects = Array<String>::of(
      "<< /Type /Catalog /Pages 2 0 R >>"_s,
      "<< /Type /Pages /Kids [3 0 R] /Count 1 >>"_s,
      "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 360 220] /Contents 4 0 R "
      "/Resources << /Font << /F1 5 0 R >> >> >>"_s,
      String::format("<< /Length {} >>\nstream\n{}\nendstream"_s, content.length(), content),
      "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>"_s);
   StringBuilder      text;
   DynamicArray<sint> offsets;

   text.append("%PDF-1.4\n"_s);
   for (sint i = 0_si; i < objects.length(); ++i) {
      offsets.add(text.length());
      text.append(String::format("{} 0 obj\n{}\nendobj\n"_s, i + 1_si, objects[i]));
   }
   const sint table = text.length();

   text.append(String::format("xref\n0 {}\n0000000000 65535 f \n"_s, objects.length() + 1_si));
   for (sint i = 0_si; i < offsets.size(); ++i) {
      text.append(String::format("{:010d} 00000 n \n"_s, offsets[i]));
   }
   text.append(String::format("trailer\n<< /Size {} /Root 1 0 R >>\nstartxref\n{}\n%%EOF\n"_s,
                              objects.length() + 1_si, table));
   return(text.toString().getBytes());
}
} // namespace

void DocumentsPage::prepareApplication() {
   static const sbool registered = []() {
                                      // A browser view keeps its pages' cookies for the application, by its name.
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size DocumentsPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

void DocumentsPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   // Where the page keeps its cookies is the application's choice, never a document's: set before the engine starts.
   loaded.lookup<BrowserView>("browser"_s)->setPrivate(true);
   loaded.show();
}

Array<subyte> DocumentsPage::resource(const String& name) {
   if (name.equals("docs/guide.md"_s)) {
      return(("## Markdown from a resource\n\nRead through the load's **opener**, as UTF-8. "
              "A [link](https://example.com/guide) goes to the controller.\n\n- one\n- two\n"_s).getBytes());
   }
   if (name.equals("art/badge.svg"_s)) {
      return(("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"120\" height=\"80\" viewBox=\"0 0 120 80\">"
              "<rect x=\"4\" y=\"4\" width=\"112\" height=\"72\" rx=\"12\" fill=\"#3d7ab8\"/>"
              "<circle cx=\"40\" cy=\"40\" r=\"18\" fill=\"#f2c14e\"/>"
              "<rect x=\"66\" y=\"30\" width=\"36\" height=\"20\" rx=\"4\" fill=\"#ffffff\"/></svg>"_s).getBytes());
   }
   if (name.equals("docs/sample.pdf"_s)) {
      return(pdf());
   }
   return(Array<subyte>(null));
}

MarkupLoadOptions DocumentsPage::options() {
   return(MarkupLoadOptions().withOpener(MarkupLoadOptions::Opener([](String name) {
         const Array<subyte> bytes = resource(name);

         if (bytes.isNull()) {
            return (SafePointer<InputStream>(null));
         }
         return (SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(bytes)));
      })));
}

String DocumentsPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:DocumentsController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 12: text and document views\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"10\" Column.margin=\"12 16\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" Column.grow=\"1\">\n"
      "      <Row spacing=\"12\" Column.grow=\"1\">\n"
      "         <SplitView orientation=\"VERTICAL\" Row.grow=\"3\">\n"
      // The bound code view is the pane the page is about, so it takes twice a share: four panes of one share each
      // left it under 60 pixels where text stands taller than on Windows.
      "            <Column spacing=\"4\" SplitView.weight=\"2\">\n"
      "               <Label text=\"Code, bound both ways\"/>\n"
      "               <CodeView s:id=\"code\" styleClass=\"framed\" text=\"${code, twoWay}\" language=\"JSON\"\n"
      "                         editable=\"true\"\n"
      "                         foldingEnabled=\"true\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\">\n"
      "               <Label text=\"Wide code, unwrapped: opens at its line starts\"/>\n"
      "               <ScrollView s:id=\"wideScroll\" Column.grow=\"1\">\n"
      "                  <CodeView s:id=\"wideCode\" lineWrapped=\"false\" lineNumbered=\"true\" language=\"JSON\"\n"
      "                            editable=\"true\"\n"
      "                            text=\"{ &quot;first&quot;: &quot;the start of a line far wider than its pane, "
      "so it scrolls sideways&quot;, &quot;last&quot;: &quot;its end&quot; }&#10;"
      "{ &quot;second&quot;: 2 }\"/>\n"
      "               </ScrollView>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\">\n"
      "               <Label text=\"Diff, the right side bound both ways\"/>\n"
      "               <DiffView s:id=\"diff\" originalText=\"keep&#10;old line&#10;same&#10;\"\n"
      "                         modifiedText=\"${draft, twoWay}\" rightEditable=\"true\" language=\"PLAIN_TEXT\"\n"
      "                         Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\">\n"
      "               <Row spacing=\"8\">\n"
      "                  <Label text=\"Log\" Row.grow=\"1\"/>\n"
      "                  <Button text=\"Append a line\" onAction=\"#appendLine\"/>\n"
      "               </Row>\n"
      "               <LogView s:id=\"trace\" maximumLines=\"200\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "         </SplitView>\n"
      "         <ScrollView s:id=\"readingScroll\" horizontalPolicy=\"NEVER\" Row.grow=\"3\">\n"
      "            <Column spacing=\"6\">\n"
      "               <Label text=\"Markdown from @text/docs/guide.md\"/>\n"
      "               <MarkdownView s:id=\"markdown\" text=\"@text/docs/guide.md\" linkAction=\"#followLink\"/>\n"
      "               <Label text=\"HTML\"/>\n"
      "               <HtmlView s:id=\"html\" html=\"&lt;p&gt;An &lt;b&gt;HTML&lt;/b&gt; fragment with "
      "&lt;i&gt;inline&lt;/i&gt; styles.&lt;/p&gt;\"/>\n"
      "               <Row spacing=\"8\">\n"
      "                  <Column spacing=\"6\" Row.grow=\"1\">\n"
      "                     <Label text=\"Formula and prose with formulas\"/>\n"
      "                     <MathView s:id=\"formula\" latex=\"x = \\frac{-b \\pm \\sqrt{b^2 - 4ac}}{2a}\"\n"
      "                               displayMode=\"true\"/>\n"
      "                     <MathTextView s:id=\"prose\"\n"
      "                                   text=\"A circle's area is $\\pi r^2$, its edge $2\\pi r$.\"/>\n"
      "                  </Column>\n"
      "                  <Column spacing=\"6\">\n"
      "                     <Label text=\"SVG: art/badge.svg\"/>\n"
      "                     <SvgView s:id=\"badge\" document=\"@svg/art/badge.svg\" scaleMode=\"FIT\"/>\n"
      "                  </Column>\n"
      "               </Row>\n"
      "            </Column>\n"
      "         </ScrollView>\n"
      "         <SplitView orientation=\"VERTICAL\" Row.grow=\"3\">\n"
      "            <Column spacing=\"4\">\n"
      "               <Row spacing=\"8\">\n"
      "                  <Label text=\"${address}\" Row.grow=\"1\"/>\n"
      "                  <Button text=\"Second page\" onAction=\"#secondPage\"/>\n"
      "               </Row>\n"
      "               <WebView s:id=\"web\" url=\"${address, twoWay}\" pageLoader=\"#loadPage\"\n"
      "                        navigationAction=\"#navigated\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\" SplitView.weight=\"2\">\n"
      "               <Label text=\"PDF from @data/docs/sample.pdf, zoom bound both ways\"/>\n"
      "               <PdfViewer s:id=\"pdf\" document=\"@data/docs/sample.pdf\" zoom=\"${zoom, twoWay}\"\n"
      "                          navigationVisible=\"false\"\n"
      "                          externalLinkHandler=\"#followLink\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\">\n"
      "               <Label text=\"Browser view\"/>\n"
      "               <BrowserView s:id=\"browser\" changeAction=\"#browserChanged\"\n"
      "                            url=\"data:text/html,&lt;h3&gt;A browser view&lt;/h3&gt;\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "         </SplitView>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String DocumentsPage::styleSheet() {
   return(
      "CodeView.framed { border-color: #7cb342; border-width: 2px; }\n"
      "DiffView { border-color: #fb8c00; border-width: 2px; }\n"
      "MarkdownView, HtmlView, MathTextView { border-color: #1e88e5; border-width: 1px; }\n"
      "MathView { color: #9c64d6; }\n"
      "SvgView { background-color: #808080; border-color: #9c64d6; border-width: 2px; }\n"
      "WebView, PdfViewer { border-color: #00897b; border-width: 2px; }\n"_s);
}
} // namespace com::example::ui::declarative
