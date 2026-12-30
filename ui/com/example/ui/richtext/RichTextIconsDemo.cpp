// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the rich text formatting icons and the editor's placeholder.
//
// The toolkit draws its formatting glyphs from SVG in currentColor, under
// names RichTextIcons gives: a toolbar of commands that each carry one drives
// the editor, and the gallery below shows every glyph with its name. The
// editor starts empty, so its placeholder says what it is for; type and it
// goes, clear the document and it comes back. Switch the theme and every glyph
// follows the ink; replace the bold glyph by registering its name and every
// place that draws it changes at once.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::svg;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::richtext {

/** @brief Shows the rich text toolbar glyphs and how an application replaces one. */
class RichTextIconsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Rich text icons"_s);

      shell->setSubtitle("formatting glyphs from SVG, and an editor's placeholder"_s);

      // An empty editor says what it is for until the first keystroke.
      SafePointer<RichTextEditor> editor = SafePointer<RichTextEditor>::create();

      editor->setPlaceholder("Write a product description. Select words and use the toolbar to format them."_s);
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(editor));

      scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      // Each command carries its glyph by name; the toolbar shows the glyph, the label names it to a reader.
      SafePointer<ToolBar> tools = SafePointer<ToolBar>::create();
      auto tool = [tools, editor](const String& id, const String& glyph, const String& label,
                                  Function<void(SafePointer<RichTextEditor>)> change) mutable {
                     const Command command = Command(id, Function<void()>([editor, change]() mutable {
               change.apply(editor);
            })).withIcon(Icon::named(glyph));

                     (void)tools->addCommand(command, label);
                  };

      tool("demo.bold"_s, RichTextIcons::BOLD, "Bold"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->toggleBold();
         }));
      tool("demo.italic"_s, RichTextIcons::ITALIC, "Italic"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->toggleItalic();
         }));
      tool("demo.underline"_s, RichTextIcons::UNDERLINE, "Underline"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->toggleUnderline();
         }));
      tool("demo.strike"_s, RichTextIcons::STRIKETHROUGH, "Strikethrough"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->toggleStrike();
         }));
      tool("demo.code"_s, RichTextIcons::CODE, "Inline code"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->toggleCode();
         }));
      tool("demo.superscript"_s, RichTextIcons::SUPERSCRIPT, "Superscript"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->toggleSuperscript();
         }));
      tool("demo.subscript"_s, RichTextIcons::SUBSCRIPT, "Subscript"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->toggleSubscript();
         }));
      tools->addSeparator();
      tool("demo.link"_s, RichTextIcons::LINK, "Insert or edit link"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->editLink();
         }));
      tool("demo.color"_s, RichTextIcons::TEXT_COLOR, "Text colour: red"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->setTextColor(Color::fromArgb(0xffc62828_sui));
         }));
      tool("demo.highlight"_s, RichTextIcons::HIGHLIGHT, "Highlight: yellow"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->setHighlight(Color::fromArgb(0xfffff59d_sui));
         }));
      tool("demo.grow"_s, RichTextIcons::FONT_GROW, "Grow font"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->growFont();
         }));
      tool("demo.shrink"_s, RichTextIcons::FONT_SHRINK, "Shrink font"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->shrinkFont();
         }));
      tools->addSeparator();
      tool("demo.left"_s, RichTextIcons::ALIGN_LEFT, "Align left"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->setAlignment(ParagraphStyle::Alignment::START);
         }));
      tool("demo.center"_s, RichTextIcons::ALIGN_CENTER, "Centre"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->setAlignment(ParagraphStyle::Alignment::CENTER);
         }));
      tool("demo.right"_s, RichTextIcons::ALIGN_RIGHT, "Align right"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->setAlignment(ParagraphStyle::Alignment::END);
         }));
      tool("demo.bullets"_s, RichTextIcons::LIST_BULLETED, "Bulleted list"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->setParagraphKind(ParagraphStyle::Kind::BULLET);
         }));
      tool("demo.numbers"_s, RichTextIcons::LIST_NUMBERED, "Numbered list"_s,
           Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> target) {
            target->setParagraphKind(ParagraphStyle::Kind::NUMBERED);
         }));
      tool("demo.quote"_s, RichTextIcons::QUOTE, "Quote"_s, Function<void(SafePointer<RichTextEditor>)>(
              [](SafePointer<RichTextEditor> target) {
            target->setParagraphKind(ParagraphStyle::Kind::QUOTE);
         }));

      // Clear the document and the placeholder comes back; switch the theme and the glyphs follow the ink.
      // Its caption names the theme a click goes to, from whichever the system started in.
      SafePointer<Button> theme = SafePointer<Button>::create(
         ThemeManager::theme().name().equals("dark"_s) ? "Light theme"_s : "Dark theme"_s);
      // Held weakly: a listener that held its own button strongly would keep it alive forever.
      const WeakPointer<Button> themeButton(theme);

      (void)theme->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                       [themeButton](SafePointer<Event>) {
            const sbool dark = ThemeManager::theme().name().equals("dark"_s);

            ThemeManager::setMode(dark ? ThemeMode::LIGHT : ThemeMode::DARK);
            if (SafePointer<Button> button = themeButton.lock()) {
               button->setText(dark ? "Dark theme"_s : "Light theme"_s);
            }
         }));
      // The application's own glyph under the built-in name: the toolbar and the gallery change together.
      SafePointer<Button> restyle = SafePointer<Button>::create("Use our own bold glyph"_s);

      (void)restyle->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                         [restyle](SafePointer<Event>) mutable {
            if (IconRegistry::remove(RichTextIcons::BOLD)) {
               restyle->setText("Use our own bold glyph"_s);
            } else {
               IconRegistry::put(RichTextIcons::BOLD, Icon::of(SvgDocument::parse(OWN_BOLD_SVG)));
               restyle->setText("Restore the built-in bold glyph"_s);
            }
         }));
      SafePointer<Row> actions = SafePointer<Row>::create(8.0_sd);

      actions->addChild(SafePointer<Component>(button("Clear document"_s, Function<void()>([editor]() mutable {
            editor->setDocument(RichTextDocument());
         }))));
      actions->addChild(SafePointer<Component>(theme));
      actions->addChild(SafePointer<Component>(restyle));

      // Every glyph by its registered name.
      SafePointer<Label> galleryTitle = SafePointer<Label>::create("Every built-in formatting glyph"_s);

      galleryTitle->setSecondary(true);
      SafePointer<WrapLayout> gallery = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      const Array<String>     names   = galleryNames();

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<Button> shown = SafePointer<Button>::create(
            names[i].substring(IconRegistry::BUILT_IN_PREFIX.length()));   // after "srishti."

         shown->setIcon(Icon::named(names[i]));
         shown->setTooltip(names[i]);
         gallery->addChild(SafePointer<Component>(shown));
      }

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->addChild(SafePointer<Component>(tools));
      body->addChild(SafePointer<Component>(scroller));
      body->addChild(SafePointer<Component>(actions));
      body->addChild(SafePointer<Component>(galleryTitle));
      body->addChild(SafePointer<Component>(gallery));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(980.0_sd, 680.0_sd);
      shell->open();
   }

