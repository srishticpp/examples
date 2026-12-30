// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for the newer controls -- side navigation, paged content, value pickers, avatars and
// placeholders, render transforms, models that load in pages, and the splash screen.
//
// Each tab exercises one group, and the log at the bottom names every event the controls fire, so what a click,
// a drag or a key did is always visible. Nothing here needs a file or the network.
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/PagedLines.hpp"
#include "com/example/ui/controls/PagedOrders.hpp"
#include "com/example/ui/controls/LazyFolders.hpp"
#include "com/example/ui/controls/Log.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/**
 * @brief A playground for the newer controls -- side navigation, paged content, value pickers, avatars and
 *        placeholders, render transforms, models that load in pages, and the splash screen.
 */
class ControlsPlayground {
public:
   static void main(sunused const Array<String>& args) {
      Log log;

      log.setLabel(SafePointer<Label>::create("Events appear here"_s));
      log.getLabel()->setSecondary(true);
      log.getLabel()->setLayoutParameters(LayoutParameters().withMargin(Insets(8.0_sd, 16.0_sd, 8.0_sd, 16.0_sd)));

      const Array<Tab> sections = Array<Tab>::of(
         Tab("navigation"_s, "Navigation"_s, navigationTab(log)),
         Tab("pages"_s, "Pages"_s, pagesTab(log)),
         Tab("values"_s, "Values"_s, valuesTab(log)),
         Tab("people"_s, "People & loading"_s, peopleTab(log)),
         Tab("transforms"_s, "Transforms"_s, transformsTab(log)),
         Tab("data"_s, "Paged data"_s, dataTab(log)),
         Tab("startup"_s, "Start-up"_s, startupTab(log)));
      SafePointer<TabView> tabs  = SafePointer<TabView>::create(sections);
      SafePointer<Column>  frame = SafePointer<Column>::create(0.0_sd);

      // The theme, so every page can be read in both: a control that looks finished in one may not in the other.
      SafePointer<Switch> dark   = SafePointer<Switch>::create("Dark theme"_s);
      SafePointer<Row>    bottom = SafePointer<Row>::create(12.0_sd);

      dark->setSelected(theme::ThemeManager::theme().name().equals(theme::Theme::dark().name()));
      (void)dark->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                      [weak = WeakPointer<Switch>(dark)](SafePointer<Event>) {
            SafePointer<Switch> held = weak.lock();

            if (held) {
               theme::ThemeManager::setMode(held->isSelected() ? theme::ThemeMode::DARK : theme::ThemeMode::LIGHT);
            }
         }));
      dark->setLayoutParameters(LayoutParameters().withMargin(Insets(4.0_sd, 16.0_sd, 4.0_sd, 0.0_sd)));
      log.getLabel()->setLayoutParameters(log.getLabel()->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      tabs->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      frame->addChild(tabs);
      bottom->addChild(log.getLabel());
      bottom->addChild(dark);
      frame->addChild(bottom);
      // No larger than the screen it opens on: at a display scale of 150% a 1080-line screen is 720 points tall,
      // and a window asked for at a fixed 680 points put its last row -- this log -- under the task bar.
      Rectangle           area    = Rectangle(0.0_sd, 0.0_sd, 1280.0_sd, 800.0_sd);
      const Array<Screen> screens = Application::screens();

      for (sint i = 0_si; i < screens.length(); ++i) {
         if (screens[i].isPrimary() || i == 0_si) {
            area = screens[i].workArea();
         }
      }
      const sdouble width  = Math::min(1000.0_sd, area.width() - 40.0_sd);
      const sdouble height = Math::min(680.0_sd, area.height() - 60.0_sd);

      Window::builder().title("Controls playground"_s)
      .bounds(Rectangle(area.x() + (area.width() - width) / 2.0_sd, area.y() + (area.height() - height) / 2.0_sd,
                        width, height))
      .content(frame).build().show();
   }

