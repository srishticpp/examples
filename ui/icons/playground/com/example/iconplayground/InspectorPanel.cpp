// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/InspectorPanel.hpp"

#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconSwatch.hpp"
#include "com/example/iconplayground/PanelParts.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

struct InspectorPanel::Data {
   SafePointer<ScrollView> dScroll;
   SafePointer<IconSwatch> dSwatch;
   SafePointer<Label>      dName;
   SafePointer<Label>      dSource;
   SafePointer<Label>      dResource;
   SafePointer<Label>      dState;
   SafePointer<Label>      dVariants;
   SafePointer<Label>      dOverride;
   SafePointer<Label>      dResolves;
   SafePointer<Label>      dCount;
   SafePointer<Column>     dRows;
   String                  dSelected;
};

namespace {
String sourceText(IconRegistration::Source source) {
   switch (source) {
   case IconRegistration::Source::BUILT_IN: return("the toolkit's built-in glyph"_s);

   case IconRegistration::Source::ICON:     return("an icon in hand"_s);

   case IconRegistration::Source::RESOURCE: return("a resource read through the opener"_s);

   default:                                 return("nothing, for every theme"_s);
   }
}

/// A resource's load state; a dash for a registration that is not one.
String stateText(const IconRegistration& about) {
   if (about.source() != IconRegistration::Source::RESOURCE) {
      return("-"_s);
   }
   return(about.hasFailed() ? "could not be read: drawn as nothing"_s :
          about.isLoaded() ? "read and parsed"_s : "not read yet: it is read when first drawn"_s);
}

String variantsText(const Array<String>& themes) {
   if (themes.length() == 0_si) {
      return("none"_s);
   }
   StringBuilder text;

   for (sint i = 0_si; i < themes.length(); ++i) {
      text.append(i == 0_si ? String::EMPTY : ", "_s).append(themes[i]);
   }
   return(text.toString());
}

/// What the name draws now, under the theme in force -- resolved, so it reads
/// a resource no one has drawn yet: asked only for the selected icon, which
/// the gallery has drawn already.
String resolvesText(const String& name) {
   const Icon   icon  = IconRegistry::resolve(name);
   const String theme = ThemeManager::theme().name();

   return(String::format("{} ({} theme)"_s,
                         icon.isSvg() ? "an SVG document"_s : icon.isStandard() ? "a standard glyph"_s :
                         icon.isImage() ? "an image"_s : "nothing"_s, theme));
}

/// One row of the list: the icon where the registry already holds it, else an
/// empty frame, beside what describe() says.
SafePointer<Component> row(const IconRegistration& about) {
   const sbool unread = about.source() == IconRegistration::Source::RESOURCE && !about.isLoaded();
   // Drawing an unread resource would read it: its row shows an empty frame instead.
   SafePointer<IconSwatch> swatch = SafePointer<IconSwatch>::create(unread ? "demo.none-drawn"_s : about.name(),
                                                                    20.0_sd);
   StringBuilder facts;

   swatch->setLeastRoom(30.0_sd);
   swatch->setFramed(true);
   if (about.resourceName().isNull()) {
      facts.append(sourceText(about.source()));
   } else {
      facts.append("resource "_s).append(about.resourceName()).append(" via the opener: "_s)
      .append(stateText(about));
   }
   if (about.themeVariants().length() > 0_si) {
      facts.append("; variants: "_s).append(variantsText(about.themeVariants()));
   }
   if (about.isOverride()) {
      facts.append("; overrides the built-in glyph"_s);
   }
   SafePointer<Label>  name = SafePointer<Label>::create(about.name());
   SafePointer<Column> text = SafePointer<Column>::create(1.0_sd);
   SafePointer<Row>    line = SafePointer<Row>::create(10.0_sd);

   text->addChild(SafePointer<Component>(name));
   text->addChild(SafePointer<Component>(PanelParts::note(facts.toString())));
   line->addChild(SafePointer<Component>(swatch));
   line->addChild(SafePointer<Component>(text));
   return(SafePointer<Component>(line));
}
} // namespace

