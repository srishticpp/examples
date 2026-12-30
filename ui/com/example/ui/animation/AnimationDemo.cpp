// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: an animation playground -- every piece of the animation engine
// on one screen, as a showcase and as a hand-held regression check.
//
// A value that moves over time is an Animation: a duration, an Easing that
// shapes the progress, and a frame callback handed that progress -- or, through
// the typed factories, a setter handed the value interpolated between two ends.
// The Animator steps every running animation on one shared tick and schedules
// nothing while nothing runs. A Timeline runs animations one after another or
// all at once. Each tab exercises one part of that:
//
//   Easing      -- one value through the chosen curve, along the chosen motion,
//                  with repeat, alternate, a drag preview and a mid-run retarget
//   Properties  -- position, opacity, scale, rotation and colour, all at once
//   Spring      -- a damped spring whose stiffness and damping are sliders
//   Keyframes   -- a run through several values with a curve per segment
//   Sequences   -- animations chained with delays, then the way back
//   Path        -- a point along a circle and along a cubic Bezier curve
//   Performance -- a crowd of a hundred, five hundred or a thousand runs
//
// Shape, colour, size and motion are independent of the curve and of each
// other: any shape follows any motion through any easing. The motion is how
// the preview places a run's progress -- across, down, diagonally, round a
// circle, along a Bezier, as a turn, a pulse or a drop that bounces off a
// floor when a spring overshoots -- so the animation itself is the same one
// for all eight. The duration is a slider, an exact field and presets.
// Spring tuning and the crowd's size sit in a collapsible Advanced panel, and
// a control a tab does not use is disabled there. An event log keeps the last
// starts, pauses, resumes, completions and cuts.
//
// The inspector under the preview shows the value the moving animation last
// reported and its eased progress -- on Keyframes, Sequences and Path the
// current child's, on Properties the position's while the others move beside
// it, n/a where a setter is handed a value and no progress -- with the
// elapsed time and the run's linear progress, and what the frames measured:
// the frame interval, the rate it implies, and how many were late.
//
// Only public APIs are used, and nothing here is a second engine. Where the
// engine has no API for something the playground shows, the playground says
// so instead of working around it:
//   - seeking: neither Animation nor Timeline has a seek(); on the Easing and
//     Spring tabs dragging the timeline stops any run and previews the value
//     at that time through the curve alone, and on the other tabs it says so
//     and leaves the run be;
//   - a parameterised spring: Easing::spring() is one curve; the Spring tab
//     builds its own through Easing::of(), which is the engine's own seam;
//   - keyframes: there is no keyframe type; a run through several values is
//     a Timeline::sequence() of one animation per segment;
//   - a path: there is no path type; the Path tab and the Bezier motion
//     evaluate their curves themselves, with Interpolators doing the blending,
//     and by the curve's parameter -- not reparameterised by arc length, so
//     the speed along the curve is not constant;
//   - frame statistics: the Animator keeps none; the run's clock -- one more
//     linear animation on the same tick -- measures the interval between its
//     own frames, and is the one reporter, so the inspector moves through
//     delays and through children that report nothing; beside one animation
//     it runs as that animation does, and beside a timeline it repeats until
//     the timeline's end stops it, since the two may end on different ticks;
//   - a timeline's own pause, resume, finish and elapsed time: Timeline has
//     none, so Pause, Resume and End act on each animation of the run, and the
//     playground keeps the run's clock itself;
//   - a repeating or nested timeline: Timeline provides neither, which is why
//     Repeat and Alternate do not apply on the composed tabs;
//   - pausing a timeline: Pause pauses the animations running at that moment,
//     so a sequence's child that its predecessor hands to in that same tick
//     starts unpaused -- a Timeline::pause() would hold the hand-off too.
//
// The callbacks that touch a component capture it weakly. The animations live
// in the playground's own state beside the components, and a strong capture
// there would be a cycle that kept the window's content alive after the window.
// The one strong hold on the playground is the Play button's listener: the
// playground holds no button strongly, so that hold is not a cycle, and it is
// what keeps the playground alive as long as the window shows it.
#include "com/example/ui/animation/FrameStats.hpp"
#include "com/example/ui/animation/Page.hpp"
#include "com/example/ui/animation/Playground.hpp"
#include "com/example/ui/animation/Preview.hpp"
#include "com/example/ui/animation/Stage.hpp"
#include "com/example/ui/animation/Subject.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::animation {

class AnimationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Playground>    parts = SafePointer<Playground>::create();
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Animation"_s);

      shell->setSubtitle("Easing, keyframes, springs, timelines, paths and a crowd, on one engine"_s);
      shell->setContent(build(parts));
      shell->setStatusText("Play runs the chosen tab; drag the timeline to preview a time; the inspector "
                           "shows the value, the progress and the frame interval"_s);
      shell->setCentredBounds(Stage::PREVIEW_WIDTH + 56.0_sd, 990.0_sd);
      shell->open();
   }