private:
   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   /** @brief Logs every VALUE_CHANGED of @p source as "name: old -> new". */
   static void logValues(SafePointer<Component> source, const String& name, Log log) {
      source->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                  [name, log](SafePointer<Event> e) mutable {
            ValueEvent *value = Class::tryCast<ValueEvent>(e.getPointer());

            if (value != null) {
               log.note(String::format("{}: {} -> {}"_s, name, value->oldValue(), value->newValue()));
            }
         }));
   }

   /** @brief Logs every ACTION of @p source as "name: command". */
   static void logActions(SafePointer<Component> source, const String& name, Log log) {
      source->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [name, log](SafePointer<Event> e) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(e.getPointer());

            if (action != null) {
               log.note(name + ": "_s + action->commandId());
            }
         }));
   }

   /** @brief Logs only the commands @p source fires itself, not those that bubble up through it from its children. */
   static void logOwnActions(SafePointer<Component> source, const String& name, const String& prefix, Log log) {
      source->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [name, prefix, log](SafePointer<Event> e) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(e.getPointer());

            if (action != null && action->commandId().startsWith(prefix)) {
               log.note(name + ": "_s + action->commandId());
            }
         }));
   }

   /** @brief A control at its own width: a Column would stretch it across the window. */
   static SafePointer<Component> alone(SafePointer<Component> control) {
      SafePointer<Row> row = SafePointer<Row>::create(0.0_sd);

      row->addChild(control);
      return(SafePointer<Component>(row));
   }

   static SafePointer<Label> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   static SafePointer<Component> padded(SafePointer<Component> content) {
      SafePointer<Column> page = SafePointer<Column>::create(0.0_sd);

      content->setLayoutParameters(content->layoutParameters().withMargin(Insets(16.0_sd)).withGrow(1.0_sd));
      page->addChild(content);
      return(SafePointer<Component>(page));
   }

   /** @p content padded inside a vertical scroll view, so a window too short for the page can still reach its end. */
   static SafePointer<Component> scrolled(SafePointer<Component> content) {
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(padded(content));

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroll));
   }

   // ========== Navigation ==========

   static SafePointer<Component> navigationTab(Log log) {
      SafePointer<NavigationRail> rail   = SafePointer<NavigationRail>::create();
      SafePointer<NavigationRail> full   = SafePointer<NavigationRail>::create();
      const Array<String>         names  = Array<String>::of("Inbox"_s, "Calendar"_s, "Search"_s, "Archive"_s);
      const Array<StandardIcon>   glyphs = Array<StandardIcon>::of(StandardIcon::COPY, StandardIcon::CALENDAR,
                                                                   StandardIcon::SEARCH, StandardIcon::INFORMATION);

      for (sint i = 0_si; i < names.length(); ++i) {
         rail->addItem(names[i], IconRegistry::builtIn(glyphs[i]));
         full->addItem(names[i], IconRegistry::builtIn(glyphs[i]));
      }
      rail->addItem("No icon"_s);
      rail->setItemEnabled(3_si, false);
      rail->setSelectedIndex(0_si);
      // The drawer lists what the rail does, in the same state: the same item chosen, the same one unavailable.
      full->setItemEnabled(3_si, false);
      full->setSelectedIndex(0_si);
      full->setMenuButtonShown(false);
      full->setExpanded(true);
      logValues(SafePointer<Component>(rail), "Rail"_s, log);
      logActions(SafePointer<Component>(rail), "Rail"_s, log);
      logValues(SafePointer<Component>(full), "Drawer rail"_s, log);

      SafePointer<Column> page  = SafePointer<Column>::create(10.0_sd);
      SafePointer<Label>  shown = SafePointer<Label>::create("Inbox"_s);
      // Wrapped, not in a row: in a narrow window a row ran its last switches past the window's edge.
      SafePointer<WrapLayout> modes   = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      SafePointer<Button>     open    = SafePointer<Button>::create("Open drawer"_s);
      SafePointer<Button>     toggle  = SafePointer<Button>::create("Toggle"_s);
      SafePointer<Switch>     inlined = SafePointer<Switch>::create("Inline"_s);
      SafePointer<Switch>     atEnd   = SafePointer<Switch>::create("From the end"_s);
      SafePointer<Switch>     swipes  = SafePointer<Switch>::create("Swipe to open"_s);

      shown->setHeading(true);
      swipes->setSelected(true);
      modes->addChild(open);
      modes->addChild(toggle);
      modes->addChild(inlined);
      modes->addChild(atEnd);
      modes->addChild(swipes);
      page->addChild(shown);
      page->addChild(SafePointer<Label>::create("Drag from the drawer's edge, tap the dimmed page or press Escape."_s));
      page->addChild(modes);
      page->setLayoutParameters(LayoutParameters().withGrow(1.0_sd).withMargin(Insets(16.0_sd)));

      SafePointer<Row> beside = SafePointer<Row>::create(0.0_sd);

      beside->addChild(rail);
      beside->addChild(page);

      SafePointer<Drawer> drawer = SafePointer<Drawer>::create(SafePointer<Component>(beside),
                                                               SafePointer<Component>(full));

      logOwnActions(SafePointer<Component>(drawer), "Drawer"_s, "drawer."_s, log);
      rail->addEventListener(EventType::ACTION, onEvent(Function<void()>([drawer, rail]() mutable {
            // The menu opens the drawer, which shows the names itself: the rail beside it stays narrow.
            rail->setExpanded(false);
            drawer->toggle();
         })));
      Function<void(sint)> choose([shown, rail, full, names](sint index) mutable {
                                  if (index >= 0_si) {
                                     shown->setText(index < names.length() ? names[index] : "No icon"_s);
                                     // The drawer lists only the named four: "No icon" leaves it with none chosen.
                                     full->setSelectedIndex(index < full->itemCount() ? index : -1_si);
                                     rail->setSelectedIndex(index);
                                  }
            });

      rail->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([choose, rail]() mutable {
            choose.apply(rail->selectedIndex());
         })));
      full->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([choose, full, drawer]() mutable {
            choose.apply(full->selectedIndex());
            // Over the page a drawer is a menu: choosing from it puts it away. Beside the page it stays.
            if (drawer->mode() == Drawer::Mode::OVERLAY) {
               drawer->close();
            }
         })));
      open->addEventListener(EventType::ACTION, onEvent(Function<void()>([drawer]() mutable {
            drawer->open();
         })));
      toggle->addEventListener(EventType::ACTION, onEvent(Function<void()>([drawer]() mutable {
            drawer->toggle();
         })));
      inlined->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([drawer, inlined]() mutable {
            drawer->setMode(inlined->isSelected() ? Drawer::Mode::INLINE : Drawer::Mode::OVERLAY);
         })));
      atEnd->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([drawer, atEnd]() mutable {
            drawer->setEdge(atEnd->isSelected() ? Drawer::Edge::END : Drawer::Edge::START);
         })));
      swipes->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([drawer, swipes]() mutable {
            drawer->setSwipeEnabled(swipes->isSelected());
         })));
      return(SafePointer<Component>(drawer));
   }

   // ========== Pages ==========

   static SafePointer<Component> pagesTab(Log log) {
      SafePointer<SwipeView>     pages = SafePointer<SwipeView>::create();
      SafePointer<PageIndicator> dots  = SafePointer<PageIndicator>::create();
      const Array<String>        names = Array<String>::of("Welcome"_s, "Sync"_s, "Share"_s, "Done"_s);

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<Column> page = SafePointer<Column>::create(8.0_sd);

         page->addChild(heading(names[i]));
         // No count: "Add page" changes it, and the dots below say how many there are.
         page->addChild(SafePointer<Label>::create(String::format("Page {}: swipe, use the arrows, or press a dot"_s,
                                                                  i + 1_si)));
         page->addChild(alone(SafePointer<Button>::create("A button on the page"_s)));
         page->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
         pages->addPage(SafePointer<Component>(page));
      }
      pages->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      dots->attachTo(pages);
      logValues(SafePointer<Component>(pages), "SwipeView"_s, log);

      SafePointer<Row>    controls = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> back     = SafePointer<Button>::create("Previous"_s);
      SafePointer<Button> next     = SafePointer<Button>::create("Next"_s);
      SafePointer<Button> add      = SafePointer<Button>::create("Add page"_s);
      SafePointer<Switch> vertical = SafePointer<Switch>::create("Vertical"_s);

      back->addEventListener(EventType::ACTION, onEvent(Function<void()>([pages]() mutable {
            (void)pages->previous();
         })));
      next->addEventListener(EventType::ACTION, onEvent(Function<void()>([pages]() mutable {
            (void)pages->next();
         })));
      add->addEventListener(EventType::ACTION, onEvent(Function<void()>([pages, log]() mutable {
            SafePointer<Column> page = SafePointer<Column>::create(8.0_sd);

            page->addChild(heading(String::format("Added page {}"_s, pages->pageCount() + 1_si)));
            page->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
            (void)pages->addPage(SafePointer<Component>(page));
            log.note(String::format("SwipeView: {} pages"_s, pages->pageCount()));
         })));
      vertical->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([pages, vertical]() mutable {
            pages->setOrientation(vertical->isSelected() ? Orientation::VERTICAL : Orientation::HORIZONTAL);
         })));
      controls->addChild(back);
      controls->addChild(dots);
      controls->addChild(next);
      controls->addChild(add);
      controls->addChild(vertical);

      SafePointer<Pagination> results = SafePointer<Pagination>::create(25_si);
      SafePointer<Label>      line    = SafePointer<Label>::create("Results 1 to 20 of 500"_s);

      logValues(SafePointer<Component>(results), "Pagination"_s, log);
      results->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([results, line]() mutable {
            const sint first = results->currentPage() * 20_si + 1_si;

            line->setText(String::format("Results {} to {} of 500"_s, first, first + 19_si));
         })));

      SafePointer<Column> page = SafePointer<Column>::create(10.0_sd);

      page->addChild(pages);
      page->addChild(controls);
      page->addChild(heading("Pagination"_s));
      page->addChild(line);
      page->addChild(alone(results));
      return(padded(SafePointer<Component>(page)));
   }

   // ========== Values ==========

   static SafePointer<Component> valuesTab(Log log) {
      SafePointer<Column> page = SafePointer<Column>::create(12.0_sd);

      SafePointer<RangeSlider> price = SafePointer<RangeSlider>::create(0.0_sd, 500.0_sd, 50.0_sd, 300.0_sd);

      price->setStep(10.0_sd);
      price->setMinimumGap(20.0_sd);
      logValues(SafePointer<Component>(price), "RangeSlider"_s, log);
      page->addChild(heading("RangeSlider (Tab moves between its thumbs)"_s));
      page->addChild(price);

      SafePointer<Row>  dials   = SafePointer<Row>::create(24.0_sd);
      SafePointer<Dial> volume  = SafePointer<Dial>::create(0.0_sd, 100.0_sd, 40.0_sd);
      SafePointer<Dial> bearing = SafePointer<Dial>::create(0.0_sd, 360.0_sd, 90.0_sd);

      bearing->setWrapping(true);
      bearing->setStep(5.0_sd);
      logValues(SafePointer<Component>(volume), "Volume dial"_s, log);
      logValues(SafePointer<Component>(bearing), "Bearing dial (wraps)"_s, log);
      dials->addChild(volume);
      dials->addChild(bearing);
      page->addChild(heading("Dial"_s));
      page->addChild(dials);

      SafePointer<Row>           stars   = SafePointer<Row>::create(24.0_sd);
      SafePointer<RatingControl> yours   = SafePointer<RatingControl>::create();
      SafePointer<RatingControl> average = SafePointer<RatingControl>::create();

      yours->setHalfStepsAllowed(true);
      average->setValue(4.0_sd);
      average->setReadOnly(true);
      logValues(SafePointer<Component>(yours), "Rating"_s, log);
      stars->addChild(yours);
      stars->addChild(SafePointer<Label>::create("read-only:"_s));
      stars->addChild(average);
      page->addChild(heading("RatingControl (click the same star again to clear)"_s));
      page->addChild(stars);

      SafePointer<SegmentedControl> range = SafePointer<SegmentedControl>::create(
         Array<String>::of("Day"_s, "Week"_s, "Month"_s, "Year"_s));

      range->setSegmentEnabled(3_si, false);
      logValues(SafePointer<Component>(range), "Segments"_s, log);
      page->addChild(heading("SegmentedControl (Year disabled)"_s));
      page->addChild(alone(range));
      return(scrolled(SafePointer<Component>(page)));
   }

   // ========== People and loading ==========

   static SafePointer<Component> peopleTab(Log log) {
      SafePointer<Column> page   = SafePointer<Column>::create(12.0_sd);
      SafePointer<Row>    people = SafePointer<Row>::create(10.0_sd);
      const Array<String> names  = Array<String>::of("Ada Lovelace"_s, "Grace Hopper"_s, "Alan Turing"_s, "Plato"_s,
                                                     String::EMPTY);

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<Avatar> avatar = SafePointer<Avatar>::create(names[i]);

         avatar->setShape(i % 3_si == 0_si ? Avatar::Shape::CIRCLE : i % 3_si == 1_si ? Avatar::Shape::ROUNDED :
                          Avatar::Shape::SQUARE);
         people->addChild(avatar);
      }
      page->addChild(heading("Avatar: initials, shapes, and no name"_s));
      page->addChild(people);

      SafePointer<Row>            profile = SafePointer<Row>::create(14.0_sd);
      SafePointer<SkeletonLoader> picture = SafePointer<SkeletonLoader>::create(
         SafePointer<Component>(SafePointer<Avatar>::create("Katherine Johnson"_s)));
      SafePointer<Column>         about  = SafePointer<Column>::create(6.0_sd);
      SafePointer<SkeletonLoader> text   = SafePointer<SkeletonLoader>::create(SafePointer<Component>(about));
      SafePointer<Button>         reload = SafePointer<Button>::create("Reload (two seconds)"_s);

      picture->setShape(SkeletonLoader::Shape::CIRCLE);
      about->addChild(SafePointer<Label>::create("Katherine Johnson"_s));
      about->addChild(SafePointer<Label>::create("Mathematician at NASA"_s));
      about->addChild(SafePointer<Label>::create("Orbits, trajectories, and the moon"_s));
      text->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      profile->addChild(picture);
      profile->addChild(text);
      picture->setLoading(false);
      text->setLoading(false);
      reload->addEventListener(EventType::ACTION, onEvent(Function<void()>([picture, text, log]() mutable {
            picture->setLoading(true);
            text->setLoading(true);
            log.note("Skeleton: loading"_s);
            EventQueue::current().invokeLater(Function<void()>([picture, text, log]() mutable {
               picture->setLoading(false);
               text->setLoading(false);
               log.note("Skeleton: loaded"_s);
            }), Duration::ofSeconds(2_sl));
         })));
      page->addChild(heading("SkeletonLoader"_s));
      page->addChild(profile);
      page->addChild(alone(reload));
      return(scrolled(SafePointer<Component>(page)));
   }

   // ========== Transforms ==========

   static SafePointer<Component> slider(const String& name, SafePointer<Slider> track, Function<void(sdouble)> apply) {
      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      track->setAccessibleName(name);
      track->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      track->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                 [track, apply](SafePointer<Event>) mutable {
            apply.apply(track->value());
         }));
      row->addChild(SafePointer<Label>::create(name));
      row->addChild(track);
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> transformsTab(Log log) {
      SafePointer<Column> page  = SafePointer<Column>::create(12.0_sd);
      SafePointer<Row>    cards = SafePointer<Row>::create(24.0_sd);
      SafePointer<Card>   card  = SafePointer<Card>::create("Transformed"_s);
      SafePointer<Button> press = SafePointer<Button>::create("Press me"_s);

      card->body()->addChild(press);
      // A parent clips what its children draw, turned or not, so the room the card turns and drops into has to be
      // inside the row: each card keeps a margin above and below it, which the row's own bounds take in.
      const LayoutParameters roomy = LayoutParameters().withGrow(1.0_sd).withMargin(Insets(120.0_sd, 0.0_sd, 60.0_sd,
                                                                                           0.0_sd));

      card->setLayoutParameters(roomy);
      logActions(SafePointer<Component>(press), "Transformed button"_s, log);
      SafePointer<Card> left  = SafePointer<Card>::create("Left"_s);
      SafePointer<Card> right = SafePointer<Card>::create("Right"_s);

      left->setLayoutParameters(roomy);
      right->setLayoutParameters(roomy);
      cards->addChild(left);
      cards->addChild(card);
      cards->addChild(right);
      page->addChild(heading("Render transforms: the cards beside it never move"_s));
      page->addChild(cards);
      SafePointer<Slider> turn  = SafePointer<Slider>::create(-180.0_sd, 180.0_sd, 0.0_sd);
      SafePointer<Slider> scale = SafePointer<Slider>::create(0.25_sd, 2.0_sd, 1.0_sd);
      SafePointer<Slider> slide = SafePointer<Slider>::create(-150.0_sd, 150.0_sd, 0.0_sd);

      page->addChild(slider("Turn"_s, turn, Function<void(sdouble)>([card](sdouble v) mutable {
            card->setRotation(v);
         })));
      page->addChild(slider("Scale"_s, scale, Function<void(sdouble)>([card](sdouble v) mutable {
            card->setScale(v, v);
         })));
      page->addChild(slider("Slide"_s, slide, Function<void(sdouble)>([card](sdouble v) mutable {
            card->setTranslation(Point(v, 0.0_sd));
         })));
      SafePointer<Row>    buttons = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> spin    = SafePointer<Button>::create("Spin"_s);
      SafePointer<Button> pop     = SafePointer<Button>::create("Pop"_s);
      SafePointer<Button> drop    = SafePointer<Button>::create("Drop in"_s);
      SafePointer<Button> reset   = SafePointer<Button>::create("Reset"_s);

      spin->addEventListener(EventType::ACTION, onEvent(Function<void()>([card]() {
            Animation::ofRotation(card, 0.0_sd, 360.0_sd, Duration::ofMillis(600_sl))
            .setEasing(Easing::easeInOutCubic()).start();
         })));
      pop->addEventListener(EventType::ACTION, onEvent(Function<void()>([card]() {
            Animation::ofScale(card, 0.6_sd, 1.0_sd, Duration::ofMillis(400_sl)).setEasing(Easing::spring()).start();
         })));
      drop->addEventListener(EventType::ACTION, onEvent(Function<void()>([card]() {
            Animation::ofTranslation(card, Point(0.0_sd, -120.0_sd), Point(), Duration::ofMillis(350_sl))
            .setEasing(Easing::easeOutCubic()).start();
         })));
      reset->addEventListener(EventType::ACTION, onEvent(Function<void()>([card, turn, scale, slide]() mutable {
            // The sliders go back too; the card is set directly as well, since an animation may have moved it.
            turn->setValue(0.0_sd);
            scale->setValue(1.0_sd);
            slide->setValue(0.0_sd);
            card->setRotation(0.0_sd);
            card->setScale(1.0_sd, 1.0_sd);
            card->setTranslation(Point());
         })));
      buttons->addChild(spin);
      buttons->addChild(pop);
      buttons->addChild(drop);
      buttons->addChild(reset);
      page->addChild(buttons);
      return(padded(SafePointer<Component>(page)));
   }

   // ========== Paged data ==========

   static SafePointer<Component> dataTab(Log log) {
      SafePointer<Row> views = SafePointer<Row>::create(12.0_sd);

      SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<PagedLines>::create(log)));
      SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
         SafePointer<TableModel<String> >(SafePointer<PagedOrders>::create(log)));
      SafePointer<TreeView<String> > tree = SafePointer<TreeView<String> >::create(
         SafePointer<TreeModel<String> >(SafePointer<LazyFolders>::create(log)));

      list->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      table->setLayoutParameters(LayoutParameters().withGrow(2.0_sd));
      tree->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      views->addChild(list);
      views->addChild(table);
      views->addChild(tree);
      views->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));

      SafePointer<Column> page = SafePointer<Column>::create(10.0_sd);

      page->addChild(heading("Models that load in pages: scroll to the end, or open a folder"_s));
      page->addChild(views);
      return(padded(SafePointer<Component>(page)));
   }

   // ========== Start-up ==========

   static SafePointer<Component> startupTab(Log log) {
      SafePointer<Column> page = SafePointer<Column>::create(12.0_sd);
      SafePointer<Button> show = SafePointer<Button>::create("Show a splash screen for three steps"_s);

      show->addEventListener(EventType::ACTION, onEvent(Function<void()>([log]() mutable {
            SplashScreen splash;

            splash.setTitle("Playground"_s);
            splash.setMessage("Warming up"_s);
            splash.show();
            log.note(SplashScreen::isSupported() ? "Splash: shown"_s
                     : "Splash: the system launch screen has the role"_s);
            EventQueue::current().invokeLater(Function<void()>([splash]() mutable {
               splash.setMessage("Halfway"_s);
               splash.setProgress(0.5_sd);
            }), Duration::ofMillis(800_sl));
            EventQueue::current().invokeLater(Function<void()>([splash, log]() mutable {
               splash.setProgress(1.0_sd);
               splash.close();
               log.note("Splash: closed"_s);
            }), Duration::ofMillis(1800_sl));
         })));
      page->addChild(heading("SplashScreen"_s));
      page->addChild(SafePointer<Label>::create("A frameless window with a status line and a progress bar."_s));
      page->addChild(alone(show));
      return(scrolled(SafePointer<Component>(page)));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::ControlsPlayground)
