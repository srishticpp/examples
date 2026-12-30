// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: TasksApp.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The Tasks mobile application's start: its registrations, its translations, its load and its window.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_MOBILE_TASKSAPP_HPP
#define COM_EXAMPLE_UIMARKUP_MOBILE_TASKSAPP_HPP

#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::mobile {
/// @cond INTERNAL
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * How the Tasks application starts, shared by the program and its tests: the registrations a load needs, the
 * translations, the load itself -- every document, style sheet and translation through one opener -- and the window.
 * On a phone the window is the screen; on a desktop it opens at a phone's size. A static-only class.
 */
class TasksApp final {
public:
   TasksApp() = delete;

   /// Registers the list of tasks. Runs once a process.
   static void registerTypes();

   /// Installs the application's translations as the UI strings' provider, read through the resources' opener.
   static void installTranslations();

   /// Loads `ui/main.xml`, its includes and its style sheet. registerTypes() and installTranslations() come first.
   static LoadedUi load();

   /// The size the window opens at on a desktop: a phone's.
   static Size openingSize();

   /// Shows the loaded window, at openingSize() where the platform lets an application choose.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::uimarkup::mobile

#endif // COM_EXAMPLE_UIMARKUP_MOBILE_TASKSAPP_HPP