private:
   /// What the shape, colour and motion boxes offer; Stage::shapePath, Stage::colourAt and Stage::motionCentre read
   /// the chosen index.
   static inline const Array<String> SHAPE_NAMES = Array<String>::of(
      "Square"_s, "Circle"_s, "Triangle"_s, "Star"_s, "Pill"_s, "Diamond"_s, "Ring"_s, "Hexagon"_s);
   static inline const Array<String> MOTION_NAMES = Array<String>::of(
      "Horizontal"_s, "Vertical"_s, "Diagonal"_s, "Circular"_s, "Bezier"_s, "Rotation"_s, "Scale / pulse"_s,
      "Bounce"_s);
   static inline const Array<String> COLOUR_NAMES = Array<String>::of(
      "Blue"_s, "Orange"_s, "Green"_s, "Purple"_s, "Red"_s, "Teal"_s);
   static inline const Array<String> EASING_NAMES = Array<String>::of(
      "linear"_s, "easeInQuad"_s, "easeOutQuad"_s, "easeInOutQuad"_s, "easeInCubic"_s, "easeOutCubic"_s,
      "easeInOutCubic"_s, "smoothStep"_s, "spring"_s);

   static constexpr sint EASING_TAB            = 0_si;
   static constexpr sint SPRING_TAB            = 2_si;
   static constexpr sint CROWD_TAB             = 6_si;
   static inline const Array<String> TAB_NAMES = Array<String>::of(
      "Easing"_s, "Properties"_s, "Spring"_s, "Keyframes"_s, "Sequences"_s, "Path"_s, "Performance"_s);

   static Easing easingAt(sint index) {
      const Array<Easing> curves = Array<Easing>::of(
         Easing::linear(), Easing::easeInQuad(), Easing::easeOutQuad(), Easing::easeInOutQuad(), Easing::easeInCubic(),
         Easing::easeOutCubic(), Easing::easeInOutCubic(), Easing::smoothStep(), Easing::spring());

      return(curves[index < 0_si || index >= curves.length() ? 0_si : index]);
   }

   static Easing chosenEasing(const SafePointer<Playground>& parts) {
      return(easingAt(parts->getEasing()->selectedIndex()));
   }

   /** @brief The Spring tab's curve: a damped spring built from the sliders through the engine's own seam. */
   static Easing springFrom(const SafePointer<Playground>& parts) {
      const sdouble stiffness = parts->getStiffness()->value();
      const sdouble damping   = parts->getDamping()->value();

      return(Easing::of(String::format("spring(stiffness={:.1f}, damping={:.1f})"_s, stiffness, damping),
                        Function<sdouble(sdouble)>([stiffness, damping](sdouble t) {
            // Exactly one at the end, as every curve must be, so the last frame
            // lands on its value; the damping slider starts high enough that the
            // curve is within a percent of one by then.
            return (t >= 1.0_sd ? 1.0_sd : 1.0_sd - Math::exp(-damping * t) * Math::cos(stiffness * t));
         })));
   }

   static slong durationMillis(const SafePointer<Playground>& parts) {
      return(static_cast<slong>(parts->getDuration()->value()));
   }

   /**
    * @brief How long the run Play would start on the chosen tab is: what each tab's run works out
    *        from the duration, so the timeline at rest shows the length the next run will have.
    */
   static slong nextLength(const SafePointer<Playground>& parts) {
      const slong duration = durationMillis(parts);

      switch (parts->getTabs()->selectedIndex()) {
      case 3:   // Keyframes: three segments, the duration shared among them
         return((duration / 3_sl) * 3_sl);

      case 4:   // Sequences: two delays, then the four children in turn
         return(300_sl + duration / 2_sl + duration / 4_sl + duration / 4_sl + duration / 2_sl);

      case 5:   // Path: round the circle, then along the curve, half each
         return((duration / 2_sl) * 2_sl);

      case 6:   // Performance: the timeline shows the time within the slowest member's play
         return(1500_sl);

      default:
         return(duration);
      }
   }

   static sbool anyRunning(const SafePointer<Playground>& parts) {
      for (sint i = 0_si; i < parts->getParts().size(); ++i) {
         if (parts->getParts()[i].isRunning()) {
            return(true);
         }
      }
      return(false);
   }

   /** @brief The run's elapsed time, pauses left out; within the current play when it repeats. */
   static slong elapsedMillis(const SafePointer<Playground>& parts) {
      if (parts->getStartNanos() == 0_sl) {
         return(0_sl);
      }
      const slong now     = parts->isPaused() ? parts->getPausedAtNanos() : System::nanoTime();
      const slong elapsed = (now - parts->getStartNanos() - parts->getPausedNanos()) / 1000000_sl;

      if (parts->isRepeating() && parts->getTotalMillis() > 0_sl) {
         return(elapsed % parts->getTotalMillis());
      }
      // Not capped here: the timeline and the inspector cap what they show.
      return(elapsed);
   }

   static void showTimeline(SafePointer<Playground> parts, slong elapsed, slong total) {
      parts->setSyncing(true);
      parts->getTimeline()->setRange(0.0_sd, static_cast<sdouble>(Math::max(1_sl, total)));
      parts->getTimeline()->setValue(static_cast<sdouble>(Math::min(elapsed, total)));
      parts->setSyncing(false);
      parts->getTimelineCaption()->setText(String::format("{} / {} ms"_s, Math::min(elapsed, total), total));
   }

   static void inspect(SafePointer<Playground> parts, const String& value, slong elapsed, sdouble linear,
                       sdouble eased) {
      const FrameStats stats = parts->getStats();
      const sdouble    rate  = stats.getFrameMillis() > 0.0_sd ? 1000.0_sd / stats.getFrameMillis() : 0.0_sd;
      // A crowd has no one eased progress: NaN says so.
      const String shaped = Double::isNaN(eased) ? "n/a"_s : String::format("{:.3f}"_s, eased);

      parts->getValueField()->setText(value);
      parts->getElapsedField()->setText(String::format("{} ms"_s, elapsed));
      parts->getProgressField()->setText(String::format("{:.3f}"_s, linear));
      parts->getEasedField()->setText(shaped);
      parts->getFrameField()->setText(stats.getFrames() == 0_si ? "--"_s
                                      : String::format("{:.1f} ms"_s, stats.getFrameMillis()));
      parts->getRateField()->setText(rate > 0.0_sd ? String::format("{:.0f}"_s, rate) : "--"_s);
      parts->getLateField()->setText(String::format("{} of {}"_s, stats.getLate(), stats.getFrames()));
   }

   /** @brief The timeline and the inspector, from the run's clock and what the moving animations last showed. */
   static void refresh(SafePointer<Playground> parts) {
      const slong   elapsed = elapsedMillis(parts);
      const sdouble byTime  = static_cast<sdouble>(elapsed) /
                              static_cast<sdouble>(Math::max(1_sl, parts->getTotalMillis()));
      const sdouble linear = parts->getClock().isNull() ? 0.0_sd :
                             parts->isClockTheRun() ? parts->getClock().progress() : Math::min(1.0_sd, byTime);

      // A run lasts its length -- a sequence too, which carries each hand-off's overshoot on: the tick
      // that ends it may read a little past it, which is no part of the run.
      const slong shown = Math::min(elapsed, parts->getTotalMillis());

      showTimeline(parts, elapsed, parts->getTotalMillis());
      inspect(parts, parts->getValue(), shown, linear, parts->getEased());
   }

   /** @brief What a moving animation shows the inspector: its value, and the eased progress that gave it. */
   static void report(SafePointer<Playground> parts, const String& value, sdouble eased) {
      parts->setValue(value);
      parts->setEased(eased);
   }

   /** @brief Notes a lifecycle event in the log, newest first, timed from the playground's start. */
   static void logEvent(SafePointer<Playground> parts, const String& what) {
      const sdouble at = static_cast<sdouble>(System::nanoTime() - parts->getLogOrigin()) / 1000000000.0_sd;

      parts->getLog().add(String::format("{:.2f} s    {}"_s, at, what));
      if (parts->getLog().size() > 50_si) {
         parts->getLog().removeAt(0_si);
      }
      for (sint i = 0_si; i < parts->getLogLines().size(); ++i) {
         const sint index = parts->getLog().size() - 1_si - i;

         parts->getLogLines()[i]->setText(index >= 0_si ? parts->getLog()[index] : String::EMPTY);
      }
   }

   /** @brief A subject at its start: drawn as the appearance controls say, moved as the motion says on Easing and
    *        Spring. */
   static Subject freshSubject(const SafePointer<Playground>& parts) {
      const sint tab = parts->getTabs()->selectedIndex();
      Subject    subject;

      subject.setShape(Math::max(0_si, parts->getShape()->selectedIndex()));
      subject.setTint(Stage::colourAt(parts->getColour()->selectedIndex()));
      subject.setSize(parts->getSize()->value());
      const sbool moving = tab == EASING_TAB || tab == SPRING_TAB;

      subject.setMotion(moving ? Math::max(0_si, parts->getMotion()->selectedIndex()) : 0_si);
      return(subject);
   }

   static void setPauseCaption(SafePointer<Playground> parts, const String& caption) {
      if (SafePointer<Button> button = parts->getPause().lock()) {
         button->setText(caption);
      }
   }

   static void stopAll(SafePointer<Playground> parts) {
      if (!parts->getTimelineRun().isNull()) {
         parts->getTimelineRun().stop();
      }
      for (sint i = 0_si; i < parts->getParts().size(); ++i) {
         parts->getParts()[i].stop();
      }
   }

   /** @brief Back to rest: nothing running, nothing held, the subject at its start, the clocks at nought. */
   static void resetTo(SafePointer<Playground> parts, slong totalMillis) {
      stopAll(parts);
      parts->setParts(DynamicArray<Animation>());
      parts->setTimelineRun(Timeline(null));
      parts->setClock(Animation(null));
      parts->setScrubbed(-1.0_sd);
      parts->setValue("0.000"_s);
      parts->setEased(0.0_sd);
      parts->setCrowdAt(DynamicArray<Point>());
      parts->getPreview()->setCrowd(DynamicArray<Point>());
      parts->getPreview()->setPath(Path(null));
      parts->getPreview()->setSubject(freshSubject(parts));
      parts->getStats().reset();
      parts->setStartNanos(0_sl);
      parts->setPausedNanos(0_sl);
      parts->setPaused(false);
      parts->setRepeating(false);
      parts->setTotalMillis(totalMillis);
      showTimeline(parts, 0_sl, parts->getTotalMillis());
      inspect(parts, "0.000"_s, 0_sl, 0.0_sd, 0.0_sd);
      setPauseCaption(parts, "Pause"_s);
      parts->getStatus()->setText(String::format("At rest; animations under way: {}"_s,
                                                 Animator::instance().runningCount()));
   }

   /** @brief Back to rest, the timeline as long as the duration says. */
   static void reset(SafePointer<Playground> parts) {
      resetTo(parts, nextLength(parts));
   }

   /** @brief What every run's end tells the status line, and the pause button. */
   static Function<void(sbool)> finished(WeakPointer<Playground> weak, const String& what) {
      return(Function<void(sbool)>([weak, what](sbool completed) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               held->getStatus()->setText(String::format("{} {}: finished({})"_s, what,
                                                         completed ? "completed"_s : "cut short"_s, completed));
               logEvent(held, String::format("{}: {}"_s, what, completed ? "completed"_s : "cut short"_s));
               held->setPaused(false);
               setPauseCaption(held, "Pause"_s);
               if (!held->getClock().isNull()) {
                  // The run is over: so is its clock. Beside one animation that came to its end the
                  // clock goes to its end too -- the tick stepped the run first, and the clock is a
                  // frame behind -- without that frame counting; beside a timeline it stops.
                  if (completed && held->isClockTheRun()) {
                     const FrameStats measured = held->getStats().clone();

                     held->getClock().finish();
                     held->setStats(measured);
                  } else {
                     held->getClock().stop();
                  }
               }
               refresh(held);   // the last frames' values, which may have come after the clock's
            }
         }));
   }

   /** @brief A frame that moves the subject along the track, and reports. */
   static Function<void(sdouble)> alongTrack(WeakPointer<Playground> weak) {
      return(Function<void(sdouble)>([weak](sdouble eased) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               subject.setAlong(eased);
               held->getPreview()->setSubject(subject);
               report(held, String::format("{:.3f}"_s, eased), eased);
            }
         }));
   }

   /**
    * @brief A frame that moves one property of the subject: the setter the typed factories want.
    *        A named one reports its value to the inspector, with no eased progress -- a setter is
    *        handed the value, not the progress; an unnamed one moves beside another that reports.
    */
   static Function<void(sdouble)> subjectSetter(WeakPointer<Playground> weak, const String& name,
                                                Function<void(Subject&, sdouble)> apply) {
      return(Function<void(sdouble)>([weak, name, apply](sdouble value) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               apply.apply(subject, value);
               held->getPreview()->setSubject(subject);
               if (!name.isEmpty()) {
                  report(held, String::format("{} {:.2f}"_s, name, value), Double::NaN);
               }
            }
         }));
   }

   /**
    * @brief Starts what was built -- a timeline when there is one, else each part -- and the run's
    *        clock beside it, repeating and alternating as the run does so its progress is the run's.
    */
   static void begin(SafePointer<Playground> parts, slong totalMillis, sbool repeating, sbool alternating = false) {
      WeakPointer<Playground>       weak(parts);
      const DynamicArray<Animation> all = parts->getParts().clone();
      Animation clock(Duration::ofMillis(Math::max(1_sl, totalMillis)));

      // Beside a timeline the clock goes on until the timeline's end stops it (finished()).
      const sbool composed = !parts->getTimelineRun().isNull();

      clock.setEasing(Easing::linear()).setAlternating(alternating && !composed);
      if (repeating || composed) {
         clock.setRepeatCount(Animation::INFINITE_REPEAT);
      }
      parts->setClockTheRun(!composed);
      clock.onFrame(Function<void(sdouble)>([weak](sdouble) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               held->getStats().note();
               refresh(held);
            }
         }));
      parts->setClock(clock);
      parts->getParts().add(clock);
      parts->setTotalMillis(totalMillis);
      parts->setRepeating(repeating);
      parts->setStartNanos(System::nanoTime());
      showTimeline(parts, 0_sl, totalMillis);
      if (!parts->getTimelineRun().isNull()) {
         parts->getTimelineRun().start();
      } else {
         for (sint i = 0_si; i < all.size(); ++i) {
            Animation one = all[i];

            one.start();
         }
      }
      clock.start();
   }

   // ========== The tabs' runs ==========

   /** @brief Easing and Spring: one property across the track, the curve given, repeat and alternate as asked. */
   static void playEasing(SafePointer<Playground> parts, Easing easing, const String& what) {
      WeakPointer<Playground> weak(parts);
      const sbool             repeat = parts->getRepeat()->isSelected();
      Animation run(Duration::ofMillis(durationMillis(parts)));

      run.setEasing(easing);
      if (repeat) {
         run.setRepeatCount(Animation::INFINITE_REPEAT);
      }
      run.setAlternating(parts->getAlternate()->isSelected());
      run.onFrame(alongTrack(weak)).onFinished(finished(weak, what));
      parts->getParts().add(run);
      begin(parts, durationMillis(parts), repeat, parts->getAlternate()->isSelected());
   }

   /** @brief Properties: position, opacity, scale, rotation and colour, each its own animation, all at once. */
   static void playProperties(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      const Duration          length = Duration::ofMillis(durationMillis(parts));
      Timeline  all = Timeline::parallel();
      Animation along(length);

      along.setEasing(Easing::easeInOutCubic()).onFrame(alongTrack(weak));
      auto opacityOf = Function<void(Subject&, sdouble)>([](Subject& s, sdouble v) {
            s.setOpacity(v);
         });
      auto scaleOf = Function<void(Subject&, sdouble)>([](Subject& s, sdouble v) {
            s.setScale(v);
         });
      auto angleOf = Function<void(Subject&, sdouble)>([](Subject& s, sdouble v) {
            s.setAngle(v);
         });

      Animation   fade  = Animation::ofDouble(1.0_sd, 0.35_sd, length, subjectSetter(weak, String::EMPTY, opacityOf));
      Animation   scale = Animation::ofDouble(1.0_sd, 1.6_sd, length, subjectSetter(weak, String::EMPTY, scaleOf));
      Animation   turn  = Animation::ofDouble(0.0_sd, 90.0_sd, length, subjectSetter(weak, String::EMPTY, angleOf));
      const Color from  = Stage::colourAt(parts->getColour()->selectedIndex());
      Animation   tint  = Animation::ofColor(from, from.equals(Stage::warm()) ? Stage::accent() : Stage::warm(), length,
                                             Function<void(Color)>([weak](Color color) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               subject.setTint(color);
               held->getPreview()->setSubject(subject);
            }
         }));

      scale.setEasing(Easing::spring());
      turn.setEasing(Easing::easeOutCubic());
      for (Animation part : Array<Animation>::of(along, fade, scale, turn, tint)) {
         all.add(part);
         parts->getParts().add(part);
      }
      all.onFinished(finished(weak, "Properties (parallel)"_s));
      parts->setTimelineRun(all);
      begin(parts, durationMillis(parts), false);
   }

   /** @brief Keyframes: the track in four values, a curve to each segment, the colour blended alongside. */
   static void playKeyframes(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      const Array<sdouble>    stops = Array<sdouble>::of(0.0_sd, 0.65_sd, 0.3_sd, 1.0_sd);
      const Array<Color>      tints = Array<Color>::of(Stage::accent(), Stage::warm(),
                                                       Color::of(0.45_sd, 0.35_sd, 0.85_sd),
                                                       Color::of(0.1_sd, 0.65_sd, 0.45_sd));
      const Array<Easing> curves = Array<Easing>::of(Easing::easeOutCubic(), Easing::easeInOutQuad(),
                                                     Easing::spring());
      const slong each = durationMillis(parts) / static_cast<slong>(stops.length() - 1_si);
      Timeline    run  = Timeline::sequence();

      for (sint i = 0_si; i + 1_si < stops.length(); ++i) {
         const sdouble from     = stops[i];
         const sdouble to       = stops[i + 1_si];
         const Color   tintFrom = tints[i];
         const Color   tintTo   = tints[i + 1_si];
         Animation     segment(Duration::ofMillis(each));

         segment.setEasing(curves[i]);
         segment.onFrame(Function<void(sdouble)>([weak, from, to, tintFrom, tintTo](sdouble eased) mutable {
               if (SafePointer<Playground> held = weak.lock()) {
                  Subject subject = held->getPreview()->subject();

                  subject.setAlong(Interpolators::lerp(from, to, eased));
                  subject.setTint(Interpolators::lerp(tintFrom, tintTo, eased));
                  held->getPreview()->setSubject(subject);
                  report(held, String::format("{:.3f}"_s, subject.getAlong()), eased);
               }
            }));
         run.add(segment);
         parts->getParts().add(segment);
      }
      run.onFinished(finished(weak, "Keyframes (sequence)"_s));
      parts->setTimelineRun(run);
      begin(parts, nextLength(parts), false);   // each segment's share, three times
   }

   /** @brief Sequences: across after a pause, a turn after another, a fade, then back -- one after another. */
   static void playSequences(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      const slong             total = durationMillis(parts);
      Timeline  run = Timeline::sequence();
      Animation across(Duration::ofMillis(total / 2_sl));

      across.setDelay(Duration::ofMillis(200_sl)).setEasing(Easing::easeInOutCubic()).onFrame(alongTrack(weak));
      auto angleOf = Function<void(Subject&, sdouble)>([](Subject& s, sdouble v) {
            s.setAngle(v);
         });
      auto opacityOf = Function<void(Subject&, sdouble)>([](Subject& s, sdouble v) {
            s.setOpacity(v);
         });

      Animation turn = Animation::ofDouble(0.0_sd, 180.0_sd, Duration::ofMillis(total / 4_sl),
                                           subjectSetter(weak, "angle"_s, angleOf));
      Animation fade = Animation::ofDouble(1.0_sd, 0.3_sd, Duration::ofMillis(total / 4_sl),
                                           subjectSetter(weak, "opacity"_s, opacityOf));
      Animation back(Duration::ofMillis(total / 2_sl));

      turn.setDelay(Duration::ofMillis(100_sl)).setEasing(Easing::easeOutQuad());
      back.setEasing(Easing::easeOutCubic()).onFrame(Function<void(sdouble)>([weak](sdouble eased) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               subject.setAlong(1.0_sd - eased);
               subject.setOpacity(Interpolators::lerp(0.3_sd, 1.0_sd, eased));
               subject.setAngle(Interpolators::lerp(180.0_sd, 0.0_sd, eased));
               held->getPreview()->setSubject(subject);
               report(held, String::format("{:.3f}"_s, subject.getAlong()), eased);
            }
         }));
      for (Animation part : Array<Animation>::of(across, turn, fade, back)) {
         run.add(part);
         parts->getParts().add(part);
      }
      run.onFinished(finished(weak, "Sequence"_s));
      parts->setTimelineRun(run);
      begin(parts, nextLength(parts), false);   // both delays, and the four durations in turn
   }

   /** @brief Path: half the run round a circle, half along a Bezier curve, drawn under the subject. */
   static void playPath(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      const slong             half = durationMillis(parts) / 2_sl;
      const Point             centre(Stage::PREVIEW_WIDTH * 0.28_sd, Stage::PREVIEW_HEIGHT / 2.0_sd);
      const sdouble           radius = 60.0_sd;
      // The curve begins where the circle starts and ends -- its rightmost point -- so the path is one.
      const Point p0(centre.x() + radius, centre.y());
      // Straight above p0, so the curve leaves the circle in the direction the circle arrives.
      const Point p1(p0.x(), 10.0_sd);
      const Point p2(Stage::PREVIEW_WIDTH * 0.75_sd, Stage::PREVIEW_HEIGHT - 10.0_sd);
      const Point p3(Stage::PREVIEW_WIDTH * 0.92_sd, Stage::PREVIEW_HEIGHT / 2.0_sd);

      parts->getPreview()->setPath(PathBuilder().addCircle(centre, radius).moveTo(p0).cubicTo(p1, p2, p3).build());
      // On the path from the start, not on the track until the first frame comes.
      Subject start = parts->getPreview()->subject();

      start.setAt(p0);
      parts->getPreview()->setSubject(start);
      Timeline  run = Timeline::sequence();
      Animation round(Duration::ofMillis(half));
      Animation curve(Duration::ofMillis(half));

      round.setEasing(Easing::easeInOutQuad())
      .onFrame(Function<void(sdouble)>([weak, centre, radius](sdouble eased) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               // Counter-clockwise on screen, so the square comes round to p0 moving up, as the curve leaves.
               const sdouble angle = -eased * 2.0_sd * Math::PI;
               Subject subject     = held->getPreview()->subject();

               subject.setAt(Point(centre.x() + radius * Math::cos(angle), centre.y() + radius * Math::sin(angle)));
               held->getPreview()->setSubject(subject);
               report(held, String::format("({:.0f}, {:.0f})"_s, subject.getAt().x(), subject.getAt().y()), eased);
            }
         }));
      curve.setEasing(Easing::smoothStep())
      .onFrame(Function<void(sdouble)>([weak, p0, p1, p2, p3](sdouble eased) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               subject.setAt(Stage::bezierAt(p0, p1, p2, p3, eased));
               held->getPreview()->setSubject(subject);
               report(held, String::format("({:.0f}, {:.0f})"_s, subject.getAt().x(), subject.getAt().y()), eased);
            }
         }));
      for (Animation part : Array<Animation>::of(round, curve)) {
         run.add(part);
         parts->getParts().add(part);
      }
      run.onFinished(finished(weak, "Path (sequence)"_s));
      parts->setTimelineRun(run);
      begin(parts, nextLength(parts), false);
   }

   /** @brief Performance: a crowd of runs, each its own animation on the animator's one tick, counted. */
   static void playCrowd(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      const Array<sint>       sizes = Array<sint>::of(100_si, 500_si, 1000_si);
      const sint count = sizes[Math::max(0_si, parts->getCrowdSize()->selectedIndex())];

      parts->setCrowdAt(DynamicArray<Point>(count));
      for (sint i = 0_si; i < count; ++i) {
         parts->getCrowdAt().add(Point(0.0_sd, 0.0_sd));
      }
      for (sint i = 0_si; i < count; ++i) {
         // Each its own lane and pace, so the crowd reads as a crowd.
         const sdouble lane  = 20.0_sd + static_cast<sdouble>(i % 50_si) * (Stage::PREVIEW_HEIGHT - 40.0_sd) / 49.0_sd;
         const slong   pace  = 600_sl + static_cast<slong>((i * 37_si) % 900_si);
         const sdouble left  = 16.0_sd + static_cast<sdouble>((i * 13_si) % 60_si);
         const sdouble right = Stage::PREVIEW_WIDTH - 16.0_sd - static_cast<sdouble>((i * 7_si) % 60_si);
         Animation     one   = Animation::ofPoint(Point(left, lane), Point(right, lane), Duration::ofMillis(pace),
                                                  Function<void(Point)>([weak, i, count](Point at) mutable {
               if (SafePointer<Playground> held = weak.lock()) {
                  if (i < held->getCrowdAt().size()) {
                     held->getCrowdAt()[i] = at;
                  }
                  if (i == 0_si) {
                     // One of them paints for all: they share the tick. Handing the preview
                     // the array hands it the storage (a DynamicArray copy shares), and the
                     // paint comes after the tick, so it sees every member's place -- a
                     // clone() here would freeze the others a tick behind.
                     held->getPreview()->setCrowd(held->getCrowdAt());
                     report(held, String::format("{} runs"_s, count), Double::NaN);
                  }
               }
            }));

         one.setEasing(Easing::easeInOutQuad()).setRepeatCount(Animation::INFINITE_REPEAT).setAlternating(true);
         parts->getParts().add(one);
      }
      // The crowd is the subject here: the shape stands aside.
      Subject hidden = freshSubject(parts);

      hidden.setOpacity(0.0_sd);
      parts->getPreview()->setSubject(hidden);
      // Endless: the timeline shows the time within the slowest member's play.
      begin(parts, nextLength(parts), true);
   }

   /** @brief Play: whatever the chosen tab shows, from the start. */
   static void play(SafePointer<Playground> parts) {
      reset(parts);
      switch (parts->getTabs()->selectedIndex()) {
      case EASING_TAB:
         playEasing(parts, chosenEasing(parts), "Easing run"_s);
         break;

      case 1:
         playProperties(parts);
         break;

      case SPRING_TAB:
         playEasing(parts, springFrom(parts), "Spring run"_s);
         break;

      case 3:
         playKeyframes(parts);
         break;

      case 4:
         playSequences(parts);
         break;

      case 5:
         playPath(parts);
         break;

      default:
         playCrowd(parts);
         break;
      }
      parts->getStatus()->setText(String::format("Playing; animations under way: {}"_s,
                                                 Animator::instance().runningCount()));
      logEvent(parts, String::format("Started: {}"_s, TAB_NAMES[parts->getTabs()->selectedIndex()]));
   }

   /** @brief Pause or resume the whole run: each of its animations, since a timeline has no pause() of its own. */
   static void pauseOrResume(SafePointer<Playground> parts) {
      if (parts->isPaused()) {
         for (sint i = 0_si; i < parts->getParts().size(); ++i) {
            parts->getParts()[i].resume();
         }
         parts->setPausedNanos(parts->getPausedNanos() + System::nanoTime() - parts->getPausedAtNanos());
         parts->setPaused(false);
         parts->getStats().setLastNanos(0_sl);   // the pause is not a late frame
         setPauseCaption(parts, "Pause"_s);
         parts->getStatus()->setText("Resumed"_s);
         logEvent(parts, "Resumed"_s);
         return;
      }
      if (!anyRunning(parts)) {
         parts->getStatus()->setText("Nothing to pause: no run is going"_s);
         return;
      }
      for (sint i = 0_si; i < parts->getParts().size(); ++i) {
         parts->getParts()[i].pause();
      }
      parts->setPaused(true);
      parts->setPausedAtNanos(System::nanoTime());
      setPauseCaption(parts, "Resume"_s);
      parts->getStatus()->setText("Paused: every animation of the run"_s);
      logEvent(parts, "Paused"_s);
   }

   /**
    * @brief End: the whole run at its end. A timeline has no finish(): each running animation is
    *        finished, and a sequence that starts its next child is finished again, until none runs.
    */
   static void end(SafePointer<Playground> parts) {
      if (!anyRunning(parts)) {
         parts->getStatus()->setText("Nothing to end: no run is going"_s);
         return;
      }
      if (parts->isPaused()) {
         pauseOrResume(parts);   // a paused run is ended from where it would go on
      }
      // The finishing frames are the button's, not the tick's: they are no measure of the frames.
      const FrameStats measured = parts->getStats().clone();

      for (sint pass = 0_si; pass <= parts->getParts().size() && anyRunning(parts); ++pass) {
         const DynamicArray<Animation> all = parts->getParts().clone();

         for (sint i = 0_si; i < all.size(); ++i) {
            if (all[i].isRunning()) {
               Animation one = all[i];

               one.finish();
            }
         }
      }
      parts->setStats(measured);
      logEvent(parts, "Ended by End: every animation finished"_s);
      // The run's own clock to its end too, and over -- an endless crowd's included, so the timeline
      // stays where End left it: the inspector then shows what the last frames left, and a run that
      // alternates may finish back where it began.
      parts->setPausedNanos(0_sl);
      parts->setRepeating(false);
      parts->setStartNanos(System::nanoTime() - parts->getTotalMillis() * 1000000_sl);
      refresh(parts);
      if (!parts->getCrowdAt().isEmpty()) {
         parts->getStatus()->setText("Crowd ended: every member finished"_s);
      }
   }

   /** @brief Previews the Easing or Spring curve at @p linear of the run Play would start. */
   static void previewAt(SafePointer<Playground> parts, sdouble linear) {
      // The run this previews is the one Play would start, as long as the duration says; the
      // timeline is put to that length at the fraction dragged, so the thumb stays under the pointer.
      const sint    tab   = parts->getTabs()->selectedIndex();
      const slong   total = Math::max(1_sl, durationMillis(parts));
      const slong   shown = static_cast<slong>(Math::round(linear * static_cast<sdouble>(total)));
      const Easing  curve = tab == SPRING_TAB ? springFrom(parts) : chosenEasing(parts);
      const sdouble eased = curve.apply(linear);

      resetTo(parts, total);
      parts->setScrubbed(linear);
      Subject subject = parts->getPreview()->subject();

      subject.setAlong(eased);
      parts->getPreview()->setSubject(subject);
      showTimeline(parts, shown, total);
      inspect(parts, String::format("{:.3f}"_s, eased), shown, linear, eased);
      parts->getStatus()->setText(String::format("Scrubbed through {}: the value at that time, with no run going"_s,
                                                 curve.name()));
   }

   /** @brief A drag's preview, shown again through a curve that has changed since. */
   static void rePreview(SafePointer<Playground> parts) {
      const sint tab = parts->getTabs()->selectedIndex();

      if (parts->getScrubbed() >= 0.0_sd && !anyRunning(parts) && (tab == EASING_TAB || tab == SPRING_TAB)) {
         previewAt(parts, parts->getScrubbed());
      }
   }

   /**
    * @brief The timeline dragged: any run is stopped and cleared, and the dragged time is previewed
    *        on a fresh subject through the Easing or Spring tab's curve -- the engine has no seek().
    */
   static void scrub(SafePointer<Playground> parts) {
      if (parts->isSyncing()) {
         return;
      }
      const slong at    = static_cast<slong>(parts->getTimeline()->value());
      const sint  tab   = parts->getTabs()->selectedIndex();
      const slong shows = Math::max(1_sl, parts->getTotalMillis());

      if (tab != EASING_TAB && tab != SPRING_TAB) {
         // A composed run has no one curve to preview, and the engine no seek(): the thumb goes
         // back to where the run is, and the run is left be.
         showTimeline(parts, Math::min(elapsedMillis(parts), shows), shows);
         parts->getStatus()->setText("No seeking here: Animation and Timeline have no seek(), and the timeline "
                                     "previews only the Easing and Spring curves"_s);
         return;
      }

      previewAt(parts, Math::min(1.0_sd, static_cast<sdouble>(at) / static_cast<sdouble>(shows)));
   }

   /**
    * @brief Interrupt and retarget: a run going on Easing or Spring is cut where it is, and a new
    *        one carries the subject on from there to another place -- no jump, a change of course.
    */
   static void retarget(SafePointer<Playground> parts) {
      const sint tab = parts->getTabs()->selectedIndex();

      if ((tab != EASING_TAB && tab != SPRING_TAB) || !anyRunning(parts)) {
         parts->getStatus()->setText("Retarget redirects a run that is going, on Easing or Spring"_s);
         return;
      }
      WeakPointer<Playground> weak(parts);
      const Subject           now  = parts->getPreview()->subject();
      const sdouble           from = now.getAlong();
      const sdouble           to   = from < 0.5_sd ? 0.9_sd : 0.1_sd;
      const slong             leg  = Math::max(150_sl, durationMillis(parts) / 2_sl);

      resetTo(parts, leg);                 // the old run is cut short where it is, and says so
      parts->getPreview()->setSubject(now);    // and the new one starts from there
      Animation run(Duration::ofMillis(leg));

      run.setEasing(Easing::easeOutCubic());
      run.onFrame(Function<void(sdouble)>([weak, from, to](sdouble eased) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               Subject subject = held->getPreview()->subject();

               subject.setAlong(Interpolators::lerp(from, to, eased));
               held->getPreview()->setSubject(subject);
               report(held, String::format("{:.3f}"_s, subject.getAlong()), eased);
            }
         }));
      run.onFinished(finished(weak, "Retargeted run"_s));
      parts->getParts().add(run);
      begin(parts, leg, false);
      parts->getStatus()->setText(String::format("Retargeted mid-run: from {:.2f} to {:.2f}, from where it was"_s, from,
                                                 to));
      logEvent(parts, String::format("Retargeted: {:.2f} to {:.2f}"_s, from, to));
   }

   /** @brief Reset by the button: back to rest, and logged. */
   static void resetPressed(SafePointer<Playground> parts) {
      reset(parts);
      logEvent(parts, "Reset"_s);
   }

   /**
    * @brief What the chosen tab uses, enabled; what it does not, disabled -- rather than only said
    *        in its note. The timeline says whether it previews or only shows the run.
    */
   static void applyTab(SafePointer<Playground> parts) {
      const sint  tab    = parts->getTabs()->selectedIndex();
      const sbool single = tab == EASING_TAB || tab == SPRING_TAB;
      const sbool crowd  = tab == CROWD_TAB;

      parts->getEasing()->setEnabled(tab == EASING_TAB);
      parts->getRepeat()->setEnabled(single);
      parts->getAlternate()->setEnabled(single && parts->getRepeat()->isSelected());
      parts->getMotion()->setEnabled(single);
      parts->getTimeline()->setEnabled(single);
      parts->getStiffness()->setEnabled(tab == SPRING_TAB);
      parts->getDamping()->setEnabled(tab == SPRING_TAB);
      parts->getCrowdSize()->setEnabled(crowd);
      parts->getDuration()->setEnabled(!crowd);
      parts->getDurationField()->setEnabled(!crowd);
      for (sint i = 0_si; i < parts->getPresets().size(); ++i) {
         parts->getPresets()[i]->setEnabled(!crowd);
      }
      parts->getShape()->setEnabled(!crowd);
      parts->getColour()->setEnabled(!crowd);
      parts->getSize()->setEnabled(!crowd);
      if (SafePointer<Button> retargeting = parts->getRetarget().lock()) {
         retargeting->setEnabled(single);
      }
      if (tab == SPRING_TAB || crowd) {
         parts->getAdvanced()->setExpanded(true);   // where its controls are the tab's own
      }
      parts->getTimelineHint()->setText(single ?
                                        "drag to preview the curve at a time -- a preview, not a seek"_s :
                                        "the run's progress -- not draggable here: the engine has no seek()"_s);
   }

   // ========== The window ==========

   static SafePointer<Component> page(SafePointer<Component> content) {
      return(SafePointer<Component>(SafePointer<Page>::create(content)));
   }

   /** @brief The spring sliders' reading, under their captions. */
   static void showSpring(SafePointer<Playground> parts) {
      const sdouble stiffness = parts->getStiffness()->value();
      const sdouble damping   = parts->getDamping()->value();

      parts->getSpringCaption()->setText(String::format("stiffness {:.1f}, damping {:.1f}"_s, stiffness, damping));
   }

   static SafePointer<Component> captioned(const String& caption, SafePointer<Component> control,
                                           SafePointer<Label> reading, sbool share = true) {
      SafePointer<Column> column = SafePointer<Column>::create(4.0_sd);
      SafePointer<Row>    head   = SafePointer<Row>::create(8.0_sd);

      head->addChild(SafePointer<Component>(SafePointer<Label>::create(caption)));
      if (!reading.isNull()) {
         head->addChild(SafePointer<Component>(reading));
      }
      column->addChild(SafePointer<Component>(head));
      column->addChild(control);
      // Shares a row's width with its neighbours; in the page's own column it
      // would take the spare height instead, and leave a gap below itself.
      if (share) {
         column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd));
      }
      return(SafePointer<Component>(column));
   }

   static SafePointer<Button> button(const String& caption, SafePointer<Playground> parts,
                                     Function<void(SafePointer<Playground>)> act) {
      SafePointer<Button>     made = SafePointer<Button>::create(caption);
      WeakPointer<Playground> weak(parts);

      (void)made->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([weak, act](SafePointer<Event>) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               act.apply(held);
            }
         }));
      return(made);
   }

   /** @brief A tab's own note: what it shows and, where the engine has no API for it, how the playground manages. */
   static SafePointer<Component> note(const String& text) {
      // A markdown view, not a label: a label keeps to one line and ran off the
      // window's edge; the view wraps its prose to the width it is given.
      SafePointer<MarkdownView> view = SafePointer<MarkdownView>::create(text);

      view->setLayoutParameters(view->layoutParameters().withMargin(Insets(4.0_sd, 0.0_sd, 4.0_sd, 0.0_sd)));
      return(SafePointer<Component>(view));
   }

   /** @brief One field of the inspector: a small caption over its reading. */
   static SafePointer<Component> metric(const String& caption, SafePointer<Label> value) {
      SafePointer<Column> column = SafePointer<Column>::create(2.0_sd);
      SafePointer<Label>  title  = SafePointer<Label>::create(caption);

      title->setSecondary(true);
      column->addChild(SafePointer<Component>(title));
      column->addChild(SafePointer<Component>(value));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(column));
   }

   /** @brief A combo box over a list of names, the first chosen. */
   static SafePointer<ComboBox<String> > choice(const Array<String>& names, sint chosen) {
      SafePointer<ComboBox<String> > made = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(names)));

      made->selectIndex(chosen);
      return(made);
   }

   /** @brief The appearance controls, told to the subject at once: a run going keeps going, restyled. */
   static void restyle(SafePointer<Playground> parts) {
      const sint tab     = parts->getTabs()->selectedIndex();
      Subject    subject = parts->getPreview()->subject();

      subject.setShape(Math::max(0_si, parts->getShape()->selectedIndex()));
      subject.setSize(parts->getSize()->value());
      subject.setTint(Stage::colourAt(parts->getColour()->selectedIndex()));
      const sbool moving = tab == EASING_TAB || tab == SPRING_TAB;

      subject.setMotion(moving ? Math::max(0_si, parts->getMotion()->selectedIndex()) : 0_si);
      parts->getPreview()->setSubject(subject);
      parts->getSizeCaption()->setText(String::format("{:.0f} px"_s, subject.getSize()));
   }

   /** @brief A listener on a component that hands the playground, weakly held, to @p act. */
   static void listen(SafePointer<Component> source, EventType type, WeakPointer<Playground> weak,
                      Function<void(SafePointer<Playground>)> act) {
      (void)source->addEventListener(type, Function<void(SafePointer<Event>)>([weak, act](SafePointer<Event>) mutable {
            if (SafePointer<Playground> held = weak.lock()) {
               act.apply(held);
            }
         }));
   }

   static SafePointer<Component> build(SafePointer<Playground> parts) {
      WeakPointer<Playground> weak(parts);
      SafePointer<Column>     content = SafePointer<Column>::create(10.0_sd);

      parts->setLogOrigin(System::nanoTime());
      // The head: the name, and the tick every run shares -- configured, not measured: the
      // inspector's frame interval and rate are what the frames measured.
      SafePointer<Row>   head  = SafePointer<Row>::create(12.0_sd);
      SafePointer<Label> title = SafePointer<Label>::create("Animation Playground"_s);

      title->setHeading(true);
      head->addChild(SafePointer<Component>(title));
      head->addChild(SafePointer<Component>(SafePointer<Badge>::create("Tick interval 16 ms (configured)"_s,
                                                                       BadgeKind::INFO)));
      content->addChild(SafePointer<Component>(head));

      // The tabs: a note each, two lines at most; every control is shared below, enabled where it applies.
      parts->setTabs(SafePointer<TabView>::create());
      // Fixed in place: each tab's run is chosen by its position, so a header dragged elsewhere would
      // run another tab's demo.
      parts->getTabs()->setReorderable(false);
      const Array<String> notes = Array<String>::of(
         "One value through the chosen curve, along the chosen motion. Drag the timeline to preview a time -- a "
         "preview, as the engine has no seek() -- and Retarget changes a run's course mid-flight."_s,
         "Position, opacity, scale, rotation and colour: five animations in one Timeline::parallel(), each on a curve "
         "of its own where it has one. Pause and End act on all five, one by one."_s,
         "A damped spring, 1 - e^(-damping t) cos(stiffness t), built through Easing::of(): Easing::spring() is one "
         "fixed curve. Its stiffness and damping are under Advanced."_s,
         "The track through 0, 0.65, 0.3 and 1 with a curve per segment, the colour blended alongside: there is no "
         "keyframe type, so this is a Timeline::sequence() sharing the duration."_s,
         "Across after 200 ms, a half turn after 100 ms more, a fade, then back: a Timeline::sequence() whose "
         "children carry delays, timed end to end with no gap at a hand-off."_s,
         "Round a circle, then along a cubic Bezier computed in the frame by Interpolators::lerp(): there is no path "
         "type, and the curve is not reparameterised for constant speed."_s,
         "A crowd of endless alternating animations on the animator's one tick; the run's clock measures the frame "
         "interval, as the Animator keeps none. The crowd's size is under Advanced."_s);
      const Array<String> ids = Array<String>::of("easing"_s, "properties"_s, "spring"_s, "keyframes"_s,
                                                  "sequences"_s, "path"_s, "performance"_s);

      for (sint i = 0_si; i < TAB_NAMES.length(); ++i) {
         (void)parts->getTabs()->addTab(Tab(ids[i], TAB_NAMES[i], page(note(notes[i]))));
      }
      content->addChild(SafePointer<Component>(parts->getTabs()));

      // The preview, large; the inspector under it, a field each.
      parts->setPreview(SafePointer<Preview>::create());
      content->addChild(SafePointer<Component>(parts->getPreview()));
      parts->setValueField(SafePointer<Label>::create("0.000"_s));
      parts->setElapsedField(SafePointer<Label>::create("0 ms"_s));
      parts->setProgressField(SafePointer<Label>::create("0.000"_s));
      parts->setEasedField(SafePointer<Label>::create("0.000"_s));
      parts->setFrameField(SafePointer<Label>::create("--"_s));
      parts->setRateField(SafePointer<Label>::create("--"_s));
      parts->setLateField(SafePointer<Label>::create("0 of 0"_s));
      SafePointer<Row> inspector = SafePointer<Row>::create(12.0_sd);

      inspector->addChild(metric("Value"_s, parts->getValueField()));
      inspector->addChild(metric("Elapsed"_s, parts->getElapsedField()));
      inspector->addChild(metric("Progress (linear)"_s, parts->getProgressField()));
      inspector->addChild(metric("Eased"_s, parts->getEasedField()));
      inspector->addChild(metric("Frame (measured)"_s, parts->getFrameField()));
      inspector->addChild(metric("FPS (measured)"_s, parts->getRateField()));
      inspector->addChild(metric("Late frames"_s, parts->getLateField()));
      content->addChild(SafePointer<Component>(inspector));

      // The timeline, saying what dragging it does on this tab.
      parts->setTimeline(SafePointer<Slider>::create(0.0_sd, 1000.0_sd, 0.0_sd));
      parts->getTimeline()->setStep(10.0_sd);   // the arrow keys and the wheel scrub by ten milliseconds
      parts->setTimelineCaption(SafePointer<Label>::create("0 / 1000 ms"_s));
      parts->setTimelineHint(SafePointer<Label>::create(String::EMPTY));
      parts->getTimelineHint()->setSecondary(true);
      SafePointer<Column> timeline     = SafePointer<Column>::create(4.0_sd);
      SafePointer<Row>    timelineHead = SafePointer<Row>::create(8.0_sd);

      timelineHead->addChild(SafePointer<Component>(SafePointer<Label>::create("Timeline"_s)));
      timelineHead->addChild(SafePointer<Component>(parts->getTimelineCaption()));
      timelineHead->addChild(SafePointer<Component>(parts->getTimelineHint()));
      timeline->addChild(SafePointer<Component>(timelineHead));
      timeline->addChild(SafePointer<Component>(parts->getTimeline()));
      content->addChild(SafePointer<Component>(timeline));

      // Playback, first row: the duration -- a slider, the exact value, and presets.
      parts->setDuration(SafePointer<Slider>::create(100.0_sd, 10000.0_sd, 1000.0_sd));
      parts->getDuration()->setStep(50.0_sd);
      parts->setDurationCaption(SafePointer<Label>::create("1.00 s"_s));
      parts->setDurationField(SafePointer<NumericField>::create(1000.0_sd));
      parts->getDurationField()->setRange(100.0_sd, 10000.0_sd);
      parts->getDurationField()->setStep(50.0_sd);
      parts->getDurationField()->setDecimals(0_si);
      SafePointer<Row>    presets      = SafePointer<Row>::create(6.0_sd);
      const Array<sint>   presetMillis = Array<sint>::of(250_si, 500_si, 1000_si, 2000_si, 5000_si);
      const Array<String> presetNames  = Array<String>::of("250 ms"_s, "500 ms"_s, "1 s"_s, "2 s"_s, "5 s"_s);

      for (sint i = 0_si; i < presetMillis.length(); ++i) {
         SafePointer<Button> preset = SafePointer<Button>::create(presetNames[i]);
         const sdouble       millis = static_cast<sdouble>(presetMillis[i]);

         listen(SafePointer<Component>(preset), EventType::ACTION, weak,
                Function<void(SafePointer<Playground>)>([millis](SafePointer<Playground> held) {
               held->getDuration()->setValue(millis);
            }));
         parts->getPresets().add(preset);
         presets->addChild(SafePointer<Component>(preset));
      }
      SafePointer<Row> durationRow = SafePointer<Row>::create(16.0_sd);

      durationRow->addChild(captioned("Duration"_s, SafePointer<Component>(parts->getDuration()),
                                      parts->getDurationCaption()));
      durationRow->addChild(captioned("Exact (ms)"_s, SafePointer<Component>(parts->getDurationField()),
                                      SafePointer<Label>(null), false));
      durationRow->addChild(captioned("Presets"_s, SafePointer<Component>(presets), SafePointer<Label>(null), false));
      content->addChild(SafePointer<Component>(durationRow));

      // Playback, second row: the curve, looping, and the run's controls.
      parts->setEasing(choice(EASING_NAMES, 6_si));
      parts->setRepeat(SafePointer<CheckBox>::create("Repeat"_s));
      parts->setAlternate(SafePointer<CheckBox>::create("Alternate"_s));
      SafePointer<Row> looping = SafePointer<Row>::create(16.0_sd);

      looping->addChild(SafePointer<Component>(parts->getRepeat()));
      looping->addChild(SafePointer<Component>(parts->getAlternate()));
      SafePointer<Row>    actions = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> pausing = button("Pause"_s, parts,
                                           Function<void(SafePointer<Playground>)>(pauseOrResume));
      SafePointer<Button> retargeting = button("Retarget"_s, parts, Function<void(SafePointer<Playground>)>(retarget));

      parts->setPause(WeakPointer<Button>(pausing));
      parts->setRetarget(WeakPointer<Button>(retargeting));
      SafePointer<Button> playing = SafePointer<Button>::create("Play"_s);

      // Strong, and the only strong hold on the playground (see the file's head).
      (void)playing->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([parts](SafePointer<Event>) mutable {
            play(parts);
         }));
      actions->addChild(SafePointer<Component>(playing));
      actions->addChild(SafePointer<Component>(pausing));
      actions->addChild(SafePointer<Component>(button("Reset"_s, parts,
                                                      Function<void(SafePointer<Playground>)>(resetPressed))));
      actions->addChild(SafePointer<Component>(button("End"_s, parts, Function<void(SafePointer<Playground>)>(end))));
      actions->addChild(SafePointer<Component>(retargeting));
      SafePointer<Row> playback = SafePointer<Row>::create(16.0_sd);

      playback->addChild(captioned("Easing function"_s, SafePointer<Component>(parts->getEasing()),
                                   SafePointer<Label>(null)));
      // Captioned like their neighbours, so the boxes sit on the controls' line rather than the
      // captions': bare in the row, they were drawn at the top of the height it gave them.
      playback->addChild(captioned("Looping"_s, SafePointer<Component>(looping), SafePointer<Label>(null), false));
      playback->addChild(captioned("Run"_s, SafePointer<Component>(actions), SafePointer<Label>(null), false));
      content->addChild(SafePointer<Component>(playback));

      // Appearance and motion: what moves and how, each independent of the curve.
      parts->setShape(choice(SHAPE_NAMES, 0_si));
      parts->setColour(choice(COLOUR_NAMES, 0_si));
      parts->setMotion(choice(MOTION_NAMES, 0_si));
      parts->setSize(SafePointer<Slider>::create(32.0_sd, 80.0_sd, Stage::BOX));
      parts->getSize()->setStep(1.0_sd);
      parts->setSizeCaption(SafePointer<Label>::create("56 px"_s));
      SafePointer<Row> appearance = SafePointer<Row>::create(16.0_sd);

      appearance->addChild(captioned("Shape"_s, SafePointer<Component>(parts->getShape()), SafePointer<Label>(null)));
      appearance->addChild(captioned("Colour"_s, SafePointer<Component>(parts->getColour()), SafePointer<Label>(null)));
      appearance->addChild(captioned("Motion"_s, SafePointer<Component>(parts->getMotion()), SafePointer<Label>(null)));
      appearance->addChild(captioned("Size"_s, SafePointer<Component>(parts->getSize()), parts->getSizeCaption()));
      content->addChild(SafePointer<Component>(appearance));

      // Advanced, collapsed until a tab that needs it is chosen: the spring's tuning and the crowd's size.
      // Bounded so the curve peaks within the track's headroom: its first peak is at
      // stiffness t = pi - atan(damping / stiffness), and at stiffness 20, damping 8 -- the
      // highest the sliders allow -- it is about 1.31.
      parts->setStiffness(SafePointer<Slider>::create(4.0_sd, 20.0_sd, 12.0_sd));
      parts->setDamping(SafePointer<Slider>::create(8.0_sd, 16.0_sd, 8.0_sd));
      parts->getStiffness()->setStep(0.1_sd);   // a key moves what the caption shows
      parts->getDamping()->setStep(0.1_sd);
      parts->setSpringCaption(SafePointer<Label>::create("stiffness 12.0, damping 8.0"_s));
      parts->setCrowdSize(choice(Array<String>::of("100 runs"_s, "500 runs"_s, "1000 runs"_s), 0_si));
      SafePointer<Row> advancedRow = SafePointer<Row>::create(16.0_sd);

      advancedRow->addChild(captioned("Spring stiffness"_s, SafePointer<Component>(parts->getStiffness()),
                                      SafePointer<Label>(null)));
      advancedRow->addChild(captioned("Spring damping"_s, SafePointer<Component>(parts->getDamping()),
                                      parts->getSpringCaption()));
      advancedRow->addChild(captioned("Crowd"_s, SafePointer<Component>(parts->getCrowdSize()),
                                      SafePointer<Label>(null)));
      parts->setAdvanced(SafePointer<ExpansionPanel>::create("Advanced: spring tuning and crowd size"_s));
      parts->getAdvanced()->content()->addChild(SafePointer<Component>(advancedRow));
      content->addChild(SafePointer<Component>(parts->getAdvanced()));

      // The status line, and the lifecycle log under it.
      parts->setStatus(SafePointer<Label>::create("At rest; the animator is idle"_s));
      content->addChild(SafePointer<Component>(parts->getStatus()));
      SafePointer<Label> logTitle = SafePointer<Label>::create("Event log, newest first"_s);

      logTitle->setSecondary(true);
      content->addChild(SafePointer<Component>(logTitle));
      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<Label> line = SafePointer<Label>::create(String::EMPTY);

         parts->getLogLines().add(line);
         content->addChild(SafePointer<Component>(line));
      }

      // The sliders and the choices tell the captions and the preview.
      listen(SafePointer<Component>(parts->getTimeline()), EventType::VALUE_CHANGED, weak,
             Function<void(SafePointer<Playground>)>(scrub));
      // A tab is enabled for what it uses; with nothing running it comes up at rest, showing the length
      // its own next run would have: a drag's preview, or a finished run, belongs to the tab it was made on.
      listen(SafePointer<Component>(parts->getTabs()), EventType::SELECTION_CHANGED, weak,
             Function<void(SafePointer<Playground>)>([](SafePointer<Playground> held) {
            applyTab(held);
            if (!anyRunning(held)) {
               reset(held);
            }
         }));
      listen(SafePointer<Component>(parts->getRepeat()), EventType::VALUE_CHANGED, weak,
             Function<void(SafePointer<Playground>)>(applyTab));
      listen(SafePointer<Component>(parts->getDuration()), EventType::VALUE_CHANGED, weak,
             Function<void(SafePointer<Playground>)>([](SafePointer<Playground> held) {
            const slong total = durationMillis(held);

            held->getDurationCaption()->setText(String::format("{:.2f} s"_s, static_cast<sdouble>(total) / 1000.0_sd));
            if (static_cast<slong>(held->getDurationField()->value()) != total) {
               held->getDurationField()->setValue(static_cast<sdouble>(total));
            }
            // A run that is going keeps the length it started with; the next Play takes this one.
            // With nothing running it takes effect at once: a drag on Easing or Spring is
            // previewed again at the same fraction of the new length, and anything else -- a
            // finished run included -- goes back to rest at that length.
            if (!anyRunning(held)) {
               const sint tab      = held->getTabs()->selectedIndex();
               const sbool dragged = held->getScrubbed() >= 0.0_sd;

               if ((tab == EASING_TAB || tab == SPRING_TAB) && dragged) {
                  previewAt(held, held->getScrubbed()); // the fraction dragged, not the slider's rounding of it
                  held->getStatus()->setText("Previewed again at the new duration, with no run going"_s);
               } else {
                  reset(held);
               }
            }
         }));
      // The exact field, committed with Enter or by leaving it, sets the slider, which does the rest.
      listen(SafePointer<Component>(parts->getDurationField()), EventType::ACTION, weak,
             Function<void(SafePointer<Playground>)>([](SafePointer<Playground> held) {
            held->getDuration()->setValue(held->getDurationField()->value());
         }));
      for (SafePointer<Slider> slider : Array<SafePointer<Slider> >::of(parts->getStiffness(), parts->getDamping())) {
         listen(SafePointer<Component>(slider), EventType::VALUE_CHANGED, weak,
                Function<void(SafePointer<Playground>)>([](SafePointer<Playground> held) {
               showSpring(held);
               rePreview(held);
            }));
      }
      // A combo box says its new value with VALUE_CHANGED; SELECTION_CHANGED is
      // its list's, and never reaches the box.
      listen(SafePointer<Component>(parts->getEasing()), EventType::VALUE_CHANGED, weak,
             Function<void(SafePointer<Playground>)>(rePreview));
      const auto looks = Array<SafePointer<ComboBox<String> > >::of(parts->getShape(), parts->getColour(),
                                                                    parts->getMotion());

      for (SafePointer<ComboBox<String> > look : looks) {
         listen(SafePointer<Component>(look), EventType::VALUE_CHANGED, weak,
                Function<void(SafePointer<Playground>)>(restyle));
      }
      listen(SafePointer<Component>(parts->getSize()), EventType::VALUE_CHANGED, weak,
             Function<void(SafePointer<Playground>)>(restyle));
      content->setLayoutParameters(content->layoutParameters().withMargin(Insets(16.0_sd)));
      applyTab(parts);
      reset(parts);
      logEvent(parts, "Ready: choose a tab and press Play"_s);
      return(SafePointer<Component>(content));
   }
};
} // namespace com::example::ui::animation

SRISHTI_UI_MAIN(com::example::ui::animation::AnimationDemo)
