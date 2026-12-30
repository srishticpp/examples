// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for round 9.
//
// Particles: a ParticleView running one emitter, set up by a preset -- a fountain, sparks, falling snow, a confetti
// burst or rising smoke. The sliders change the emitter's rate and a gravity pulling down, the box draws the particles
// as circles, squares or sparks, Burst gives birth to a hundred at once, and the boxes pause the effect, disable the
// view (it dims) and ask for reduced motion (it holds still). The count under the controls says how many particles are
// alive, and Reset puts everything back.
//
// Scrolling: a long list and a large picture. Flick the list with a touchpad, a finger or a pen and it glides on; pull
// it past either end and, where the platform does so (macOS, iOS, Android -- on Windows and Linux start the playground
// with SRISHTI_UI_OVERSCROLL=elastic), it stretches and springs back. Drag the picture and let go while moving: it
// carries on and slows.
//
// OAuth, Biometric, Serial and Bluetooth drive round 9's device and sign-in modules, none of which knows about ui: a
// sign-in to an OpenID Connect provider you name, the system's own biometric prompt, a serial port opened and talked
// to, and a Bluetooth LE scan and connection. Their calls wait, so each runs on a thread of its own and reports back
// to the UI thread. Every change writes what it did to the log at the bottom.

#include "com/example/ui/controls/AdaptiveRow.hpp"
#include "com/example/ui/controls/BiometricPane.hpp"
#include "com/example/ui/controls/BluetoothPane.hpp"
#include "com/example/ui/controls/OAuthPane.hpp"
#include "com/example/ui/controls/SerialPane.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/animation/Animator.hpp"
#include "com/srishticpp/ui/particles/ParticleView.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::particles;
using com::srishticpp::time::Duration;
using com::srishticpp::ui::animation::Animator;

namespace com::example::ui::controls {

class Round9Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 9 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Particles, elastic scrolling, sign-in, biometrics, serial ports and Bluetooth"_s);
      log->setMaximumLines(500_si);
      const Array<Tab> tabs = Array<Tab>::of(Tab("particles"_s, "Particles"_s, particlesPane(log)),
                                             Tab("scrolling"_s, "Scrolling"_s, scrollingPane()),
                                             Tab("oauth"_s, "OAuth"_s, OAuthPane::create(log)),
                                             Tab("biometric"_s, "Biometric"_s, BiometricPane::create(log)),
                                             Tab("serial"_s, "Serial"_s, SerialPane::create(log)),
                                             Tab("bluetooth"_s, "Bluetooth"_s, BluetoothPane::create(log)));
      SafePointer<TabView>     pages = SafePointer<TabView>::create(tabs);
      SafePointer<SplitLayout> body  = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);

      // Split by weight, not by what each side asks for: a list that grows as a scan finds devices would otherwise
      // squeeze the log to a few lines. Drag the gap between them to change the share.
      pages->setLayoutParameters(pages->layoutParameters().withSplitWeight(3.0_sd));
      log->setLayoutParameters(log->layoutParameters().withSplitWeight(1.0_sd));
      body->setResizable(true);
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(pages));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 760.0_sd);
      (void)shell->open();
   }

