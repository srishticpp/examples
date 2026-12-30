// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: WindowsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's windows page: documents, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/WindowsPage.hpp"
#include "com/example/ui/declarative/DialogsController.hpp"
#include "com/example/ui/declarative/WindowsController.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

namespace {
/// The namespaces the page's documents use, and the controller one names.
String header(const String& controller) {
   return("xmlns=\"https://srishticpp.com/ui/markup/1\" xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\" "
          "xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:"_s + controller + "\""_s);
}

/// The namespaces and the controller of a dialog document.
String header() {
   return(header("DialogsController"_s));
}
} // namespace

Size WindowsPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

Size WindowsPage::minimumSize() {
   return(Size(1000.0_sd, 560.0_sd));
}

void WindowsPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window          window  = loaded.window();
   const Rectangle opened  = window.bounds();
   const Size      minimum = minimumSize();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
}

String WindowsPage::document() {
   return(
      "<SrishtiWindow "_s + header("WindowsController"_s) + "\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 6: windows, dialogs and workspaces\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <s:define>\n"
      "      <MessageDialog s:id=\"confirm\" type=\"QUESTION\" title=\"Defined dialog\"\n"
      "                     message=\"This dialog was defined in the page and injected into its controller.\"\n"
      "                     buttons=\"OK CANCEL\" completionHandler=\"#answered\"/>\n"
      "      <Popover s:id=\"help\" maximumWidth=\"260\" hiddenHandler=\"#popoverHidden\">\n"
      "         <Label text=\"A pop-up defined in the page, shown at its button. Escape hides it.\"\n"
      "                overflow=\"WRAP\"/>\n"
      "      </Popover>\n"
      "      <TextArea s:id=\"filesPanel\" text=\"Files\"/>\n"
      "      <TextArea s:id=\"outlinePanel\" text=\"Outline\"/>\n"
      "   </s:define>\n"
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
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Message\" onAction=\"#showMessage\"/>\n"
      "         <Button text=\"Input\" onAction=\"#showInput\"/>\n"
      "         <Button text=\"Dialog\" onAction=\"#showDialog\"/>\n"
      "         <Button text=\"Wizard\" onAction=\"#showWizard\"/>\n"
      "         <Button text=\"Colour\" onAction=\"#showColor\"/>\n"
      "         <Button text=\"Font\" onAction=\"#showFont\"/>\n"
      "         <Button text=\"Progress\" onAction=\"#showProgress\"/>\n"
      "         <Button text=\"Plain window\" onAction=\"#showWindow\"/>\n"
      "         <Button text=\"Toast\" onAction=\"#showToast\"/>\n"
      "         <Button text=\"Defined dialog\" onAction=\"#showDefined\"/>\n"
      "         <Button s:id=\"popoverButton\" text=\"Pop-up\" onAction=\"#showPopover\"/>\n"
      "      </Row>\n"
      "      <Row spacing=\"16\" Column.grow=\"1\">\n"
      "         <Column s:id=\"matrix\" spacing=\"8\" Row.grow=\"1\">\n"
      "            <Row spacing=\"12\" Column.grow=\"1\">\n"
      "               <Column spacing=\"4\" Row.grow=\"1\">\n"
      "                  <Label text=\"MdiArea\" heading=\"true\"/>\n"
      "                  <MdiArea s:id=\"area\" activationListener=\"#activated\" Column.grow=\"1\">\n"
      "                     <MdiArea.windows>\n"
      "                        <MdiSubWindow title=\"Notes\" frame=\"12 12 220 150\" minimumFrameSize=\"140 90\">\n"
      "                           <TextArea text=\"Notes\"/>\n"
      "                        </MdiSubWindow>\n"
      "                        <MdiSubWindow title=\"Log\" frame=\"60 60 220 150\">\n"
      "                           <TextArea text=\"Log\"/>\n"
      "                        </MdiSubWindow>\n"
      "                     </MdiArea.windows>\n"
      "                  </MdiArea>\n"
      "               </Column>\n"
      "               <Column spacing=\"4\" Row.grow=\"1\">\n"
      "                  <Label text=\"DockWorkspace\" heading=\"true\"/>\n"
      "                  <DockWorkspace s:id=\"dock\" Column.grow=\"1\">\n"
      "                     <DockWorkspace.panels>\n"
      "                        <DockPanel s:factory=\"of\" id=\"files\" title=\"Files\" content=\"$filesPanel\"/>\n"
      "                        <DockPanel s:factory=\"ofClosable\" id=\"outline\" title=\"Outline\"\n"
      "                                   content=\"$outlinePanel\"/>\n"
      "                     </DockWorkspace.panels>\n"
      "                  </DockWorkspace>\n"
      "               </Column>\n"
      "               <Column spacing=\"4\" Row.grow=\"1\">\n"
      "                  <Label text=\"ToolBarArea\" heading=\"true\"/>\n"
      "                  <ToolBarArea s:id=\"bars\" Column.grow=\"1\"><TextArea text=\"Editor\"/></ToolBarArea>\n"
      "               </Column>\n"
      "            </Row>\n"
      "         </Column>\n"
      "      </Row>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String WindowsPage::dialogDocument(const String& tag) {
   if (tag.equals("MessageDialog"_s)) {
      return("<MessageDialog "_s + header() + " type=\"WARNING\" title=\"Quit\" "
             "message=\"Discard unsaved changes?\" details=\"Report.sdoc; Notes.sdoc\" "
             "buttons=\"YES NO CANCEL\" completionHandler=\"#answered\"/>"_s);
   }
   if (tag.equals("InputDialog"_s)) {
      return("<InputDialog "_s + header() + " title=\"Theme\" labelText=\"Theme:\" mode=\"ITEM\" "
             "items=\"Light; Dark; High contrast\" selectedIndex=\"1\" completionHandler=\"#inputAnswered\"/>"_s);
   }
   if (tag.equals("Dialog"_s)) {
      return("<Dialog "_s + header() + " title=\"Export\" resizable=\"true\" completionHandler=\"#answered\">"
             "<Dialog.actions>"
             "<DialogAction s:factory=\"ofCancel\" id=\"cancel\" text=\"Cancel\"/>"
             "<DialogAction s:factory=\"ofDefault\" id=\"export\" text=\"Export\"/>"
             "</Dialog.actions>"
             "<Column spacing=\"8\"><Label text=\"Export all 40 pages?\"/>"
             "<CheckBox text=\"Include comments\"/></Column></Dialog>"_s);
   }
   if (tag.equals("Wizard"_s)) {
      return("<Wizard "_s + header() + " title=\"Set up sync\" pageChangeHandler=\"#pageTurned\" "
             "completionHandler=\"#answered\">"
             "<s:define><Column s:id=\"account\" spacing=\"8\"><TextField placeholder=\"Email\"/></Column>"
             "<Label s:id=\"done\" text=\"Sync is ready.\"/></s:define>"
             "<Wizard.pages>"
             "<WizardPage s:factory=\"withSubtitle\" title=\"Account\" content=\"$account\" subtitle=\"Who you are\"/>"
             "<WizardPage s:factory=\"of\" title=\"Done\" content=\"$done\"/>"
             "</Wizard.pages></Wizard>"_s);
   }
   if (tag.equals("ColorDialog"_s)) {
      return("<ColorDialog "_s + header() + " title=\"Highlight\" selectedColor=\"#ffcc00\" "
             "completionHandler=\"#colorAnswered\"/>"_s);
   }
   if (tag.equals("FontDialog"_s)) {
      return("<FontDialog "_s + header() + " title=\"Heading font\" selectedFont=\"bold 16 serif\" "
             "completionHandler=\"#fontAnswered\"/>"_s);
   }
   if (tag.equals("Window"_s)) {
      // A plain window, not a dialog: its own title, size limits and appearance, and one content.
      return("<Window "_s + header() + " title=\"A plain window\" bounds=\"120 120 420 220\" "
             "minimumSize=\"320 160\" resizable=\"true\" appearance=\"SYSTEM\">"
             "<Column><Column spacing=\"8\" Column.margin=\"16\"><Label text=\"A Window tag at the root of a "
             "document\" heading=\"true\"/><Label text=\"Its title, bounds and limits are its attributes.\" "
             "secondary=\"true\"/></Column></Column></Window>"_s);
   }
   if (tag.equals("ProgressDialog"_s)) {
      return("<ProgressDialog "_s + header() + " title=\"Exporting\" labelText=\"Pages\" minimum=\"0\" "
             "maximum=\"40\" value=\"12\" autoClose=\"false\" completionHandler=\"#answered\"/>"_s);
   }
   if (tag.equals("Toast"_s)) {
      return("<Toast "_s + header() + " message=\"Loaded from a document of its own\" actionText=\"Undo\" "
             "duration=\"4s\" onAction=\"#acted\"/>"_s);
   }
   throw IllegalArgumentException(String::format("No dialog document for the tag [tag=\"{}\"]"_s, tag));
}

String WindowsPage::styleSheet() {
   return(
      "MdiArea { background-color: rgba(26, 115, 232, 0.16); }\n"
      "MdiSubWindow { border-color: #1a73e8; accent-color: #1e8e3e; }\n"
      "DockWorkspace { accent-color: #1e8e3e; }\n"
      "Popover { border-color: #e37400; }\n"_s);
}
} // namespace com::example::ui::declarative
