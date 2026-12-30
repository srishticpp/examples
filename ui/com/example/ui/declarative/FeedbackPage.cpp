// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FeedbackPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's feedback pages: documents, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/FeedbackPage.hpp"
#include "com/example/ui/declarative/FeedbackController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size FeedbackPage::openingSize() {
   return(Size(1280.0_sd, 640.0_sd));
}

Size FeedbackPage::minimumSize() {
   return(Size(1100.0_sd, 560.0_sd));
}

void FeedbackPage::open(const LoadedUi& loaded) {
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

String FeedbackPage::frame(const String& subtitle, const String& matrix) {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\"\n"
      "               s:controller=\"app:FeedbackController\"\n"
      "               title=\"Declarative playground\" subtitle=\""_s + subtitle + "\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"10\" Column.margin=\"12 16\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Change values from code\" onAction=\"#changeValues\"/>\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"10\">\n"_s + matrix +
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String FeedbackPage::document() {
   return(frame("Batch 7: status"_s,
                "         <Grid rowSpacing=\"8\" columnSpacing=\"16\">\n"
                "            <Label text=\"Control\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Avatar\" Grid.row=\"1\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Avatar name=\"Ada Lovelace\" Grid.row=\"1\" Grid.column=\"1\"/>\n"
                "            <Avatar name=\"Grace Hopper\" shape=\"ROUNDED\" Grid.row=\"1\" Grid.column=\"2\"/>\n"
                "            <Avatar name=\"Ada Lovelace\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"3\"/>\n"
                "            <Avatar name=\"Ada Lovelace\" styleClass=\"demo\" Grid.row=\"1\" Grid.column=\"4\"/>\n"
                "            <Avatar name=\"Ada Lovelace\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Badge\" Grid.row=\"2\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Badge text=\"Connected\" kind=\"SUCCESS\" Grid.row=\"2\" Grid.column=\"1\"/>\n"
                "            <Badge text=\"Warning\" kind=\"WARNING\" glyph=\"CROSS\" capsuled=\"false\" Grid.row=\"2\" Grid.column=\"2\"/>\n"
                "            <Badge text=\"Connected\" kind=\"SUCCESS\" glyph=\"TICK\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"3\"/>\n"
                "            <Badge text=\"Connected\" kind=\"SUCCESS\" glyph=\"TICK\" styleClass=\"demo\" Grid.row=\"2\" Grid.column=\"4\"/>\n"
                "            <Badge text=\"Connected\" kind=\"SUCCESS\" glyph=\"TICK\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Progress bar\" Grid.row=\"3\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <ProgressBar maximum=\"100\" value=\"25\" onValueChanged=\"#valueChanged\" Grid.row=\"3\" Grid.column=\"1\"/>\n"
                "            <ProgressBar maximum=\"100\" value=\"${progress}\" Grid.row=\"3\" Grid.column=\"2\"/>\n"
                "            <ProgressBar maximum=\"100\" value=\"60\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"3\"/>\n"
                "            <ProgressBar maximum=\"100\" value=\"60\" styleClass=\"demo\" Grid.row=\"3\" Grid.column=\"4\"/>\n"
                "            <ProgressBar maximum=\"100\" value=\"60\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Indeterminate\" Grid.row=\"4\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <ProgressBar indeterminate=\"true\" Grid.row=\"4\" Grid.column=\"1\"/>\n"
                "            <ProgressBar indeterminate=\"${busy}\" Grid.row=\"4\" Grid.column=\"2\"/>\n"
                "            <ProgressBar indeterminate=\"true\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"3\"/>\n"
                "            <ProgressBar indeterminate=\"true\" styleClass=\"demo\" Grid.row=\"4\" Grid.column=\"4\"/>\n"
                "            <ProgressBar indeterminate=\"true\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Display\" Grid.row=\"5\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <LcdNumber digitCount=\"5\" value=\"1234\" Grid.row=\"5\" Grid.column=\"1\"/>\n"
                "            <LcdNumber digitCount=\"5\" value=\"${count}\" Grid.row=\"5\" Grid.column=\"2\"/>\n"
                "            <LcdNumber digitCount=\"5\" text=\"12:30\" enabled=\"false\" Grid.row=\"5\" Grid.column=\"3\"/>\n"
                "            <LcdNumber digitCount=\"5\" text=\"12:30\" styleClass=\"demo\" Grid.row=\"5\" Grid.column=\"4\"/>\n"
                "            <LcdNumber digitCount=\"5\" text=\"12:30\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"5\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Spinner\" Grid.row=\"6\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Spinner Grid.row=\"6\" Grid.column=\"1\"/>\n"
                "            <Spinner spinning=\"${busy}\" Grid.row=\"6\" Grid.column=\"2\"/>\n"
                "            <Spinner enabled=\"false\" Grid.row=\"6\" Grid.column=\"3\"/>\n"
                "            <Spinner styleClass=\"demo\" Grid.row=\"6\" Grid.column=\"4\"/>\n"
                "            <Spinner styleClass=\"demo\" enabled=\"false\" Grid.row=\"6\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Skeleton\" Grid.row=\"7\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <SkeletonLoader lineCount=\"2\" Grid.row=\"7\" Grid.column=\"1\"><Label text=\"Loaded\"/></SkeletonLoader>\n"
                "            <SkeletonLoader lineCount=\"2\" loading=\"${busy}\" Grid.row=\"7\" Grid.column=\"2\"><Label text=\"Loaded from the source\"/></SkeletonLoader>\n"
                "            <SkeletonLoader lineCount=\"2\" enabled=\"false\" Grid.row=\"7\" Grid.column=\"3\"><Label text=\"Loaded\"/></SkeletonLoader>\n"
                "            <SkeletonLoader lineCount=\"2\" styleClass=\"demo\" Grid.row=\"7\" Grid.column=\"4\"><Label text=\"Loaded\"/></SkeletonLoader>\n"
                "            <SkeletonLoader lineCount=\"2\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"7\" Grid.column=\"5\"><Label text=\"Loaded\"/></SkeletonLoader>\n"
                "         </Grid>\n"_s));
}

String FeedbackPage::noticesDocument() {
   return(frame("Batch 7: notices"_s,
                "         <Grid rowSpacing=\"8\" columnSpacing=\"16\">\n"
                "            <Label text=\"Control\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Banner\" Grid.row=\"1\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Banner message=\"Saved\" kind=\"SUCCESS\" dismissible=\"true\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"1\"><Banner.actions><Button text=\"Undo\"/></Banner.actions></Banner>\n"
                "            <Banner message=\"Disk almost full\" kind=\"WARNING\" visible=\"${busy}\" Grid.row=\"1\" Grid.column=\"2\"/>\n"
                "            <Banner message=\"Saved\" kind=\"SUCCESS\" dismissible=\"true\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"3\"/>\n"
                "            <Banner message=\"Saved\" kind=\"SUCCESS\" dismissible=\"true\" styleClass=\"demo\" Grid.row=\"1\" Grid.column=\"4\"/>\n"
                "            <Banner message=\"Saved\" kind=\"SUCCESS\" dismissible=\"true\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Toast\" Grid.row=\"2\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Toast message=\"Message sent\" actionText=\"Undo\" duration=\"0s\" onAction=\"#acted\" Grid.row=\"2\" Grid.column=\"1\"/>\n"
                "            <Toast message=\"Upload failed\" kind=\"ERROR\" duration=\"0s\" visible=\"${busy}\" Grid.row=\"2\" Grid.column=\"2\"/>\n"
                "            <Toast message=\"Message sent\" actionText=\"Undo\" duration=\"0s\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"3\"/>\n"
                "            <Toast message=\"Message sent\" actionText=\"Undo\" duration=\"0s\" styleClass=\"demo\" Grid.row=\"2\" Grid.column=\"4\"/>\n"
                "            <Toast message=\"Message sent\" actionText=\"Undo\" duration=\"0s\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Empty state\" Grid.row=\"3\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <EmptyState title=\"No messages\" detail=\"New mail appears here.\" Grid.row=\"3\" Grid.column=\"1\"><EmptyState.action><Button text=\"Refresh\" onAction=\"#acted\"/></EmptyState.action></EmptyState>\n"
                "            <EmptyState title=\"Nothing found\" detail=\"Try another search.\" visible=\"${busy}\" Grid.row=\"3\" Grid.column=\"2\"/>\n"
                "            <EmptyState title=\"No messages\" detail=\"New mail appears here.\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"3\"/>\n"
                "            <EmptyState title=\"No messages\" detail=\"New mail appears here.\" styleClass=\"demo\" Grid.row=\"3\" Grid.column=\"4\"/>\n"
                "            <EmptyState title=\"No messages\" detail=\"New mail appears here.\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"5\"/>\n"
                "         </Grid>\n"
                "         <Row><Button text=\"Show the toasts again\" onAction=\"#showToasts\"/></Row>\n"_s));
}

String FeedbackPage::styleSheet() {
   return(
      "Avatar.demo { background-color: #1a73e8; color: #ffffff; }\n"
      "Badge.demo { background-color: rgba(26, 115, 232, 0.12); color: #1a73e8; }\n"
      "ProgressBar.demo { background-color: rgba(26, 115, 232, 0.25); accent-color: #1e8e3e; }\n"
      "Spinner.demo { accent-color: #1e8e3e; }\n"
      "SkeletonLoader.demo { background-color: rgba(26, 115, 232, 0.25); }\n"
      "LcdNumber.demo { color: #1e8e3e; }\n"
      "Banner.demo { background-color: rgba(26, 115, 232, 0.14); border-color: #1a73e8; }\n"
      "Toast.demo { background-color: #202124; border-color: #202124; color: #ffffff; accent-color: #8ab4f8; }\n"
      "EmptyState.demo { color: #1a73e8; }\n"_s);
}
} // namespace com::example::ui::declarative