private:
   static const sint FOUNTAIN = 0_si;
   static const sint SPARKS   = 1_si;
   static const sint SNOW     = 2_si;
   static const sint CONFETTI = 3_si;
   static const sint SMOKE    = 4_si;

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION, onEvent(action));
      return(made);
   }

   /** Sets @p emitter up as preset @p which, for a view @p size big; answers its usual rate. */
   static sdouble preset(Emitter emitter, sint which, Size size) {
      const sdouble wide = Math::max(200.0_sd, size.width());
      const sdouble tall = Math::max(200.0_sd, size.height());

      emitter.setEmitting(true);
      emitter.setSpin(0.0_sd, 0.0_sd);
      emitter.setFade(0.0_sd, 0.3_sd);
      if (which == FOUNTAIN) {
         emitter.setPoint(Point(wide / 2.0_sd, tall - 10.0_sd));
         emitter.setDirection(270.0_sd, 12.0_sd);
         emitter.setSpeed(tall * 1.1_sd, tall * 0.15_sd);
         emitter.setLifespan(2.2_sd, 0.3_sd);
         emitter.setSize(7.0_sd, 3.0_sd, 0.3_sd);
         emitter.setColors(Color::of(0.2_sd, 0.5_sd, 1.0_sd), Color::of(0.5_sd, 0.95_sd, 1.0_sd));
         emitter.setShape(ParticleShape::CIRCLE);
         return(120.0_sd);
      }
      if (which == SPARKS) {
         emitter.setPoint(Point(wide / 2.0_sd, tall / 2.0_sd));
         emitter.setDirection(0.0_sd, 180.0_sd);
         emitter.setSpeed(260.0_sd, 140.0_sd);
         emitter.setLifespan(0.9_sd, 0.3_sd);
         emitter.setSize(3.0_sd, 1.5_sd);
         emitter.setColors(Color::of(1.0_sd, 0.95_sd, 0.5_sd), Color::of(1.0_sd, 0.25_sd, 0.0_sd));
         emitter.setShape(ParticleShape::SPARK);
         return(160.0_sd);
      }
      if (which == SNOW) {
         emitter.setLine(Point(0.0_sd, -10.0_sd), Point(wide, -10.0_sd));
         emitter.setDirection(90.0_sd, 10.0_sd);
         emitter.setSpeed(45.0_sd, 15.0_sd);
         emitter.setLifespan(tall / 40.0_sd, 1.0_sd);
         emitter.setSize(5.0_sd, 5.0_sd, 0.5_sd);
         // An icy blue rather than white: white flakes vanished against the light theme's page.
         emitter.setColors(Color::of(0.55_sd, 0.7_sd, 0.95_sd), Color::of(0.75_sd, 0.85_sd, 1.0_sd));
         emitter.setFade(0.1_sd, 0.1_sd);
         emitter.setShape(ParticleShape::CIRCLE);
         return(40.0_sd);
      }
      if (which == CONFETTI) {
         emitter.setPoint(Point(wide / 2.0_sd, tall - 10.0_sd));
         emitter.setDirection(270.0_sd, 35.0_sd);
         emitter.setSpeed(tall * 1.3_sd, tall * 0.4_sd);
         emitter.setLifespan(4.0_sd, 1.0_sd);
         emitter.setSize(9.0_sd, 9.0_sd, 0.3_sd);
         emitter.setColors(Color::of(1.0_sd, 0.2_sd, 0.4_sd), Color::of(0.4_sd, 0.3_sd, 1.0_sd));
         emitter.setSpin(360.0_sd, 360.0_sd);
         emitter.setFade(0.0_sd, 0.15_sd);
         emitter.setShape(ParticleShape::SQUARE);
         return(0.0_sd);   // bursts only
      }
      emitter.setEllipse(Rectangle(wide / 2.0_sd - 40.0_sd, tall - 30.0_sd, 80.0_sd, 20.0_sd));
      emitter.setDirection(270.0_sd, 12.0_sd);
      emitter.setSpeed(60.0_sd, 20.0_sd);
      emitter.setLifespan(3.5_sd, 0.8_sd);
      emitter.setSize(12.0_sd, 70.0_sd, 0.3_sd);
      emitter.setColors(Color::of(0.55_sd, 0.55_sd, 0.6_sd, 0.35_sd), Color::of(0.75_sd, 0.75_sd, 0.8_sd, 0.0_sd));
      emitter.setFade(0.15_sd, 0.5_sd);
      emitter.setShape(ParticleShape::CIRCLE);
      return(30.0_sd);
   }

   /** The affectors preset @p which uses, beside the gravity slider's. */
   static Array<Affector> forces(sint which, Size size) {
      if (which == SPARKS) {
         return(Array<Affector>::of(Affector::friction(1.5_sd)));
      }
      if (which == SNOW || which == SMOKE) {
         return(Array<Affector>::of(Affector::wander(which == SNOW ? 40.0_sd : 25.0_sd)));
      }
      if (which == CONFETTI) {
         return(Array<Affector>::of(Affector::friction(0.6_sd),
                                    Affector::killOutside(Rectangle(-50.0_sd, -2000.0_sd, size.width() + 100.0_sd,
                                                                    size.height() + 2050.0_sd))));
      }
      return(Array<Affector>());
   }

   static sdouble gravityOf(sint which) {
      const Array<sdouble> pulls = Array<sdouble>::of(500.0_sd, 200.0_sd, 0.0_sd, 600.0_sd, 0.0_sd);

      return(pulls[which]);
   }

   static SafePointer<Component> particlesPane(SafePointer<LogView> log) {
      // The view beside its controls where there is room, above them on a phone: side by side there, the controls were
      // squeezed to bare thumbs and chevrons and Reset fell off the edge.
      SafePointer<AdaptiveRow> pane = SafePointer<AdaptiveRow>::create(640.0_sd, 16.0_sd);
      ParticleSystem           system;
      Emitter emitter;
      SafePointer<ParticleView>      view = SafePointer<ParticleView>::create(system);
      SafePointer<FormLayout>        form = SafePointer<FormLayout>::create();
      SafePointer<ComboBox<String> > kind = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<DefaultListModel<String> >::create(
                                            Array<String>::of("Fountain"_s, "Sparks"_s, "Snow"_s, "Confetti"_s,
                                                              "Smoke"_s))));
      SafePointer<ComboBox<String> > shape = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<DefaultListModel<String> >::create(
                                            Array<String>::of("Preset's own"_s, "Circles"_s, "Squares"_s,
                                                              "Sparks"_s))));
      SafePointer<Slider>     rate              = SafePointer<Slider>::create(0.0_sd, 400.0_sd, 120.0_sd);
      SafePointer<Slider>     gravity           = SafePointer<Slider>::create(0.0_sd, 1000.0_sd, 500.0_sd);
      SafePointer<CheckBox>   paused            = SafePointer<CheckBox>::create("Pause"_s);
      SafePointer<CheckBox>   off               = SafePointer<CheckBox>::create("Disable the view"_s);
      SafePointer<CheckBox>   still             = SafePointer<CheckBox>::create("Reduce motion"_s);
      SafePointer<Label>      count             = SafePointer<Label>::create("0 particles"_s);
      SafePointer<WrapLayout> actions           = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
      SafePointer<Column>     controls          = SafePointer<Column>::create(10.0_sd);
      SafePointer<DynamicArray<Affector> > held = SafePointer<DynamicArray<Affector> >::create();
      const WeakPointer<ParticleView>      weakView(view);
      const WeakPointer<ComboBox<String> > weakKind(kind);
      const WeakPointer<ComboBox<String> > weakShape(shape);
      const WeakPointer<Slider>            weakRate(rate);
      const WeakPointer<Slider>            weakGravity(gravity);
      const WeakPointer<Label>             weakCount(count);
      // Held weakly by the listeners on them: a box whose own listener held it would never be let go.
      const WeakPointer<CheckBox> weakPaused(paused);
      const WeakPointer<CheckBox> weakOff(off);
      const WeakPointer<CheckBox> weakStill(still);

      system.addEmitter(emitter);
      view->setLayoutParameters(view->layoutParameters().withGrow(2.0_sd).withShrink(1.0_sd));
      // The forces of the preset and the gravity slider: all taken out and put back whenever either changes.
      Function<void()> applyForces([system, held, weakKind, weakGravity, weakView]() mutable {
                                   SafePointer<ComboBox<String> > which = weakKind.lock();
                                   SafePointer<Slider>            pull  = weakGravity.lock();
                                   SafePointer<ParticleView>      shown = weakView.lock();

                                   if (!which || !pull || !shown) {
                                      return;
                                   }
                                   for (sint i = 0_si; i < held->size(); ++i) {
                                      (void)system.removeAffector(held.get()[i]);
                                   }
                                   held->clear();
                                   const Size size             = shown->bounds().size();
                                   const Array<Affector> extra = forces(which->selectedIndex(), size);

                                   for (sint i = 0_si; i < extra.length(); ++i) {
                                      held->add(extra[i]);
                                   }
                                   if (pull->value() > 0.0_sd) {
                                      held->add(Affector::gravity(90.0_sd, pull->value()));
                                   }
                                   for (sint i = 0_si; i < held->size(); ++i) {
                                      system.addAffector(held.get()[i]);
                                   }
            });
      Function<void()> applyShape([emitter, weakShape, weakKind, weakView]() mutable {
                                  SafePointer<ComboBox<String> > look  = weakShape.lock();
                                  SafePointer<ComboBox<String> > which = weakKind.lock();
                                  SafePointer<ParticleView>      shown = weakView.lock();

                                  if (!look || !which || !shown) {
                                     return;
                                  }
                                  const sint chosen = look->selectedIndex();

                                  if (chosen <= 0_si) {
                                     (void)preset(emitter, which->selectedIndex(), shown->bounds().size());
                                  } else {
                                     const Array<ParticleShape> shapes = Array<ParticleShape>::of(
                                        ParticleShape::CIRCLE, ParticleShape::SQUARE, ParticleShape::SPARK);

                                     emitter.setShape(shapes[chosen - 1_si]);
                                  }
            });
      // A preset sets the emitter, its forces and the sliders to its own.
      Function<void()> choose([emitter, system, weakKind, weakRate, weakGravity, weakView, applyForces, applyShape,
                               log]() mutable {
                              SafePointer<ComboBox<String> > which = weakKind.lock();
                              SafePointer<Slider>            speed = weakRate.lock();
                              SafePointer<Slider>            pull  = weakGravity.lock();
                              SafePointer<ParticleView>      shown = weakView.lock();

                              if (!which || !speed || !pull || !shown) {
                                 return;
                              }
                              const sint picked   = Math::max(0_si, which->selectedIndex());
                              const sdouble usual = preset(emitter, picked, shown->bounds().size());

                              system.clear();
                              speed->setValue(usual);
                              emitter.setRate(usual);
                              pull->setValue(gravityOf(picked));
                              applyForces.apply();
                              applyShape.apply();
                              log->append(String::format("Preset: {}"_s, which->selectedItem().orElse(String::EMPTY)));
            });

      (void)kind->addEventListener(EventType::VALUE_CHANGED, onEvent(choose));
      (void)shape->addEventListener(EventType::VALUE_CHANGED,
                                    onEvent(Function<void()>([applyShape, weakShape, log]() mutable {
            SafePointer<ComboBox<String> > look = weakShape.lock();

            applyShape.apply();
            if (look) {
               log->append(String::format("Shape: {}"_s, look->selectedItem().orElse(String::EMPTY)));
            }
         })));
      (void)rate->addEventListener(EventType::VALUE_CHANGED,
                                   onEvent(Function<void()>([emitter, weakRate, log]() mutable {
            SafePointer<Slider> speed = weakRate.lock();

            if (speed) {
               emitter.setRate(speed->value());
               log->append(String::format("Rate: {:.0f} a second"_s, speed->value()));
            }
         })));
      (void)gravity->addEventListener(EventType::VALUE_CHANGED,
                                      onEvent(Function<void()>([applyForces, weakGravity, log]() mutable {
            SafePointer<Slider> pull = weakGravity.lock();

            applyForces.apply();
            if (pull) {
               log->append(String::format("Gravity: {:.0f}"_s, pull->value()));
            }
         })));
      (void)paused->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakView, weakPaused, log]()
                                                                                        mutable {
            SafePointer<ParticleView> shown  = weakView.lock();
            SafePointer<CheckBox>     paused = weakPaused.lock();

            if (shown && paused) {
               if (paused->isSelected()) {
                  shown->pause();
               } else {
                  shown->play();
               }
               log->append(paused->isSelected() ? "Paused: the particles hold where they are"_s : "Playing"_s);
            }
         })));
      (void)off->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakView, weakOff, log]() mutable {
            SafePointer<ParticleView> shown = weakView.lock();
            SafePointer<CheckBox>     off   = weakOff.lock();

            if (shown && off) {
               shown->setEnabled(!off->isSelected());
               log->append(off->isSelected() ? "View disabled: it dims and plays on"_s : "View enabled"_s);
            }
         })));
      (void)still->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakStill, weakView, log]()
                                                                                       mutable {
            SafePointer<CheckBox> still = weakStill.lock();

            if (!still) {
               return;
            }
            if (still->isSelected()) {
               Animator::instance().setMotionReduced(true);
            } else {
               Animator::instance().followDesktopMotion();
            }
            SafePointer<ParticleView> shown = weakView.lock();

            if (shown) {
               shown->invalidatePaint();   // the paint that follows plays on when motion is allowed again
            }
            log->append(Animator::instance().isMotionReduced() ? "Reduced motion: the effect holds still"_s : "Motion allowed"_s);
         })));
      actions->addChild(button("Burst"_s, Function<void()>([emitter, log]() mutable {
            emitter.burst(100_si);
            log->append("Burst of 100"_s);
         })));
      actions->addChild(button("Clear"_s, Function<void()>([system, log]() mutable {
            system.clear();
            log->append("Cleared"_s);
         })));
      actions->addChild(button("Reset"_s, Function<void()>([weakKind, weakShape, weakPaused, weakOff, weakStill, choose,
                                                            log]() mutable {
            SafePointer<ComboBox<String> > which  = weakKind.lock();
            SafePointer<ComboBox<String> > look   = weakShape.lock();
            SafePointer<CheckBox>          paused = weakPaused.lock();
            SafePointer<CheckBox>          off    = weakOff.lock();
            SafePointer<CheckBox>          still  = weakStill.lock();

            if (paused && off && still) {
               paused->setSelected(false);
               off->setSelected(false);
               still->setSelected(false);
            }
            // Choosing the first preset applies it; applied again here as well, Reset logged it twice.
            const sbool already = !which || which->selectedIndex() == 0_si;

            if (which && look) {
               look->selectIndex(0_si);
               which->selectIndex(0_si);
            }
            if (already) {
               choose.apply();
            }
            log->append("Reset"_s);
         })));
      form->addRow("Preset"_s, kind);
      form->addRow("Shape"_s, shape);
      form->addRow("Rate a second"_s, rate);
      form->addRow("Gravity"_s, gravity);
      controls->addChild(form);
      controls->addChild(paused);
      controls->addChild(off);
      controls->addChild(still);
      controls->addChild(actions);
      controls->addChild(count);
      SafePointer<ScrollView> side = SafePointer<ScrollView>::create(SafePointer<Component>(controls));

      side->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      side->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      side->setLayoutParameters(side->layoutParameters().withGrow(1.0_sd));
      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
      pane->addChild(view);
      pane->addChild(side);
      kind->selectIndex(0_si);
      shape->selectIndex(0_si);
      // Four times a second: the count, and the emitter kept where the preset puts it as the view is resized. Weak
      // handles only, rescheduled by a function rather than a closure holding itself, so nothing outlives the window.
      tickLater(emitter, weakView, weakCount, weakKind, weakShape, weakRate, Size(0.0_sd, 0.0_sd));
      return(pane);
   }

   /**
    * One tick a quarter of a second from now, then the next: shows how many particles are alive, and when the view
    * has been resized puts @p emitter back where its preset belongs -- with the rate and shape the controls say,
    * keeping the particles alive -- having last seen the view @p laidOut big. Ends when the window has gone.
    */
   static void tickLater(Emitter emitter, WeakPointer<ParticleView> weakView, WeakPointer<Label> weakCount,
                         WeakPointer<ComboBox<String> > weakKind, WeakPointer<ComboBox<String> > weakShape,
                         WeakPointer<Slider> weakRate, Size laidOut) {
      EventQueue::current().invokeLater(Function<void()>([emitter, weakView, weakCount, weakKind, weakShape, weakRate,
                                                          laidOut]() mutable {
            SafePointer<ParticleView>      shown = weakView.lock();
            SafePointer<Label>             text  = weakCount.lock();
            SafePointer<ComboBox<String> > which = weakKind.lock();
            SafePointer<ComboBox<String> > look  = weakShape.lock();
            SafePointer<Slider>            speed = weakRate.lock();

            if (!shown || !text || !which || !look || !speed) {
               return;   // the window has gone: no next tick
            }
            const Size size = shown->bounds().size();

            if (!size.equals(laidOut) && size.width() > 0.0_sd) {
               (void)preset(emitter, Math::max(0_si, which->selectedIndex()), size);
               emitter.setRate(speed->value());
               if (look->selectedIndex() > 0_si) {
                  const Array<ParticleShape> shapes = Array<ParticleShape>::of(ParticleShape::CIRCLE,
                                                                               ParticleShape::SQUARE,
                                                                               ParticleShape::SPARK);

                  emitter.setShape(shapes[look->selectedIndex() - 1_si]);
               }
            }
            text->setText(String::format("{} particles alive"_s, shown->system().particleCount()));
            tickLater(emitter, weakView, weakCount, weakKind, weakShape, weakRate, size);
         }), Duration::ofMillis(250_sl));
   }

   /** A picture 1600 units square: a checkerboard with a grid of numbered squares, to see it move. */
   static Image bigPicture() {
      const sint           side = 1600_si;
      DynamicArray<subyte> bytes(side * side * 4_si);

      for (sint y = 0_si; y < side; ++y) {
         for (sint x = 0_si; x < side; ++x) {
            const sbool   dark  = ((x / 100_si) + (y / 100_si)) % 2_si == 0_si;
            const sdouble along = static_cast<sdouble>(x) / static_cast<sdouble>(side);
            const sdouble down  = static_cast<sdouble>(y) / static_cast<sdouble>(side);

            bytes.add(static_cast<subyte>(Math::round((dark ? 0.25_sd : 0.85_sd) * (0.5_sd + along / 2.0_sd) * 255.0_sd)));
            bytes.add(static_cast<subyte>(Math::round((dark ? 0.35_sd : 0.9_sd) * 255.0_sd)));
            bytes.add(static_cast<subyte>(Math::round((dark ? 0.5_sd : 0.95_sd) * (0.5_sd + down / 2.0_sd) * 255.0_sd)));
            bytes.add(255_sub);
         }
      }
      return(Image(Bitmap(side, side, Bitmap::PixelFormat::RGBA8, bytes.releaseAsArray())));
   }

   static SafePointer<Component> scrollingPane() {
      SafePointer<Column>    pane  = SafePointer<Column>::create(10.0_sd);
      SafePointer<Row>       both  = SafePointer<Row>::create(16.0_sd);
      SafePointer<Column>    rows  = SafePointer<Column>::create(4.0_sd);
      SafePointer<ImageView> image = SafePointer<ImageView>::create(bigPicture());
      SafePointer<Label>     note  = SafePointer<Label>::create(
         "Flick the list and pull it past an end; drag the picture and let go while moving."_s);

      for (sint i = 1_si; i <= 80_si; ++i) {
         rows->addChild(SafePointer<Label>::create(String::format("Row {} of 80"_s, i)));
      }
      SafePointer<ScrollView> list = SafePointer<ScrollView>::create(SafePointer<Component>(rows));

      list->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      list->setLayoutParameters(list->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      image->setNavigable(true);
      image->setLayoutParameters(image->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      both->setLayoutParameters(both->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      both->addChild(list);
      both->addChild(image);
      pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
      pane->addChild(note);
      pane->addChild(both);
      return(pane);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round9Playground)
