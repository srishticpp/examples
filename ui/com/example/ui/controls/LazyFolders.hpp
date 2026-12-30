// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a tree model ControlsPlayground fills only when a folder is opened, ten items at a time.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_LAZYFOLDERS_HPP
#define COM_EXAMPLE_UI_CONTROLS_LAZYFOLDERS_HPP

#include "com/example/ui/controls/Log.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/** @brief Folders whose items are listed only when a folder is opened, ten at a time. */
class LazyFolders final : public AbstractTreeModel<String>, public DefaultObject {
public:
   /// Makes a library of five unopened folders that notes each load in @p log.
   explicit LazyFolders(Log log);

   /// "Library", the root item.
   String root() const override;

   /// Five folders under the library; the items listed so far under a folder.
   sint childCount(String item) const override;

   /// The folder or item at @p index under @p item.
   String childAt(String item, sint index) const override;

   /// Whether @p item is an item rather than the library or a folder.
   sbool isLeaf(String item) const override;

   /// Whether @p parent is a folder with fewer than thirty items listed.
   sbool canFetchMore(String parent) const override;

   /// Lists the next ten items of @p parent and announces them.
   void fetchMore(String parent) override;

private:
   sint listed(const String& folder) const;

   void setListed(const String& folder, sint count);

   struct Data {
      Log                  dLog{ null };
      DynamicArray<String> dFolders;
      DynamicArray<sint>   dCounts;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_LAZYFOLDERS_HPP