InspectorPanel::InspectorPanel() : mData(SafePointer<Data>::create()) {
   mData->dSwatch = SafePointer<IconSwatch>::create("srishti.add"_s, 48.0_sd);
   mData->dSwatch->setLeastRoom(80.0_sd);
   mData->dSwatch->setFramed(true);
   mData->dName     = PanelParts::heading(String::EMPTY);
   mData->dSource   = PanelParts::note(String::EMPTY);
   mData->dResource = PanelParts::note(String::EMPTY);
   mData->dState    = PanelParts::note(String::EMPTY);
   mData->dVariants = PanelParts::note(String::EMPTY);
   mData->dOverride = PanelParts::note(String::EMPTY);
   mData->dResolves = PanelParts::note(String::EMPTY);
   mData->dCount    = PanelParts::heading(String::EMPTY);
   mData->dRows     = SafePointer<Column>::create(8.0_sd);
   SafePointer<Column> facts = SafePointer<Column>::create(3.0_sd);

   facts->addChild(SafePointer<Component>(mData->dName));
   facts->addChild(SafePointer<Component>(mData->dSource));
   facts->addChild(SafePointer<Component>(mData->dResource));
   facts->addChild(SafePointer<Component>(mData->dState));
   facts->addChild(SafePointer<Component>(mData->dVariants));
   facts->addChild(SafePointer<Component>(mData->dOverride));
   facts->addChild(SafePointer<Component>(mData->dResolves));
   facts->setLayoutParameters(facts->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<Row> selected = SafePointer<Row>::create(18.0_sd);

   // Kept square: the facts beside it would otherwise stretch it to their height.
   selected->addChild(PanelParts::natural(SafePointer<Component>(mData->dSwatch)));
   selected->addChild(SafePointer<Component>(facts));

   SafePointer<Column> column = SafePointer<Column>::create(14.0_sd);

   column->addChild(SafePointer<Component>(PanelParts::lines(Array<String>::of(
                                                                "Read with IconRegistry::describe(), which opens and "
                                                                "parses nothing."_s,
                                                                "A resource nobody has drawn says so, and its row "
                                                                "shows an empty frame rather than read it."_s))));
   column->addChild(SafePointer<Component>(PanelParts::heading("Selected icon"_s)));
   column->addChild(SafePointer<Component>(selected));
   column->addChild(SafePointer<Component>(mData->dCount));
   column->addChild(SafePointer<Component>(mData->dRows));
   column->setLayoutParameters(column->layoutParameters().withMargin(Insets(4.0_sd, 4.0_sd, 16.0_sd, 4.0_sd)));
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(column));
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
}

InspectorPanel::InspectorPanel(snull) : Container(null), mData(null) {
}

InspectorPanel::~InspectorPanel() = default;

void InspectorPanel::show(const String& name) {
   name.requireNonNull("name");
   mData->dSelected = name;
   refresh();
}

void InspectorPanel::refresh() {
   if (!mData->dSelected.isNull()) {
      // Resolved before it is described: the selected icon is drawn here, which
      // reads a resource not read yet, and the description should say so.
      const String           draws = resolvesText(mData->dSelected);
      const IconRegistration about = IconRegistry::describe(mData->dSelected);

      mData->dSwatch->setIconName(mData->dSelected);
      mData->dName->setText(mData->dSelected);
      mData->dSource->setText(String::format("Source: {}"_s, sourceText(about.source())));
      mData->dResource->setText(String::format("Resource: {}"_s, about.resourceName().isNull() ? "-"_s :
                                               about.resourceName()));
      mData->dState->setText(String::format("Load state: {}"_s, stateText(about)));
      mData->dVariants->setText(String::format("Theme variants: {}"_s, variantsText(about.themeVariants())));
      mData->dOverride->setText(String::format("Overrides a built-in glyph: {}"_s,
                                               about.isOverride() ? "yes"_s : "no"_s));
      mData->dResolves->setText(String::format("Draws now: {}"_s, draws));
   }
   // Every registration, described afresh: none of it opens a file.
   const Array<String> names = IconLibrary::applicationNames();

   mData->dRows->clearChildren();
   for (sint i = 0_si; i < names.length(); ++i) {
      mData->dRows->addChild(row(IconRegistry::describe(names[i])));
   }
   // The built-in glyphs the application overrides, which names() does not list.
   const Array<String> builtIns = IconLibrary::builtInNames();
   sint overridden = 0_si;

   for (sint i = 0_si; i < builtIns.length(); ++i) {
      const IconRegistration about = IconRegistry::describe(builtIns[i]);

      if (about.isOverride()) {
         mData->dRows->addChild(row(about));
         ++overridden;
      }
   }
   mData->dCount->setText(String::format("Every registration ({})"_s, names.length() + overridden));
   invalidateMeasure();
}

sbool InspectorPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size InspectorPanel::onMeasure(Constraints constraints) {
   attach();
   return(mData->dScroll->measure(constraints));
}

void InspectorPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dScroll->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void InspectorPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}
} // namespace com::example::iconplayground