private:
   // An application's own bold glyph: a filled square with the letter cut out of it.
   static inline const String OWN_BOLD_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
      "<rect x='3' y='3' width='18' height='18' rx='3' fill='currentColor'/>"
      "<path d='M9 7h4a2.5 2.5 0 0 1 0 5H9zM9 12h4.5a2.5 2.5 0 0 1 0 5H9z' fill='none' stroke='white' "
      "stroke-width='2' stroke-linejoin='round'/></svg>");

   /** A button whose action is @p action. */
   static SafePointer<Button> button(const String& caption, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(caption);

      (void)made->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [action](SafePointer<Event>) mutable {
            action.apply();
         }));
      return(made);
   }

   /** Every glyph, with the name a reader sees beside it. */
   static Array<String> galleryNames() {
      return(Array<String>::of(RichTextIcons::BOLD, RichTextIcons::ITALIC, RichTextIcons::UNDERLINE,
                               RichTextIcons::STRIKETHROUGH, RichTextIcons::CODE, RichTextIcons::SUPERSCRIPT,
                               RichTextIcons::SUBSCRIPT, RichTextIcons::LINK, RichTextIcons::TEXT_COLOR,
                               RichTextIcons::HIGHLIGHT, RichTextIcons::FONT_GROW, RichTextIcons::FONT_SHRINK,
                               RichTextIcons::ALIGN_LEFT, RichTextIcons::ALIGN_CENTER, RichTextIcons::ALIGN_RIGHT,
                               RichTextIcons::LIST_BULLETED, RichTextIcons::LIST_NUMBERED, RichTextIcons::QUOTE,
                               RichTextIcons::IMAGE, RichTextIcons::TABLE, RichTextIcons::HORIZONTAL_RULE,
                               RichTextIcons::LINE_SPACING, RichTextIcons::LIST_CHECKLIST,
                               RichTextIcons::INDENT_DECREASE, RichTextIcons::INDENT_INCREASE, RichTextIcons::MORE));
   }
};
} // namespace com::example::ui::richtext

SRISHTI_UI_MAIN(com::example::ui::richtext::RichTextIconsDemo)
