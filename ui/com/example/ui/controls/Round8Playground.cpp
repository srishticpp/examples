// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for round 8.
//
// Effects: one picture -- a round badge of every hue, light at the top and dark at the bottom, with a caption over
// it -- drawn through an Effect built from the controls beside it: blur, brightness, contrast, saturation,
// colourising toward a chosen colour, a glow and its spread, an inner shadow, a drop shadow, an opacity mask read by
// alpha or by luminance, and the opacity. Presets set several at once, and Reset puts every control back.
//
// Styles: the toolkit's controls drawn in each ThemeStyle -- the framework's own, Windows 11's Fluent, macOS's, or the
// platform's -- in light, dark or the system's choice; Tab through them to see each style's focus ring, and type in
// the field to see its focus.
//
// 3D: a small scene -- a floor, a cube, a ball and a pillar -- in a SceneView3D. Drag to turn the camera, scroll or
// press + and - to come nearer, and click an object to pick it: the picked one turns gold. The sliders turn the cube
// and widen the lens, the boxes add a lamp and hide the ball, and Frame all brings everything into view. Every change
// writes what it did to the log at the bottom.
//
// On a phone the picture and the 3D view stand above their controls, every page scrolls, and rows of buttons wrap.
#include "com/example/ui/controls/AdaptiveRow.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/scene3d/SceneView3D.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::scene3d;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::controls {

class Round8Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 8 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();
      // Set by the Styles page: puts its pickers back on the style and mode in force.
      SafePointer<Function<void()> > syncStyles = SafePointer<Function<void()> >::create(Function<void()>([]() {
         }));

      shell->setSubtitle("Graphics effects, native styles and a 3D scene"_s);
      log->setMaximumLines(500_si);
      // The pages scroll, so on a short screen they give up room and the log, a fixed share below, keeps enough to read.
      const Array<Tab> tabs = Array<Tab>::of(Tab("effects"_s, "Effects"_s, scrolling(effectsPane(log))),
                                             Tab("styles"_s, "Styles"_s, scrolling(stylesPane(log, syncStyles))),
                                             Tab("scene"_s, "3D"_s, scenePane(log)));
      SafePointer<TabView> pages = SafePointer<TabView>::create(tabs);
      // Shared by weight, not by what each holds: in a column the log grew and shrank with whichever page was open.
      SafePointer<SplitLayout> body = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);

      pages->setLayoutParameters(pages->layoutParameters().withSplitWeight(4.0_sd));
      log->setLayoutParameters(log->layoutParameters().withSplitWeight(1.0_sd));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(pages));
      body->addChild(SafePointer<Component>(log));
      // The style and mode can be changed from the window's own theme menu too: the Styles page reads them again
      // whenever it is opened, so its pickers never name a theme other than the one drawn.
      (void)pages->addEventListener(EventType::SELECTION_CHANGED, onEvent(Function<void()>([syncStyles]() mutable {
            syncStyles->apply();
         })));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 820.0_sd);
      (void)shell->open();
   }

