# com::srishticpp::ui -- the retained desktop UI toolkit. Desktop-only, and each
# demo opens a window, so the group is excluded from run-smoke.sh.
srishti_ui_example(UiHelloWindowDemo         com/example/ui/windows/HelloWindowDemo.cpp)
srishti_ui_example(UiShellWindowDemo         com/example/ui/windows/ShellWindowDemo.cpp)
srishti_ui_example(UiMultiWindowDemo         com/example/ui/windows/MultiWindowDemo.cpp)
srishti_ui_example(UiDesktopFeaturesDemo     com/example/ui/windows/DesktopFeaturesDemo.cpp
                                             com/example/ui/windows/GesturePad.cpp)
srishti_ui_example(UiTrayAndWindowFlagsDemo  com/example/ui/windows/TrayAndWindowFlagsDemo.cpp
                                             com/example/ui/windows/TrayAndWindowFlagsParts.cpp)
srishti_ui_example(UiSplashScreenDemo        com/example/ui/windows/SplashScreenDemo.cpp)
srishti_ui_example(UiDesktopGapsPlayground   com/example/ui/windows/DesktopGapsPlayground.cpp
                                             com/example/ui/windows/Box.cpp
                                             com/example/ui/windows/CountStep.cpp
                                             com/example/ui/windows/DragChip.cpp
                                             com/example/ui/windows/Plate.cpp)
srishti_ui_example(UiLayoutsDemo             com/example/ui/layout/LayoutsDemo.cpp
                                             com/example/ui/layout/LayoutsSized.cpp)
srishti_ui_example(UiFormLayoutDemo          com/example/ui/layout/FormLayoutDemo.cpp)
srishti_ui_example(UiContainerMovePlayground com/example/ui/layout/ContainerMovePlayground.cpp)
srishti_ui_example(UiRearrangingControlsPlayground com/example/ui/layout/RearrangingControlsPlayground.cpp)
srishti_ui_example(UiResizeHandleDemo        com/example/ui/layout/ResizeHandleDemo.cpp
                                             com/example/ui/layout/ResizeHandleSized.cpp)
srishti_ui_example(UiControlsDemo            com/example/ui/controls/ControlsDemo.cpp
                                             com/example/ui/controls/ControlsParts.cpp)
srishti_ui_example(UiCalendarDemo            com/example/ui/controls/CalendarDemo.cpp)
srishti_ui_example(UiSmallControlsDemo     com/example/ui/controls/SmallControlsDemo.cpp
                                           com/example/ui/controls/SmallControlsParts.cpp)
srishti_ui_example(UiCopyButtonDemo        com/example/ui/controls/CopyButtonDemo.cpp)
srishti_ui_example(UiTableColumnsDemo      com/example/ui/controls/TableColumnsDemo.cpp
                                           com/example/ui/controls/ModuleModel.cpp)
srishti_ui_example(UiBreadcrumbDemo        com/example/ui/controls/BreadcrumbDemo.cpp
                                           com/example/ui/controls/BreadcrumbParts.cpp)
srishti_ui_example(UiBannerChipDemo        com/example/ui/controls/BannerChipDemo.cpp
                                           com/example/ui/controls/BannerChipParts.cpp)
srishti_ui_example(UiSplitButtonDemo       com/example/ui/controls/SplitButtonDemo.cpp)
srishti_ui_example(UiRangeSliderDemo       com/example/ui/controls/RangeSliderDemo.cpp)
srishti_ui_example(UiNavigationDemo        com/example/ui/controls/NavigationDemo.cpp)
srishti_ui_example(UiSwipeViewDemo         com/example/ui/controls/SwipeViewDemo.cpp)
srishti_ui_example(UiSegmentedControlDemo  com/example/ui/controls/SegmentedControlDemo.cpp)
srishti_ui_example(UiAvatarDemo            com/example/ui/controls/AvatarDemo.cpp)
srishti_ui_example(UiRatingControlDemo     com/example/ui/controls/RatingControlDemo.cpp)
srishti_ui_example(UiDialDemo              com/example/ui/controls/DialDemo.cpp)
srishti_ui_example(UiReadOnlyPlayground    com/example/ui/controls/ReadOnlyPlayground.cpp)
srishti_ui_example(UiShortcutsAndFocusPlayground com/example/ui/controls/ShortcutsAndFocusPlayground.cpp)
srishti_ui_example(UiRadioGroupPlayground  com/example/ui/controls/RadioGroupPlayground.cpp)
srishti_ui_example(UiPaginationDemo        com/example/ui/controls/PaginationDemo.cpp)
srishti_ui_example(UiSkeletonLoaderDemo    com/example/ui/controls/SkeletonLoaderDemo.cpp)
srishti_ui_example(UiControlsPlayground    com/example/ui/controls/ControlsPlayground.cpp
                                           com/example/ui/controls/LazyFolders.cpp
                                           com/example/ui/controls/Log.cpp
                                           com/example/ui/controls/PagedLines.cpp
                                           com/example/ui/controls/PagedOrders.cpp)
