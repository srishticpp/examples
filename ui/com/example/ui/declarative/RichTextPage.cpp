// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: RichTextPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's rich text page: document, resources, registrations, window.
 */
#include "com/example/ui/declarative/RichTextPage.hpp"
#include "com/example/ui/declarative/RichTextController.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::io::ByteArrayInputStream;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::SrishtiWindow;

void RichTextPage::prepareApplication() {
   static const sbool registered = []() {
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size RichTextPage::openingSize() {
   return(Size(1280.0_sd, 720.0_sd));
}

void RichTextPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}

String RichTextPage::notes() {
   return("# Release notes\n\n"
          "The editor's **document** and *editable* flag are bound both ways to the controller. "
          "Type here, format with the toolbar, and watch the log.\n\n"
          "## What changed\n\n"
          "- Rich text components are markup tags\n"
          "- Documents come from `@text/` resources\n"
          "- Styling reaches the ground, the frame and the ink\n\n"
          "> A quotation, to see the toolbar follow the caret.\n\n"
          "## Links and pictures\n\n"
          "Open [the guide](https://example.com/guide) from the context menu. A picture the controller draws:\n\n"
          "![A blue square](pictures/blue)\n"_s);
}

Array<subyte> RichTextPage::resource(const String& name) {
   if (name.equals("samples/field.md"_s)) {
      return(("## Field\n\nA **ready-made** field read from *samples/field.md*, its toolbar the MINIMAL preset.\n"_s)
             .getBytes());
   }
   return(Array<subyte>(null));
}

MarkupLoadOptions RichTextPage::options() {
   return(MarkupLoadOptions().withOpener(MarkupLoadOptions::Opener([](String name) {
         const Array<subyte> bytes = resource(name);

         if (bytes.isNull()) {
            return (SafePointer<InputStream>(null));
         }
         return (SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(bytes)));
      })));
}

String RichTextPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:RichTextController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 15: rich text\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"8\" Column.margin=\"12 16\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "         <Button text=\"Read-only notes\" onAction=\"#toggleEditable\"/>\n"
      "         <Button text=\"Replace notes\" onAction=\"#replaceNotes\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"8\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <Column spacing=\"4\" Row.grow=\"0.6\">\n"
      "            <Label text=\"Outline of the notes\"/>\n"
      "            <RichTextOutlineView s:id=\"outline\" editor=\"$notes\" Column.grow=\"1\"/>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"2\">\n"
      "            <Label text=\"Notes: document and editable bound both ways\"/>\n"
      "            <RichTextToolbar s:id=\"toolbar\" editor=\"$notes\" preset=\"STANDARD\"/>\n"
      "            <ScrollView horizontalPolicy=\"NEVER\" Column.grow=\"1\">\n"
      "               <RichTextEditor s:id=\"notes\" document=\"${notes, twoWay}\" editable=\"${editable, twoWay}\"\n"
      "                               placeholder=\"Write the release notes\" onValueChanged=\"#valueChanged\"\n"
      "                               onSelectionChanged=\"#selectionMoved\" linkOpener=\"#openLink\"\n"
      "                               imageResolver=\"#resolveImage\"/>\n"
      "            </ScrollView>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1.4\">\n"
      "            <Label text=\"Field from @text/samples/field.md\"/>\n"
      "            <SrishtiRichTextEditor s:id=\"field\" toolbarPreset=\"MINIMAL\" rows=\"5\"\n"
      "                                   document=\"@text/samples/field.md\" onValueChanged=\"#valueChanged\"/>\n"
      "            <Label text=\"Empty editor, its placeholder shown\"/>\n"
      "            <RichTextEditor s:id=\"empty\" placeholder=\"Nothing written yet\" Column.grow=\"1\"/>\n"
      "         </Column>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String RichTextPage::styleSheet() {
   // Theme tokens, not fixed colours: a colour chosen against the light theme's ground is unreadable on the dark one.
   return(
      "RichTextEditor { color: var(--info); border-color: var(--info); border-width: 2px; }\n"
      "RichTextToolbar { background-color: #80808024; border-color: var(--accent); border-width: 1px; }\n"
      "RichTextOutlineView { color: var(--success); border-color: var(--success); border-width: 2px; }\n"
      "SrishtiRichTextEditor { color: var(--warning); border-color: var(--warning); border-width: 2px; }\n"
      // A declared colour is the sheet's in every state, so the sheet says what disabled words look like.
      "RichTextEditor:disabled, RichTextOutlineView:disabled, SrishtiRichTextEditor:disabled {\n"
      "   color: var(--disabled-text);\n"
      "}\n"_s);
}
} // namespace com::example::ui::declarative