private:
   // The sliders, by their place in the list the effect is built from.
   static const sint BLUR       = 0_si;
   static const sint BRIGHTNESS = 1_si;
   static const sint CONTRAST   = 2_si;
   static const sint SATURATION = 3_si;
   static const sint TINT       = 4_si;
   static const sint GLOW       = 5_si;
   static const sint SPREAD     = 6_si;
   static const sint INNER      = 7_si;
   static const sint OPACITY    = 8_si;
   // The least width at which the Colourise slider keeps a usable length beside its colour drop-down.
   static constexpr sdouble TINT_ROW_NARROWEST = 320.0_sd;

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   /**
    * A page that scrolls down when the window is too short for it, 16 clear of the tab strip and the edges. A
    * control Tab reaches below the fold is scrolled into view; clipped, it took focus out of sight.
    */
   static SafePointer<Component> scrolling(SafePointer<Component> page) {
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(page);

      scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      scroller->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      scroller->setLayoutParameters(scroller->layoutParameters().withMargin(Insets(16.0_sd)));
      return(scroller);
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION, onEvent(action));
      return(made);
   }

   /** A round badge of every hue across, light at the top and dark at the bottom, transparent outside the circle. */
   static Image badge() {
      const sint           side   = 180_si;
      const sdouble        radius = 84.0_sd;
      DynamicArray<subyte> bytes(side * side * 4_si);

      for (sint y = 0_si; y < side; ++y) {
         for (sint x = 0_si; x < side; ++x) {
            const sdouble dx        = static_cast<sdouble>(x) - 90.0_sd;
            const sdouble dy        = static_cast<sdouble>(y) - 90.0_sd;
            const sdouble edge      = radius - Math::sqrt(dx * dx + dy * dy);
            const sdouble cover     = Math::max(0.0_sd, Math::min(1.0_sd, edge + 0.5_sd)); // a smooth rim
            const sdouble hue       = static_cast<sdouble>(x) / static_cast<sdouble>(side) * 6.0_sd;
            const sdouble light     = 1.0_sd - static_cast<sdouble>(y) / static_cast<sdouble>(side) * 0.8_sd;
            const sint    part      = static_cast<sint>(hue) % 6_si;
            const sdouble along     = hue - Math::floor(hue);
            const sdouble rgb[6][3] = { { 1.0_sd, along,  0.0_sd }, { 1.0_sd - along,         1.0_sd,         0.0_sd },
               { 0.0_sd, 1.0_sd, along  }, {         0.0_sd, 1.0_sd - along,         1.0_sd },
               { along,  0.0_sd, 1.0_sd }, {         1.0_sd,         0.0_sd, 1.0_sd - along } };

            for (sint c = 0_si; c < 3_si; ++c) {
               bytes.add(static_cast<subyte>(Math::round(rgb[part][c] * light * 255.0_sd)));
            }
            bytes.add(static_cast<subyte>(Math::round(cover * 255.0_sd)));
         }
      }
      const com::srishticpp::image::Image drawn = com::srishticpp::image::Image::of(
         side, side, com::srishticpp::image::PixelFormat::RGBA8, bytes.releaseAsArray());

      return(Image::decode(com::srishticpp::image::ImageIO::encode(drawn, com::srishticpp::image::ImageFormat::Png)));
   }

   /** A mask over the picture's 180-pixel box: none, fading down, fading toward the end side, or a spotlight. */
   static Paint maskOf(sint which) {
      const Array<GradientStop> fade = Array<GradientStop>::of(GradientStop(0.0_sd, Color::white()),
                                                               GradientStop(1.0_sd, Color::transparent()));

      if (which == 1_si) {
         return(Paint(Brush(Gradient::linear(Point(0.0_sd, 30.0_sd), Point(0.0_sd, 170.0_sd), fade)), 1.0_sd));
      }
      if (which == 2_si) {
         return(Paint(Brush(Gradient::linear(Point(20.0_sd, 0.0_sd), Point(170.0_sd, 0.0_sd), fade)), 1.0_sd));
      }
      return(Paint(Brush(Gradient::radial(Point(90.0_sd, 90.0_sd), 90.0_sd, fade)), 1.0_sd));
   }

   static Color tintOf(sint which) {
      const Array<Color> tints = Array<Color>::of(Color::of(0.44_sd, 0.26_sd, 0.08_sd), Color::of(0.1_sd, 0.4_sd, 1.0_sd),
                                                  Color::of(0.9_sd, 0.1_sd, 0.2_sd));

      return(tints[which < 0_si ? 0_si : which]);
   }

   static SafePointer<Component> effectsPane(SafePointer<LogView> log) {
      // Beside the picture where there is room, under it where there is not: a phone is too narrow for both.
      SafePointer<AdaptiveRow> pane     = SafePointer<AdaptiveRow>::create(640.0_sd, 24.0_sd);
      SafePointer<Stack>       group    = SafePointer<Stack>::create();
      SafePointer<Column>      inside   = SafePointer<Column>::create(0.0_sd);
      SafePointer<Label>       caption  = SafePointer<Label>::create("Round 8"_s);
      SafePointer<Column>      controls = SafePointer<Column>::create(10.0_sd);
      SafePointer<FormLayout>  form     = SafePointer<FormLayout>::create();
      SafePointer<CheckBox>    shadow   = SafePointer<CheckBox>::create("Drop shadow"_s);
      SafePointer<CheckBox>    byLight  = SafePointer<CheckBox>::create("Mask by luminance"_s);
      const Array<String>      names    = Array<String>::of("Blur"_s, "Brightness"_s, "Contrast"_s, "Saturation"_s,
                                                            "Colourise"_s, "Glow"_s, "Glow spread"_s, "Inner shadow"_s,
                                                            "Opacity"_s);
      const Array<sdouble> lows = Array<sdouble>::of(0.0_sd, -1.0_sd, -1.0_sd, -1.0_sd, 0.0_sd, 0.0_sd, 0.0_sd,
                                                     0.0_sd, 0.0_sd);
      const Array<sdouble> highs = Array<sdouble>::of(8.0_sd, 1.0_sd, 1.0_sd, 1.0_sd, 1.0_sd, 12.0_sd, 1.0_sd,
                                                      8.0_sd, 1.0_sd);
      const Array<sdouble> starts = Array<sdouble>::of(0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd,
                                                       0.0_sd, 1.0_sd);
      DynamicArray<WeakPointer<Slider> > sliders(names.length());
      SafePointer<ComboBox<String> >     tint = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("Sepia"_s, "Blue"_s, "Red"_s))));
      SafePointer<ComboBox<String> > mask = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("No mask"_s, "Fade down"_s, "Fade across"_s,
                                                              "Spotlight"_s))));

      caption->setHeading(true);
      inside->setLayoutParameters(inside->layoutParameters().withMargin(Insets(10.0_sd)));
      inside->addChild(caption);
      group->addChild(SafePointer<ImageView>::create(badge()));
      group->addChild(inside);
      // At its own size, at the top: the masks are laid out over the picture's 180-pixel box.
      group->setLayoutParameters(group->layoutParameters().withMargin(Insets(40.0_sd))
                                 .withAlignment(LayoutParameters::Alignment::START, LayoutParameters::Alignment::START));
      tint->selectIndex(0_si);
      mask->selectIndex(0_si);
      // A drop-down shows its value, not what it chooses: named, so a screen reader says which one it is on.
      tint->setAccessibleName("Colourise toward"_s);
      mask->setAccessibleName("Mask"_s);
      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<Slider> slider = SafePointer<Slider>::create(lows[i], highs[i], starts[i]);

         slider->setLayoutParameters(slider->layoutParameters().withGrow(1.0_sd));
         if (i == TINT) {
            // Beside its colour where there is room, above it where there is not: in a plain row the drop-down kept its
            // width at a phone's and squeezed the slider to a stub about 20 pixels long.
            SafePointer<AdaptiveRow> line = SafePointer<AdaptiveRow>::create(TINT_ROW_NARROWEST, 8.0_sd);

            // In a row of its own the slider is not the form's field, so it is named here.
            slider->setAccessibleName(names[i]);
            line->addChild(slider);
            line->addChild(tint);
            form->addRow(names[i], line);
         } else {
            form->addRow(names[i], slider);
         }
         sliders.add(WeakPointer<Slider>(slider));
      }
      controls->addChild(form);
      const Array<WeakPointer<Slider> >    held = sliders.releaseAsArray();
      const WeakPointer<Stack>             weakGroup(group);
      const WeakPointer<CheckBox>          weakShadow(shadow);
      const WeakPointer<CheckBox>          weakByLight(byLight);
      const WeakPointer<ComboBox<String> > weakTint(tint);
      const WeakPointer<ComboBox<String> > weakMask(mask);
      // Set while a preset moves every slider, so the effect is built once, after the last.
      SafePointer<Atomic<sbool> > quiet = SafePointer<Atomic<sbool> >::create(false);
      // Every control is held weakly: each listens to itself through this, and the picture is their neighbour.
      Function<void()> apply([held, weakGroup, weakShadow, weakByLight, weakTint, weakMask, log, quiet]() mutable {
                             if (quiet->get()) {
                                return;
                             }
                             SafePointer<Stack>              picture = weakGroup.lock();
                             SafePointer<CheckBox>           cast    = weakShadow.lock();
                             SafePointer<CheckBox>           light   = weakByLight.lock();
                             SafePointer<ComboBox<String> >  hue     = weakTint.lock();
                             SafePointer<ComboBox<String> >  shape   = weakMask.lock();
                             DynamicArray<sdouble>           values(held.length());

                             for (sint i = 0_si; i < held.length(); ++i) {
                                SafePointer<Slider> slider = held[i].lock();

                                if (!slider) {
                                   return;
                                }
                                values.add(slider->value());
                             }
                             if (!picture || !cast || !light || !hue || !shape) {
                                return;
                             }
                             Effect effect = Effect::ofColorAdjustment(values[BRIGHTNESS], values[CONTRAST], values[SATURATION])
                                             .withBlur(values[BLUR])
                                             .withColorization(tintOf(hue->selectedIndex()), values[TINT])
                                             .withOpacity(values[OPACITY]);

                             if (values[GLOW] > 0.0_sd) {
                                effect = effect.withGlow(values[GLOW], values[SPREAD], Color::of(1.0_sd, 0.85_sd, 0.2_sd, 0.9_sd));
                             }
                             if (values[INNER] > 0.0_sd) {
                                effect = effect.withInnerShadow(0.0_sd, values[INNER] / 2.0_sd, values[INNER] / 4.0_sd, 0.0_sd,
                                                                Color::of(0.0_sd, 0.0_sd, 0.0_sd, 0.7_sd));
                             }
                             if (cast->isSelected()) {
                                effect = effect.withDropShadow(0.0_sd, 8.0_sd, 8.0_sd, Color::of(0.0_sd, 0.0_sd, 0.0_sd, 0.45_sd));
                             }
                             if (shape->selectedIndex() > 0_si) {
                                effect = effect.withMask(maskOf(shape->selectedIndex()),
                                                         light->isSelected() ? MaskMode::LUMINANCE : MaskMode::ALPHA);
                             }
                             picture->setEffect(effect);
                             log->append(effect.toString());
            });

      for (sint i = 0_si; i < held.length(); ++i) {
         SafePointer<Slider> slider = held[i].lock();

         (void)slider->addEventListener(EventType::VALUE_CHANGED, onEvent(apply));
      }
      (void)shadow->addEventListener(EventType::VALUE_CHANGED, onEvent(apply));
      (void)byLight->addEventListener(EventType::VALUE_CHANGED, onEvent(apply));
      (void)tint->addEventListener(EventType::ACTION, onEvent(apply));
      (void)mask->addEventListener(EventType::ACTION, onEvent(apply));
      // Wrapping, so a narrow screen shows every option and preset on as many lines as it takes.
      SafePointer<WrapLayout> options = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      SafePointer<WrapLayout> presets = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      // Sets the sliders to @p values, in their order, and builds the effect once.
      Function<void(Array<sdouble>)> set([held, apply, quiet](Array<sdouble> values) mutable {
                                         (void)quiet->getAndSet(true);
                                         for (sint i = 0_si; i < held.length(); ++i) {
                                            SafePointer<Slider> slider = held[i].lock();

                                            if (slider) {
                                               slider->setValue(values[i]);
                                            }
                                         }
                                         (void)quiet->getAndSet(false);
                                         apply.apply();
            });

      options->addChild(mask);
      options->addChild(byLight);
      options->addChild(shadow);
      presets->addChild(button("Greyscale"_s, Function<void()>([set]() mutable {
            set.apply(Array<sdouble>::of(0.0_sd, 0.0_sd, 0.0_sd, -1.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 1.0_sd));
         })));
      presets->addChild(button("Sepia"_s, Function<void()>([set, weakTint, quiet]() mutable {
            SafePointer<ComboBox<String> > hue = weakTint.lock();

            (void)quiet->getAndSet(true);
            if (hue) {
               hue->selectIndex(0_si);
            }
            (void)quiet->getAndSet(false);
            set.apply(Array<sdouble>::of(0.0_sd, 0.05_sd, 0.1_sd, 0.0_sd, 1.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 1.0_sd));
         })));
      presets->addChild(button("Glow"_s, Function<void()>([set]() mutable {
            set.apply(Array<sdouble>::of(0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 8.0_sd, 0.4_sd, 0.0_sd, 1.0_sd));
         })));
      presets->addChild(button("Pressed"_s, Function<void()>([set]() mutable {
            set.apply(Array<sdouble>::of(0.0_sd, -0.1_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 6.0_sd, 1.0_sd));
         })));
      presets->addChild(button("Disabled"_s, Function<void()>([set]() mutable {
            set.apply(Array<sdouble>::of(0.0_sd, 0.25_sd, -0.3_sd, -1.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.6_sd));
         })));
      presets->addChild(button("Reset"_s, Function<void()>([set, weakShadow, weakByLight, weakMask, weakTint, log,
                                                            quiet]() mutable {
            SafePointer<CheckBox>          cast  = weakShadow.lock();
            SafePointer<CheckBox>          light = weakByLight.lock();
            SafePointer<ComboBox<String> > shape = weakMask.lock();
            SafePointer<ComboBox<String> > hue   = weakTint.lock();

            // Quiet while the boxes clear, so the log shows the one effect Reset leaves, not each one on the way.
            (void)quiet->getAndSet(true);
            if (cast && light && shape && hue) {
               cast->setSelected(false);
               light->setSelected(false);
               shape->selectIndex(0_si);
               hue->selectIndex(0_si);
            }
            (void)quiet->getAndSet(false);
            set.apply(Array<sdouble>::of(0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd, 1.0_sd));
            log->append("Effects reset"_s);
         })));
      controls->addChild(options);
      controls->addChild(presets);
      controls->setLayoutParameters(controls->layoutParameters().withGrow(1.0_sd));
      pane->addChild(group);
      pane->addChild(controls);
      return(pane);
   }

   /** The common controls, in whatever style and mode are chosen above them. */
   static SafePointer<Component> stylesPane(SafePointer<LogView> log, SafePointer<Function<void()> > sync) {
      SafePointer<Column>            pane  = SafePointer<Column>::create(14.0_sd);
      SafePointer<WrapLayout>        pick  = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      SafePointer<ComboBox<String> > style = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("Srishti"_s, "Fluent"_s, "macOS"_s, "Native"_s))));
      SafePointer<ComboBox<String> > mode = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("System"_s, "Light"_s, "Dark"_s, "High contrast"_s))));
      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();
      // Wrapping, so a phone shows every one of them on as many lines as it takes.
      SafePointer<WrapLayout>        buttons = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      SafePointer<WrapLayout>        choices = SafePointer<WrapLayout>::create(12.0_sd, 8.0_sd);
      SafePointer<TextField>         field   = SafePointer<TextField>::create();
      SafePointer<TextField>         off     = SafePointer<TextField>::create("Disabled field"_s);
      SafePointer<Slider>            slider  = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 40.0_sd);
      SafePointer<ProgressBar>       bar     = SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd, 65.0_sd);
      SafePointer<ComboBox<String> > list    = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("First"_s, "Second"_s, "Third"_s))));
      SafePointer<Button> quiet = SafePointer<Button>::create("Disabled"_s);

      style->selectIndex(0_si);
      mode->selectIndex(0_si);
      style->setAccessibleName("Style"_s);
      mode->setAccessibleName("Mode"_s);
      list->selectIndex(0_si);
      off->setEnabled(false);
      quiet->setEnabled(false);
      field->setPlaceholder("Type here to see the field's focus"_s);
      // Each caption with its drop-down, so a wrap never leaves a caption at the end of one line and its choice on
      // the next.
      SafePointer<Row> stylePair = SafePointer<Row>::create(8.0_sd);
      SafePointer<Row> modePair  = SafePointer<Row>::create(8.0_sd);

      stylePair->addChild(SafePointer<Label>::create("Style"_s));
      stylePair->addChild(style);
      modePair->addChild(SafePointer<Label>::create("Mode"_s));
      modePair->addChild(mode);
      pick->addChild(stylePair);
      pick->addChild(modePair);
      buttons->addChild(button("Button"_s, Function<void()>([log]() mutable {
            log->append("Button pressed"_s);
         })));
      buttons->addChild(SafePointer<ToggleButton>::create("Toggle"_s));
      buttons->addChild(quiet);
      choices->addChild(SafePointer<CheckBox>::create("Check box"_s));
      choices->addChild(SafePointer<RadioButton>::create("Radio button"_s));
      choices->addChild(SafePointer<Switch>::create("Switch"_s));
      form->addRow("Buttons"_s, buttons);
      form->addRow("Choices"_s, choices);
      form->addRow("Text"_s, field);
      form->addRow("Disabled"_s, off);
      form->addRow("Slider"_s, slider);
      form->addRow("Progress"_s, bar);
      form->addRow("Drop-down"_s, list);
      const WeakPointer<ComboBox<String> > weakStyle(style);
      const WeakPointer<ComboBox<String> > weakMode(mode);
      // Set while the pickers are put back on the theme in force, so doing that chooses nothing.
      SafePointer<Atomic<sbool> > syncing = SafePointer<Atomic<sbool> >::create(false);

      // The window's theme menu changes the mode behind these pickers' backs: read back when the page is opened.
      sync.get() = Function<void()>([weakStyle, weakMode, syncing]() mutable {
            SafePointer<ComboBox<String> > shownStyle = weakStyle.lock();
            SafePointer<ComboBox<String> > shownMode  = weakMode.lock();

            if (shownStyle && shownMode) {
               (void)syncing->getAndSet(true);
               shownStyle->selectIndex(styleIndex(ThemeManager::style()));
               shownMode->selectIndex(modeIndex(ThemeManager::mode()));
               (void)syncing->getAndSet(false);
            }
         });
      // Both pickers held weakly: each listens to itself through this.
      Function<void()> apply([weakStyle, weakMode, log, syncing]() mutable {
                             SafePointer<ComboBox<String> > chosenStyle = weakStyle.lock();
                             SafePointer<ComboBox<String> > chosenMode  = weakMode.lock();

                             if (syncing->get() || !chosenStyle || !chosenMode) {
                                return;
                             }
                             const Array<ThemeStyle> styles = Array<ThemeStyle>::of(ThemeStyle::SRISHTI, ThemeStyle::FLUENT,
                                                                                    ThemeStyle::MACOS, ThemeStyle::NATIVE);
                             const Array<ThemeMode>  modes = Array<ThemeMode>::of(ThemeMode::SYSTEM, ThemeMode::LIGHT,
                                                                                  ThemeMode::DARK, ThemeMode::HIGH_CONTRAST);

                             ThemeManager::setStyle(styles[Math::max(0_si, chosenStyle->selectedIndex())]);
                             ThemeManager::setMode(modes[Math::max(0_si, chosenMode->selectedIndex())]);
                             log->append(String::format("Theme {} drawn in the {} style"_s, ThemeManager::theme().name(),
                                                        chosenStyle->selectedItem().orElse(String::EMPTY)));
            });

      (void)style->addEventListener(EventType::ACTION, onEvent(apply));
      (void)mode->addEventListener(EventType::ACTION, onEvent(apply));
      pane->addChild(pick);
      pane->addChild(form);
      return(pane);
   }

   /** Where @p value stands in the Style picker. */
   static sint styleIndex(ThemeStyle value) {
      return(value == ThemeStyle::FLUENT ? 1_si : value == ThemeStyle::MACOS ? 2_si :
             value == ThemeStyle::NATIVE ? 3_si : 0_si);
   }

   /** Where @p value stands in the Mode picker. */
   static sint modeIndex(ThemeMode value) {
      return(value == ThemeMode::LIGHT ? 1_si : value == ThemeMode::DARK ? 2_si :
             value == ThemeMode::HIGH_CONTRAST ? 3_si : 0_si);
   }

   /** @p value to the nearest whole degree, with no minus sign on a zero: -0.3 is shown as 0, not -0. */
   static sdouble wholeDegrees(sdouble value) {
      return(Math::rint(value) + 0.0_sd);   // -0.0 + 0.0 is +0.0
   }

   static SceneNode solid(const String& name, Mesh mesh, Color color, Vector3 at) {
      SceneNode node(mesh, Material(color).withSpecular(0.5_sd).withShininess(32.0_sd));

      node.setName(name);
      node.setPosition(at);
      return(node);
   }

   /**
    * A floor and three solids, each a colour of its own, the picked one turned gold. The floor sits a hair below the
    * solids' bottoms: two faces in one plane fight over every pixel, and each shows through the other in patches.
    */
   static SafePointer<Component> scenePane(SafePointer<LogView> log) {
      // The view beside its controls where there is room, above them on a phone, where the controls scroll below it.
      SafePointer<AdaptiveRow> pane     = SafePointer<AdaptiveRow>::create(640.0_sd, 16.0_sd);
      SafePointer<SceneView3D> view     = SafePointer<SceneView3D>::create();
      SafePointer<Column>      controls = SafePointer<Column>::create(10.0_sd);
      SafePointer<FormLayout>  form     = SafePointer<FormLayout>::create();
      SafePointer<Slider>      turn     = SafePointer<Slider>::create(0.0_sd, 360.0_sd, 0.0_sd);
      SafePointer<Slider>      lens     = SafePointer<Slider>::create(20.0_sd, 90.0_sd, 45.0_sd);
      SafePointer<CheckBox>    lamp     = SafePointer<CheckBox>::create("Red lamp"_s);
      SafePointer<CheckBox>    ball     = SafePointer<CheckBox>::create("Show the ball"_s);
      SafePointer<CheckBox>    mirror   = SafePointer<CheckBox>::create("Mirror the pillar"_s);
      SafePointer<CheckBox>    off      = SafePointer<CheckBox>::create("Disable the view"_s);
      SafePointer<Label>       readout  = SafePointer<Label>::create(String::EMPTY);

      readout->setOverflow(Label::Overflow::WRAP);   // the whole readout, over two lines where one is too narrow
      Scene     scene;
      SceneNode floor = solid("Floor"_s, Mesh::plane(8.0_sd, 8.0_sd), Color::of(0.55_sd, 0.6_sd, 0.65_sd),
                              Vector3(0.0_sd, -0.76_sd, 0.0_sd));
      SceneNode cube   = solid("Cube"_s, Mesh::cube(1.5_sd), Color::of(0.2_sd, 0.45_sd, 0.9_sd), Vector3());
      SceneNode sphere = solid("Ball"_s, Mesh::sphere(0.75_sd, 32_si, 16_si), Color::of(0.9_sd, 0.25_sd, 0.25_sd),
                               Vector3(2.0_sd, 0.0_sd, 0.5_sd));
      SceneNode pillar = solid("Pillar"_s, Mesh::cylinder(0.4_sd, 2.5_sd, 24_si), Color::of(0.3_sd, 0.75_sd, 0.4_sd),
                               Vector3(-2.0_sd, 0.5_sd, -0.5_sd));
      const Light            red    = Light::point(Vector3(0.0_sd, 1.5_sd, 2.5_sd), Color::of(1.0_sd, 0.2_sd, 0.1_sd), 1.2_sd, 6.0_sd);
      const Array<SceneNode> solids = Array<SceneNode>::of(floor, cube, sphere, pillar);
      const Array<Material>  plain  = Array<Material>::of(floor.material().withDoubleSided(true), cube.material(), sphere.material(),
                                                          pillar.material());

      floor.setPickable(false);
      // Seen from below as well as above, so an orbit under it does not leave the solids floating.
      floor.setMaterial(plain[0]);
      scene.root().addChild(floor);
      scene.root().addChild(cube);
      scene.root().addChild(sphere);
      scene.root().addChild(pillar);
      view->setScene(scene);
      view->setCamera(-30.0_sd, 20.0_sd, 7.5_sd);   // the whole floor's near edge in view
      view->setLayoutParameters(view->layoutParameters().withGrow(2.0_sd).withShrink(1.0_sd));
      ball->setSelected(true);
      form->addRow("Turn the cube"_s, turn);
      form->addRow("Field of view"_s, lens);
      const WeakPointer<SceneView3D> weakView(view);
      const WeakPointer<Label>       weakReadout(readout);
      const WeakPointer<Slider>      weakTurn(turn);
      const WeakPointer<Slider>      weakLens(lens);
      const WeakPointer<CheckBox>    weakLamp(lamp);
      const WeakPointer<CheckBox>    weakBall(ball);
      const WeakPointer<CheckBox>    weakMirror(mirror);
      const WeakPointer<CheckBox>    weakOff(off);
      // Says where the camera stands; the view is held weakly, as it listens through this.
      Function<void()> report([weakView, weakReadout]() mutable {
                              SafePointer<SceneView3D> shown = weakView.lock();
                              SafePointer<Label>       text  = weakReadout.lock();

                              if (shown && text) {
                                 text->setText(String::format("Camera: yaw {:.0f}, pitch {:.0f}, distance {:.1f}"_s,
                                                              wholeDegrees(shown->yaw()), wholeDegrees(shown->pitch()),
                                                              shown->distance()));
                              }
            });

      view->setNodeHandler(Function<void(SceneNode)>([solids, plain, log, report](SceneNode picked) mutable {
            for (sint i = 0_si; i < solids.length(); ++i) {
               SceneNode each = solids[i];

               each.setMaterial(each.equals(picked) ? plain[i].withColor(Color::of(0.95_sd, 0.75_sd, 0.2_sd)) : plain[i]);
            }
            log->append(picked.isNull() ? "Picked nothing"_s : String::format("Picked {}"_s, picked.name()));
            report.apply();
         }));
      (void)view->addEventListener(EventType::POINTER_UP, onEvent(report));
      (void)view->addEventListener(EventType::KEY_DOWN, onEvent(report));
      (void)view->addEventListener(EventType::POINTER_WHEEL, onEvent(report));
      // Each control is held weakly by its own listener.
      // Every change is logged, as the page says: the turn, the lens and the ball wrote nothing.
      (void)turn->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([cube, weakTurn, log]() mutable {
            SafePointer<Slider> angle = weakTurn.lock();

            if (angle) {
               cube.setRotation(angle->value(), 0.0_sd, 0.0_sd);
               log->append(String::format("Cube turned to {:.0f} degrees"_s, angle->value()));
            }
         })));
      (void)lens->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakView, weakLens, log]()
                                                                                      mutable {
            SafePointer<SceneView3D> shown = weakView.lock();
            SafePointer<Slider>      wide  = weakLens.lock();

            if (shown && wide) {
               shown->setFieldOfView(wide->value());
               log->append(String::format("Field of view {:.0f} degrees"_s, wide->value()));
            }
         })));
      (void)lamp->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([scene, red, weakLamp, log]()
                                                                                      mutable {
            SafePointer<CheckBox> on = weakLamp.lock();

            if (!on) {
               return;
            }
            if (on->isSelected()) {
               scene.addLight(red);
            } else {
               (void)scene.removeLight(red);
            }
            log->append(on->isSelected() ? "Red lamp on"_s : "Red lamp off"_s);
         })));
      (void)ball->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([sphere, weakBall, log]() mutable {
            SafePointer<CheckBox> shown = weakBall.lock();

            if (shown) {
               sphere.setVisible(shown->isSelected());
               log->append(shown->isSelected() ? "Ball shown"_s : "Ball hidden"_s);
            }
         })));
      // A mirrored cylinder is the same cylinder: if it changes at all, the mirroring is drawn wrong.
      (void)mirror->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([pillar, weakMirror, log]()
                                                                                        mutable {
            SafePointer<CheckBox> flip = weakMirror.lock();

            if (flip) {
               pillar.setScale(Vector3(flip->isSelected() ? -1.0_sd : 1.0_sd, 1.0_sd, 1.0_sd));
               log->append(flip->isSelected() ? "Pillar mirrored: it should look the same"_s : "Pillar unmirrored"_s);
            }
         })));
      (void)off->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakView, weakOff, log]()
                                                                                     mutable {
            SafePointer<SceneView3D> shown = weakView.lock();
            SafePointer<CheckBox>    flag  = weakOff.lock();

            if (shown && flag) {
               shown->setEnabled(!flag->isSelected());
               log->append(flag->isSelected() ? "View disabled: drags, the wheel and keys do nothing"_s :
                           "View enabled"_s);
            }
         })));
      SafePointer<WrapLayout> actions = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      actions->addChild(button("Frame all"_s, Function<void()>([weakView, report, log]() mutable {
            SafePointer<SceneView3D> shown = weakView.lock();

            if (shown) {
               shown->frameAll();
               report.apply();
               log->append("Framed the scene"_s);
            }
         })));
      actions->addChild(button("Reset"_s, Function<void()>([weakView, weakTurn, weakLens, weakLamp, weakBall, weakMirror,
                                                            weakOff, solids, plain, report, log]() mutable {
            SafePointer<SceneView3D> shown = weakView.lock();
            SafePointer<Slider>      angle = weakTurn.lock();
            SafePointer<Slider>      wide  = weakLens.lock();
            SafePointer<CheckBox>    on    = weakLamp.lock();
            SafePointer<CheckBox>    seen  = weakBall.lock();
            SafePointer<CheckBox>    flip  = weakMirror.lock();
            SafePointer<CheckBox>    flag  = weakOff.lock();

            if (angle && wide && on && seen && flip && flag) {
               angle->setValue(0.0_sd);
               wide->setValue(45.0_sd);
               on->setSelected(false);
               seen->setSelected(true);
               flip->setSelected(false);
               flag->setSelected(false);
            }
            for (sint i = 0_si; i < solids.length(); ++i) {
               SceneNode each = solids[i];

               each.setMaterial(plain[i]);
            }
            if (shown) {
               shown->setTarget(Vector3());
               shown->setCamera(-30.0_sd, 20.0_sd, 7.5_sd);
            }
            report.apply();
            log->append("Scene reset"_s);
         })));
      controls->addChild(form);
      controls->addChild(lamp);
      controls->addChild(ball);
      controls->addChild(mirror);
      controls->addChild(off);
      controls->addChild(actions);
      controls->addChild(readout);
      // The controls scroll, not the page, so the view keeps the page's whole height: on a short screen the buttons
      // and the camera readout had fallen below the bottom edge.
      SafePointer<ScrollView> side = SafePointer<ScrollView>::create(SafePointer<Component>(controls));

      side->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      side->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      side->setLayoutParameters(side->layoutParameters().withGrow(1.0_sd));
      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(16.0_sd)));
      pane->addChild(view);
      pane->addChild(side);
      report.apply();
      return(pane);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round8Playground)
