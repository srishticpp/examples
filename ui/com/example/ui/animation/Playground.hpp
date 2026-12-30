// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Playground: the animation playground's state -- the controls its animations move and read, and the animations.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_PLAYGROUND_HPP
#define COM_EXAMPLE_UI_ANIMATION_PLAYGROUND_HPP

#include "com/example/ui/animation/FrameStats.hpp"
#include "com/example/ui/animation/Preview.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief The playground's state: the controls the animations move and read, and the animations.
 * @details Copies share one state. The demo nevertheless holds the one playground through a SafePointer, because
 *          the callbacks that touch a component hold it through a WeakPointer, and a weak reference needs an owner
 *          it can observe: so this state never keeps the window's content alive. The arrays a getter returns are
 *          the playground's own, since a DynamicArray copy shares its elements; replacing one takes its setter.
 *          Not synchronized; touched only on the UI thread.
 */
class Playground final : public DefaultObject {
public:
   /** @brief Makes a playground with no controls yet and its run at rest. */
   Playground();

   /** @brief Makes the null-state playground. */
   Playground(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~Playground() override;

   /** @brief Whether this is the null-state playground. */
   sbool isNull() const override;

   /** @brief Returns the preview the run paints. */
   SafePointer<Preview> getPreview() const;

   /** @brief Sets the preview the run paints. */
   void setPreview(SafePointer<Preview> value);

   /** @brief Returns the tabs, one per kind of run. */
   SafePointer<TabView> getTabs() const;

   /** @brief Sets the tabs, one per kind of run. */
   void setTabs(SafePointer<TabView> value);

   /** @brief Returns the timeline slider, which follows the run and scrubs it. */
   SafePointer<Slider> getTimeline() const;

   /** @brief Sets the timeline slider, which follows the run and scrubs it. */
   void setTimeline(SafePointer<Slider> value);

   /** @brief Returns the duration slider. */
   SafePointer<Slider> getDuration() const;

   /** @brief Sets the duration slider. */
   void setDuration(SafePointer<Slider> value);

   /** @brief Returns the spring's stiffness slider. */
   SafePointer<Slider> getStiffness() const;

   /** @brief Sets the spring's stiffness slider. */
   void setStiffness(SafePointer<Slider> value);

   /** @brief Returns the spring's damping slider. */
   SafePointer<Slider> getDamping() const;

   /** @brief Sets the spring's damping slider. */
   void setDamping(SafePointer<Slider> value);

   /** @brief Returns the easing curve chooser. */
   SafePointer<ComboBox<String> > getEasing() const;

   /** @brief Sets the easing curve chooser. */
   void setEasing(SafePointer<ComboBox<String> > value);

   /** @brief Returns the crowd size chooser. */
   SafePointer<ComboBox<String> > getCrowdSize() const;

   /** @brief Sets the crowd size chooser. */
   void setCrowdSize(SafePointer<ComboBox<String> > value);

   /** @brief Returns the Repeat check box. */
   SafePointer<CheckBox> getRepeat() const;

   /** @brief Sets the Repeat check box. */
   void setRepeat(SafePointer<CheckBox> value);

   /** @brief Returns the Alternate check box. */
   SafePointer<CheckBox> getAlternate() const;

   /** @brief Sets the Alternate check box. */
   void setAlternate(SafePointer<CheckBox> value);

   /** @brief Returns the caption under the timeline slider. */
   SafePointer<Label> getTimelineCaption() const;

   /** @brief Sets the caption under the timeline slider. */
   void setTimelineCaption(SafePointer<Label> value);

   /** @brief Returns the caption beside the duration slider. */
   SafePointer<Label> getDurationCaption() const;

   /** @brief Sets the caption beside the duration slider. */
   void setDurationCaption(SafePointer<Label> value);

   /** @brief Returns the caption that names the spring's tuning. */
   SafePointer<Label> getSpringCaption() const;

   /** @brief Sets the caption that names the spring's tuning. */
   void setSpringCaption(SafePointer<Label> value);

   /** @brief Returns the status line. */
   SafePointer<Label> getStatus() const;

   /** @brief Sets the status line. */
   void setStatus(SafePointer<Label> value);

   /** @brief Returns the Pause button, held weakly since its own action reaches the playground. */
   WeakPointer<Button> getPause() const;

   /** @brief Sets the Pause button, held weakly since its own action reaches the playground. */
   void setPause(WeakPointer<Button> value);

   /** @brief Returns the Retarget button, held weakly since its own action reaches the playground. */
   WeakPointer<Button> getRetarget() const;

   /** @brief Sets the Retarget button, held weakly since its own action reaches the playground. */
   void setRetarget(WeakPointer<Button> value);

   /** @brief Returns the exact duration, kept in step with the slider. */
   SafePointer<NumericField> getDurationField() const;

   /** @brief Sets the exact duration, kept in step with the slider. */
   void setDurationField(SafePointer<NumericField> value);

   /** @brief Returns the duration presets; the array is shared, so adding to it adds to the playground's. */
   DynamicArray<SafePointer<Button> > getPresets() const;

   /** @brief Sets the duration presets. */
   void setPresets(DynamicArray<SafePointer<Button> > value);

   /** @brief Returns the shape chooser. */
   SafePointer<ComboBox<String> > getShape() const;

   /** @brief Sets the shape chooser. */
   void setShape(SafePointer<ComboBox<String> > value);

   /** @brief Returns the colour chooser. */
   SafePointer<ComboBox<String> > getColour() const;

   /** @brief Sets the colour chooser. */
   void setColour(SafePointer<ComboBox<String> > value);

   /** @brief Returns the motion chooser. */
   SafePointer<ComboBox<String> > getMotion() const;

   /** @brief Sets the motion chooser. */
   void setMotion(SafePointer<ComboBox<String> > value);

   /** @brief Returns the size slider. */
   SafePointer<Slider> getSize() const;

   /** @brief Sets the size slider. */
   void setSize(SafePointer<Slider> value);

   /** @brief Returns the caption beside the size slider. */
   SafePointer<Label> getSizeCaption() const;

   /** @brief Sets the caption beside the size slider. */
   void setSizeCaption(SafePointer<Label> value);

   /** @brief Returns the hint beside the timeline. */
   SafePointer<Label> getTimelineHint() const;

   /** @brief Sets the hint beside the timeline. */
   void setTimelineHint(SafePointer<Label> value);

   /** @brief Returns the panel of advanced settings. */
   SafePointer<ExpansionPanel> getAdvanced() const;

   /** @brief Sets the panel of advanced settings. */
   void setAdvanced(SafePointer<ExpansionPanel> value);

   /** @brief Returns the inspector's value field. */
   SafePointer<Label> getValueField() const;

   /** @brief Sets the inspector's value field. */
   void setValueField(SafePointer<Label> value);

   /** @brief Returns the inspector's elapsed time field. */
   SafePointer<Label> getElapsedField() const;

   /** @brief Sets the inspector's elapsed time field. */
   void setElapsedField(SafePointer<Label> value);

   /** @brief Returns the inspector's linear progress field. */
   SafePointer<Label> getProgressField() const;

   /** @brief Sets the inspector's linear progress field. */
   void setProgressField(SafePointer<Label> value);

   /** @brief Returns the inspector's eased progress field. */
   SafePointer<Label> getEasedField() const;

   /** @brief Sets the inspector's eased progress field. */
   void setEasedField(SafePointer<Label> value);

   /** @brief Returns the inspector's frame interval field. */
   SafePointer<Label> getFrameField() const;

   /** @brief Sets the inspector's frame interval field. */
   void setFrameField(SafePointer<Label> value);

   /** @brief Returns the inspector's frame rate field. */
   SafePointer<Label> getRateField() const;

   /** @brief Sets the inspector's frame rate field. */
   void setRateField(SafePointer<Label> value);

   /** @brief Returns the inspector's late frame count field. */
   SafePointer<Label> getLateField() const;

   /** @brief Sets the inspector's late frame count field. */
   void setLateField(SafePointer<Label> value);

   /** @brief Returns the lifecycle log, oldest first; the array is shared, so adding to it adds to the playground's. */
   DynamicArray<String> getLog() const;

   /** @brief Sets the lifecycle log, oldest first. */
   void setLog(DynamicArray<String> value);

   /** @brief Returns the labels that show the log, newest first; shared like the log. */
   DynamicArray<SafePointer<Label> > getLogLines() const;

   /** @brief Sets the labels that show the log, newest first. */
   void setLogLines(DynamicArray<SafePointer<Label> > value);

   /** @brief Returns when the playground started, in System::nanoTime() nanoseconds, which the log times from. */
   slong getLogOrigin() const;

   /** @brief Sets when the playground started, in System::nanoTime() nanoseconds, which the log times from. */
   void setLogOrigin(slong value);

   /** @brief Returns every animation of the run of the moment, a timeline's children and a crowd's members included; shared. */
   DynamicArray<Animation> getParts() const;

   /** @brief Sets every animation of the run of the moment, a timeline's children and a crowd's members included. */
   void setParts(DynamicArray<Animation> value);

   /** @brief Returns the run's timeline on the composed tabs; null-state on the others. */
   Timeline getTimelineRun() const;

   /** @brief Sets the run's timeline on the composed tabs. */
   void setTimelineRun(Timeline value);

   /** @brief Returns the run's clock: a linear animation as long as the run, and the one reporter. */
   Animation getClock() const;

   /** @brief Sets the run's clock: a linear animation as long as the run, and the one reporter. */
   void setClock(Animation value);

   /** @brief Returns whether the clock's progress is the run's, as beside one animation, rather than reckoned from time. */
   sbool isClockTheRun() const;

   /** @brief Sets whether the clock's progress is the run's, as beside one animation, rather than reckoned from time. */
   void setClockTheRun(sbool value);

   /** @brief Returns the fraction of the timeline a drag previews; negative when no drag preview is shown. */
   sdouble getScrubbed() const;

   /** @brief Sets the fraction of the timeline a drag previews. */
   void setScrubbed(sdouble value);

   /** @brief Returns what the moving animations last showed. */
   String getValue() const;

   /** @brief Sets what the moving animations last showed. */
   void setValue(const String& value);

   /** @brief Returns the eased progress that gave the last value. */
   sdouble getEased() const;

   /** @brief Sets the eased progress that gave the last value. */
   void setEased(sdouble value);

   /** @brief Returns the crowd's positions, painted together by the preview; shared. */
   DynamicArray<Point> getCrowdAt() const;

   /** @brief Sets the crowd's positions, painted together by the preview. */
   void setCrowdAt(DynamicArray<Point> value);

   /** @brief Returns what the frames measured; copies of it share one state, so noting through the result notes the playground's. */
   FrameStats getStats() const;

   /** @brief Sets what the frames measured. */
   void setStats(FrameStats value);

   /** @brief Returns when the run started, in System::nanoTime() nanoseconds. */
   slong getStartNanos() const;

   /** @brief Sets when the run started, in System::nanoTime() nanoseconds. */
   void setStartNanos(slong value);

   /** @brief Returns when the run was last paused, in System::nanoTime() nanoseconds. */
   slong getPausedAtNanos() const;

   /** @brief Sets when the run was last paused, in System::nanoTime() nanoseconds. */
   void setPausedAtNanos(slong value);

   /** @brief Returns how long the run has spent paused, in nanoseconds. */
   slong getPausedNanos() const;

   /** @brief Sets how long the run has spent paused, in nanoseconds. */
   void setPausedNanos(slong value);

   /** @brief Returns whether the run is paused. */
   sbool isPaused() const;

   /** @brief Sets whether the run is paused. */
   void setPaused(sbool value);

   /** @brief Returns the run's whole length, delays included, in milliseconds. */
   slong getTotalMillis() const;

   /** @brief Sets the run's whole length, delays included, in milliseconds. */
   void setTotalMillis(slong value);

   /** @brief Returns whether the run repeats. */
   sbool isRepeating() const;

   /** @brief Sets whether the run repeats. */
   void setRepeating(sbool value);

   /** @brief Returns whether the playground is writing the timeline slider itself, so the write is not read as a scrub. */
   sbool isSyncing() const;

   /** @brief Sets whether the playground is writing the timeline slider itself, so the write is not read as a scrub. */
   void setSyncing(sbool value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_PLAYGROUND_HPP
