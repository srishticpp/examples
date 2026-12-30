// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Subject: the properties of the animation playground's moving shape, each one a value an animation may move.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_SUBJECT_HPP
#define COM_EXAMPLE_UI_ANIMATION_SUBJECT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief Everything the preview paints about its subject: each one a property an animation may move.
 * @details A value: a copy is independent of the subject it was made from, so a frame takes the preview's
 *          subject, changes its copy and hands it back with Preview::setSubject(). Not synchronized.
 */
class Subject final : public DefaultObject {
public:
   /** @brief Makes a subject at rest at the left of the track: opaque, unscaled, unturned, the first shape. */
   Subject();

   /** @brief Makes the null-state subject. */
   Subject(snull);

   /** @brief Makes an independent copy of @p other. */
   Subject(const Subject& other);

   /** @brief Takes over @p other's state. */
   Subject(Subject&& other) noexcept = default;

   /** @brief Makes this an independent copy of @p other. */
   Subject& operator=(const Subject& other);

   /** @brief Releases this subject. */
   ~Subject() override;

   /** @brief Whether this is the null-state subject. */
   sbool isNull() const override;

   /** @brief Returns where along the track it is, nought at the left end and one at the right. */
   sdouble getAlong() const;

   /** @brief Sets where along the track it is. */
   void setAlong(sdouble value);

   /** @brief Returns its opacity, from nought to one. */
   sdouble getOpacity() const;

   /** @brief Sets its opacity. */
   void setOpacity(sdouble value);

   /** @brief Returns its scale, one for its own size. */
   sdouble getScale() const;

   /** @brief Sets its scale. */
   void setScale(sdouble value);

   /** @brief Returns its turn, in degrees clockwise. */
   sdouble getAngle() const;

   /** @brief Sets its turn, in degrees clockwise. */
   void setAngle(sdouble value);

   /** @brief Returns its colour. */
   Color getTint() const;

   /** @brief Sets its colour. */
   void setTint(Color value);

   /** @brief Returns where it is while it follows a path, in preview coordinates; null-state otherwise. */
   Point getAt() const;

   /** @brief Sets where it is on the path it follows; null-state when it follows none. */
   void setAt(Point value);

   /** @brief Returns what is drawn, an index of the shape names. */
   sint getShape() const;

   /** @brief Sets what is drawn. */
   void setShape(sint value);

   /** @brief Returns how large it is drawn, in pixels. */
   sdouble getSize() const;

   /** @brief Sets how large it is drawn. */
   void setSize(sdouble value);

   /**
    * @brief Returns how getAlong() places it on the Easing and Spring tabs, an index of the motion names; the
    *        other tabs move it across.
    */
   sint getMotion() const;

   /** @brief Sets how getAlong() places it. */
   void setMotion(sint value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_SUBJECT_HPP