srishti_ui_example(UiBrowserViewDemo       com/example/ui/controls/BrowserViewDemo.cpp)
srishti_ui_example(UiBrowserViewPlayground com/example/ui/controls/BrowserViewPlayground.cpp
                                           com/example/ui/controls/FixedBox.cpp
                                           com/example/ui/controls/PageAndSide.cpp
                                           com/example/ui/controls/Playground.cpp)
srishti_ui_example(UiBrowserViewFormDemo   com/example/ui/controls/BrowserViewFormDemo.cpp
                                           com/example/ui/controls/VideoBox.cpp)
srishti_ui_example(UiMessagesDemo            com/example/ui/dialogs/MessagesDemo.cpp)
srishti_ui_example(UiToastDemo               com/example/ui/dialogs/ToastDemo.cpp
                                             com/example/ui/dialogs/ToastParts.cpp)
srishti_ui_example(UiPopoverDemo             com/example/ui/dialogs/PopoverDemo.cpp
                                             com/example/ui/dialogs/PopoverParts.cpp)
srishti_ui_example(UiDialogsDemo             com/example/ui/dialogs/DialogsDemo.cpp)
srishti_ui_example(UiTextUnicodeDemo         com/example/ui/text/TextUnicodeDemo.cpp)
srishti_ui_example(UiTabsDemo                com/example/ui/text/TabsDemo.cpp)
# Registers a font read from fonts/ beside the program, which is copied there again whenever a file in it changes.
srishti_ui_example(UiFontRegistrationPlayground com/example/ui/text/FontRegistrationPlayground.cpp)
if(TARGET UiFontRegistrationPlayground)
  file(GLOB _srishti_playground_fonts CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/com/example/ui/text/fonts/*")
  add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/UiFontRegistrationPlayground-fonts.stamp"
                     COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/com/example/ui/text/fonts"
                             "$<TARGET_FILE_DIR:UiFontRegistrationPlayground>/fonts"
                     COMMAND ${CMAKE_COMMAND} -E touch "${CMAKE_CURRENT_BINARY_DIR}/UiFontRegistrationPlayground-fonts.stamp"
                     DEPENDS ${_srishti_playground_fonts}
                     VERBATIM)
  add_custom_target(UiFontRegistrationPlayground-fonts
                    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/UiFontRegistrationPlayground-fonts.stamp")
  add_dependencies(UiFontRegistrationPlayground UiFontRegistrationPlayground-fonts)
endif()
srishti_ui_example(UiCodeViewDemo            com/example/ui/text/CodeViewDemo.cpp)
srishti_ui_example(UiDiffViewDemo            com/example/ui/text/DiffViewDemo.cpp)
srishti_ui_example(UiInputValidationDemo     com/example/ui/text/InputValidationDemo.cpp
                                             com/example/ui/text/CityModel.cpp
                                             com/example/ui/text/EvenNumber.cpp
                                             com/example/ui/text/StateNames.cpp)
srishti_ui_example(UiLanguageSwitchDemo      com/example/ui/i18n/LanguageSwitchDemo.cpp
                                             com/example/ui/i18n/ListedStrings.cpp)
srishti_ui_example(UiRightToLeftDemo         com/example/ui/i18n/RightToLeftDemo.cpp)
srishti_ui_example(UiDocumentViewsDemo       com/example/ui/documents/DocumentViewsDemo.cpp)
srishti_ui_example(UiDrawingDemo             com/example/ui/graphics/DrawingDemo.cpp
                                             com/example/ui/graphics/Drawing.cpp)
srishti_ui_example(UiPrintDemo               com/example/ui/printing/PrintDemo.cpp com/example/ui/printing/Report.cpp)
srishti_ui_example(UiImagesDemo              com/example/ui/graphics/ImagesDemo.cpp com/example/ui/graphics/Painted.cpp)
srishti_ui_example(UiScenePlayground         com/example/ui/graphics/ScenePlayground.cpp
                                             com/example/ui/graphics/Face.cpp
                                             com/example/ui/graphics/FontSample.cpp
                                             com/example/ui/graphics/ModuleTable.cpp
                                             com/example/ui/graphics/TurnHandle.cpp)
srishti_ui_example(UiRound6Playground        com/example/ui/controls/Round6Playground.cpp
                                            com/example/ui/controls/KeyboardLayouts.cpp)
srishti_ui_example(UiRound7Playground        com/example/ui/controls/Round7Playground.cpp)
srishti_ui_example(UiRound8Playground        com/example/ui/controls/Round8Playground.cpp
                                           com/example/ui/controls/AdaptiveRow.cpp)
# The round 9 playground also drives oauth, biometric, serial and bluetooth, none of which ui needs: it is built
# only where all four are installed.
if(TARGET Srishti::oauth AND TARGET Srishti::biometric AND TARGET Srishti::serial AND TARGET Srishti::bluetooth
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/com/example/ui/controls/Round9Playground.cpp")
  srishti_ui_example(UiRound9Playground      com/example/ui/controls/Round9Playground.cpp
                                             com/example/ui/controls/AdaptiveRow.cpp
                                             com/example/ui/controls/ModuleTasks.cpp
                                             com/example/ui/controls/OAuthPane.cpp
                                             com/example/ui/controls/BiometricPane.cpp
                                             com/example/ui/controls/SerialPane.cpp
                                             com/example/ui/controls/BluetoothPane.cpp)
endif()
srishti_ui_example(UiRound10Playground       com/example/ui/controls/Round10Playground.cpp)
srishti_ui_example(UiRound11Playground       com/example/ui/controls/Round11Playground.cpp)
srishti_ui_example(UiPopupEdgesPlayground    com/example/ui/controls/PopupEdgesPlayground.cpp)
srishti_ui_example(UiVideoPlaybackDemo      com/example/ui/graphics/VideoPlaybackDemo.cpp
                                            com/example/ui/graphics/Playback.cpp
                                            com/example/ui/graphics/Player.cpp)
srishti_ui_example(UiVideoViewDemo          com/example/ui/graphics/VideoViewDemo.cpp
                                            com/example/ui/graphics/VideoViewParts.cpp)
srishti_ui_example(UiCustomMediaFormatDemo  com/example/ui/graphics/CustomMediaFormatDemo.cpp
                                            com/example/ui/graphics/InventedFormats.cpp
                                            com/example/ui/graphics/RingsMedia.cpp
                                            com/example/ui/graphics/RingsProvider.cpp
                                            com/example/ui/graphics/ToneMedia.cpp
                                            com/example/ui/graphics/ToneProvider.cpp)
srishti_ui_example(UiVideoPlayerDemo        com/example/ui/graphics/VideoPlayerDemo.cpp
                                            com/example/ui/graphics/VideoPlayerParts.cpp)
srishti_ui_example(UiChartDashboardDemo    com/example/ui/charts/ChartDashboardDemo.cpp)
srishti_ui_example(UiDiagramDemo           com/example/ui/diagrams/DiagramDemo.cpp)
srishti_ui_example(UiMathViewDemo          com/example/ui/math/MathViewDemo.cpp)
srishti_ui_example(UiMathTextDemo          com/example/ui/math/MathTextDemo.cpp)
srishti_ui_example(UiMathPlayground        com/example/ui/math/MathPlayground.cpp)
srishti_ui_example(UiChartEngineDemo       com/example/ui/charts/ChartEngineDemo.cpp)
srishti_ui_example(UiChartGalleryDemo      com/example/ui/charts/ChartGalleryDemo.cpp)
srishti_ui_example(UiListVirtualizationDemo  com/example/ui/performance/ListVirtualizationDemo.cpp
                                             com/example/ui/performance/MillionRows.cpp)
srishti_ui_example(UiDarkThemeDemo           com/example/ui/theming/DarkThemeDemo.cpp
                                             com/example/ui/theming/DarkThemeParts.cpp
                                             com/example/ui/theming/Swatch.cpp)
srishti_ui_example(UiStylePlayground         com/example/ui/theming/StylePlayground.cpp)
# The declarative playground: every markup tag in every state of its matrix, a page per batch as components become
# declarative. Its controller's SR_CLASS is in its .reflect.cpp, so srishti_reflection() keeps it in the program.
if(TARGET Srishti::uimarkup)
  srishti_ui_example(UiDeclarativePlayground com/example/ui/declarative/DeclarativePlayground.cpp
                                             com/example/ui/declarative/ButtonFamilyPage.cpp
                                             com/example/ui/declarative/ButtonFamilyController.cpp
                                             com/example/ui/declarative/ButtonFamilyController.reflect.cpp
                                             com/example/ui/declarative/LayoutsPage.cpp
                                             com/example/ui/declarative/LayoutsController.cpp
                                             com/example/ui/declarative/LayoutsController.reflect.cpp
                                             com/example/ui/declarative/InputsPage.cpp
                                             com/example/ui/declarative/InputsController.cpp
                                             com/example/ui/declarative/InputsController.reflect.cpp
                                             com/example/ui/declarative/PlaygroundBench.cpp
                                             com/example/ui/declarative/PlaygroundBench.reflect.cpp
                                             com/example/ui/declarative/DatesPage.cpp
                                             com/example/ui/declarative/DatesController.cpp
                                             com/example/ui/declarative/DatesController.reflect.cpp
                                             com/example/ui/declarative/ContainersPage.cpp
                                             com/example/ui/declarative/ContainersController.cpp
                                             com/example/ui/declarative/ContainersController.reflect.cpp
                                             com/example/ui/declarative/FeedbackPage.cpp
                                             com/example/ui/declarative/FeedbackController.cpp
                                             com/example/ui/declarative/FeedbackController.reflect.cpp
                                             com/example/ui/declarative/NavigationPage.cpp
                                             com/example/ui/declarative/NavigationController.cpp
                                             com/example/ui/declarative/NavigationController.reflect.cpp
                                             com/example/ui/declarative/WindowsPage.cpp
                                             com/example/ui/declarative/WindowsController.cpp
                                             com/example/ui/declarative/WindowsController.reflect.cpp
                                             com/example/ui/declarative/DialogsController.cpp
                                             com/example/ui/declarative/DialogsController.reflect.cpp
                                             com/example/ui/declarative/MenusPage.cpp
                                             com/example/ui/declarative/MenusController.cpp
                                             com/example/ui/declarative/MenusController.reflect.cpp
                                             com/example/ui/declarative/Contact.cpp
                                             com/example/ui/declarative/Contact.reflect.cpp
                                             com/example/ui/declarative/ListsPage.cpp
                                             com/example/ui/declarative/ListsController.cpp
                                             com/example/ui/declarative/ListsController.reflect.cpp
                                             com/example/ui/declarative/DataPage.cpp
                                             com/example/ui/declarative/DataController.cpp
                                             com/example/ui/declarative/DataController.reflect.cpp
                                             com/example/ui/declarative/DocumentsPage.cpp
                                             com/example/ui/declarative/DocumentsController.cpp
                                             com/example/ui/declarative/DocumentsController.reflect.cpp
                                             com/example/ui/declarative/MediaPage.cpp
                                             com/example/ui/declarative/MediaController.cpp
                                             com/example/ui/declarative/MediaController.reflect.cpp
                                             com/example/ui/declarative/ChartsPage.cpp
                                             com/example/ui/declarative/ChartsController.cpp
                                             com/example/ui/declarative/ChartsController.reflect.cpp
                                             com/example/ui/declarative/ChartAxesPage.cpp
                                             com/example/ui/declarative/ChartAxesController.cpp
                                             com/example/ui/declarative/ChartAxesController.reflect.cpp
                                             com/example/ui/declarative/SlotsPage.cpp
                                             com/example/ui/declarative/SlotsController.cpp
                                             com/example/ui/declarative/SlotsController.reflect.cpp
                                             com/example/ui/declarative/RichTextPage.cpp
                                             com/example/ui/declarative/RichTextController.cpp
                                             com/example/ui/declarative/RichTextController.reflect.cpp)
  srishti_reflection(UiDeclarativePlayground)
endif()
srishti_ui_example(UiAnimationDemo           com/example/ui/animation/AnimationDemo.cpp
                                             com/example/ui/animation/FrameStats.cpp
                                             com/example/ui/animation/Page.cpp
                                             com/example/ui/animation/Playground.cpp
                                             com/example/ui/animation/Preview.cpp
                                             com/example/ui/animation/Stage.cpp
                                             com/example/ui/animation/Subject.cpp)
srishti_ui_example(UiTransformsDemo          com/example/ui/animation/TransformsDemo.cpp)
srishti_ui_example(UiUndoDemo                com/example/ui/undo/UndoDemo.cpp com/example/ui/undo/CountStep.cpp)
srishti_ui_example(UiSvgDemo                 com/example/ui/svg/SvgDemo.cpp)
add_subdirectory(svg/playground)
add_subdirectory(modelview)
add_subdirectory(completeness)
srishti_ui_example(UiIconDemo                com/example/ui/icons/IconDemo.cpp)
add_subdirectory(icons/playground)
srishti_ui_example(UiRichTextDemo            com/example/ui/richtext/RichTextDemo.cpp)
srishti_ui_example(UiRichTextIconsDemo       com/example/ui/richtext/RichTextIconsDemo.cpp)
srishti_ui_example(UiRichTextFieldDemo       com/example/ui/richtext/RichTextFieldDemo.cpp)
add_subdirectory(richtext/editor)
add_subdirectory(pdf/playground)
