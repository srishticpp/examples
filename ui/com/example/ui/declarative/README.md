# The declarative playground

`UiDeclarativePlayground` shows every tag the markup registry knows -- every framework component, value and object --
in each of its states, written in markup and driven by C++ controllers.

Build the `UiDeclarativePlayground` target as the repository's README describes, and pass `--page <name>` to open
one page, for example `--page slots`.

## Pages

Every page is a document and a controller deriving from `PlaygroundBench`, which gives every page the same bar
and the same event log:

- **Right to left** mirrors the matrix.
- **Next theme** steps through the themes.
- **Style sheet** installs and removes the page's own style sheet, whose `.demo` rules style the "styled" states.
- **Disable matrix** disables everything under the matrix, so every control shows its inherited disabled state.
- **Reduced motion** turns the animator's reduced motion on and off.
- **Reset** puts every control back as the document made it -- each controller records what its controls hold
  when the page loads (`record`) and resets its binding sources (`resetValues`) -- and logs it.

Every page opens inside the headless work area of 1280 by 700 and fits it, which the page's tests hold.

| Page | Class |
|---|---|
| `--page buttons` | `ButtonFamilyPage` |
| `--page layouts` | `LayoutsPage` |
| `--page inputs` | `InputsPage` |
| `--page dates` | `DatesPage` |
| `--page calendars` | `DatesPage` |
| `--page containers` | `ContainersPage` |
| `--page surfaces` | `ContainersPage` |
| `--page feedback` | `FeedbackPage` |
| `--page notices` | `FeedbackPage` |
| `--page navigation` | `NavigationPage` |
| `--page tabs` | `NavigationPage` |
| `--page windows` | `WindowsPage` |
| `--page menus` | `MenusPage` |
| `--page lists` | `ListsPage` |
| `--page data` | `DataPage` |
| `--page documents` | `DocumentsPage` |
| `--page charts` | `ChartsPage` |
| `--page axes` | `ChartAxesPage` |
| `--page slots` | `SlotsPage` |
| `--page media` | `MediaPage` |
| `--page richtext` | `RichTextPage` |

## Tags, and the states each page's markup sets

Generated from the pages' documents against the registry's metadata: each of its 182 tags is on a page (the
"Page" column names the class, which may hold two pages). The states column lists what the documents themselves
set; the bar adds disabled, right to left, every theme, the style sheet and reduced motion to every tag on the
page, and the controllers add the rest -- a model filled and emptied, a value stepped, a dialog opened, an error
raised -- which the page's tests name.

| Tag | Kind | Page | States set in markup |
|---|---|---|---|
| `AbsoluteLayout` | component | Layouts | — |
| `Accordion` | component | Containers | bound, bound two ways, disabled, handler |
| `Affector` | value | Media | — |
| `AreaSeries` | object | Charts | bound |
| `Avatar` | component | Feedback | disabled, styled |
| `Badge` | component | Feedback | disabled, styled |
| `Banner` | component | Feedback | bound, disabled, handler, styled |
| `Bar3DSeries` | object | Charts | bound |
| `BarSeries` | object | ChartAxes, Charts | bound |
| `BorderLayout` | component | Layouts | — |
| `Breadcrumb` | component | Navigation | disabled, handler, styled |
| `BrowserView` | component | Documents | — |
| `Button` | component | 17 of the 17 classes | handler, styled |
| `CalendarView` | component | Dates | bound, bound two ways, disabled, handler, styled |
| `CameraView` | component | Media | — |
| `Card` | component | Containers | disabled, styled |
| `CategoryAxis` | object | ChartAxes | — |
| `Chart` | component | ChartAxes, Charts | — |
| `Chart3D` | component | ChartAxes, Charts | bound two ways |
| `ChartAnnotation` | value | Charts | — |
| `CheckBox` | component | ButtonFamily, Windows | bound two ways, handler |
| `CheckTreeItem` | value | Lists | — |
| `CheckTreeView` | component | Lists | bound two ways, handler |
| `Chip` | component | ButtonFamily, Layouts | disabled, handler, selected, styled |
| `CodeView` | component | Documents | bound two ways, styled |
| `ColorDialog` | window | Windows | handler |
| `ColorSwatch` | component | Inputs | bound, disabled, handler, selected, styled |
| `Column` | component | 17 of the 17 classes | — |
| `ColumnView` | component | Data | bound, handler |
| `ComboBox` | component | Lists | bound two ways, disabled, handler |
| `Command` | value | Menus | — |
| `CommandLinkButton` | component | ButtonFamily | disabled, handler, styled |
| `CommandPalette` | component | Menus | handler |
| `CommandPaletteEntry` | value | Menus | — |
| `Completer` | object | Lists | — |
| `ContextMenu` | component | Menus | — |
| `CopyButton` | component | ButtonFamily | disabled, handler, styled |
| `CustomCursor` | value | Slots | — |
| `DateRangePicker` | component | Dates | bound, bound two ways, disabled, handler, styled |
| `DateTimeAxis` | object | ChartAxes | — |
| `DateTimePicker` | component | Dates | bound, bound two ways, disabled, handler, styled |
| `DiagramEdge` | object | Media | — |
| `DiagramNode` | object | Media | — |
| `DiagramView` | component | Media | bound two ways |
| `Dial` | component | Inputs | bound, bound two ways, disabled, handler, styled |
| `Dialog` | window | Windows | handler |
| `DialogAction` | value | Windows | — |
| `DiffView` | component | Documents | bound two ways |
| `DockLayout` | component | Layouts | — |
| `DockPanel` | value | Windows | — |
| `DockWorkspace` | component | Windows | — |
| `DoubleValidator` | object | Inputs | — |
| `Drawer` | component | Containers | bound, bound two ways, disabled, handler, styled |
| `Effect` | value | Slots | — |
| `EllipseItem` | object | Media | — |
| `Emitter` | object | Media | — |
| `EmptyState` | component | Feedback | bound, disabled, styled |
| `ExpansionPanel` | component | Containers | bound, bound two ways, disabled, handler, styled |
| `FindBar` | component | Menus | handler |
| `FontComboBox` | component | Lists | bound two ways, handler |
| `FontDialog` | window | Windows | handler |
| `FormLayout` | component | Layouts | — |
| `Gauge` | component | Charts | bound |
| `GraphicsScene` | object | Media | — |
| `GraphicsView` | component | Media | — |
| `Grid` | component | ButtonFamily, Containers, Dates, Feedback, Inputs, Layouts, Navigation | — |
| `GroupBox` | component | Containers | bound, bound two ways, disabled, styled |
| `HistogramSeries` | object | ChartAxes, Charts | bound |
| `HtmlView` | component | Documents | — |
| `Hyperlink` | component | ButtonFamily | disabled, handler, styled |
| `ImageView` | component | Slots | disabled, handler |
| `InputDialog` | window | Windows | handler |
| `IntegerValidator` | object | Inputs | — |
| `Label` | component | 17 of the 17 classes | bound |
| `LcdNumber` | component | Feedback | bound, disabled, styled |
| `Light` | value | Media | — |
| `LineItem` | object | Media | — |
| `LineSeries` | object | Charts | bound |
| `ListView` | component | Lists | bound two ways, handler |
| `LogView` | component | Documents | — |
| `LogarithmicAxis` | object | ChartAxes | — |
| `LottieView` | component | Media | bound two ways |
| `MapMarker` | value | Media | — |
| `MapPolygon` | value | Media | — |
| `MapPolyline` | value | Media | — |
| `MapView` | component | Media | bound two ways |
| `MarkdownView` | component | Documents | — |
| `Material` | value | Media | — |
| `MathTextView` | component | Documents | — |
| `MathView` | component | Documents | — |
| `MdiArea` | component | Windows | handler |
| `MdiSubWindow` | component | Windows | — |
| `Menu` | component | Menus | — |
| `MenuBar` | component | Menus | — |
| `MenuItem` | component | Menus | handler, selected |
| `Mesh` | value | Media | — |
| `MessageDialog` | window | Windows | handler |
| `NavigationItem` | value | Navigation | — |
| `NavigationRail` | component | Navigation | bound, bound two ways, disabled, handler, styled |
| `NumericAxis` | object | ChartAxes, Charts | — |
| `NumericField` | component | Inputs | bound, bound two ways, disabled, handler, styled |
| `PageIndicator` | component | Navigation | bound, bound two ways, disabled, handler, styled |
| `Pagination` | component | Navigation | bound, bound two ways, disabled, handler, styled |
| `ParticleSystem` | object | Media | — |
| `ParticleView` | component | Media | — |
| `PasswordField` | component | Inputs | bound, bound two ways, disabled, placeholder, styled |
| `PdfEditor` | component | Slots | — |
| `PdfViewer` | component | Documents | bound two ways |
| `PieChart` | component | Charts | bound |
| `PolarChart` | component | Charts | bound |
| `Popover` | component | Windows | — |
| `ProgressBar` | component | Feedback | bound, disabled, handler, styled |
| `ProgressDialog` | window | Windows | handler |
| `RadarChart` | component | Charts | bound |
| `RadioButton` | component | ButtonFamily | disabled, handler, selected, styled |
| `RadioGroup` | object | ButtonFamily | — |
| `RangeSlider` | component | Inputs | bound, bound two ways, disabled, handler, styled |
| `RatingControl` | component | Inputs | bound two ways, disabled, handler, read-only, styled |
| `RectangleItem` | object | Media | — |
| `RegexValidator` | object | Inputs | — |
| `ResizeHandle` | component | Containers | disabled, handler, styled |
| `RichTextEditor` | component | RichText | bound two ways, handler, placeholder |
| `RichTextOutlineView` | component | RichText | — |
| `RichTextToolbar` | component | RichText | — |
| `Row` | component | 17 of the 17 classes | — |
| `Scatter3DSeries` | object | ChartAxes, Charts | bound |
| `ScatterSeries` | object | ChartAxes, Charts | bound |
| `Scene` | object | Media | — |
| `SceneNode` | object | Media | — |
| `SceneView3D` | component | Media | — |
| `ScrollBar` | component | Inputs | bound, bound two ways, disabled, handler, styled |
| `ScrollView` | component | Containers, Documents, RichText | disabled, styled |
| `SearchField` | component | Inputs | bound, bound two ways, disabled, handler, placeholder, styled |
| `Segment` | value | Lists | — |
| `SegmentedControl` | component | Lists | bound two ways, handler |
| `SelectionScope` | component | Containers | disabled, styled |
| `Separator` | component | ButtonFamily, Menus | disabled, styled |
| `ShortcutField` | component | Inputs | bound, bound two ways, disabled, handler, styled |
| `SkeletonLoader` | component | Feedback | bound, disabled, styled |
| `Slider` | component | Charts, Inputs, Media | bound, bound two ways, disabled, handler, styled |
| `Sparkline` | component | Charts | bound |
| `Spinner` | component | Feedback | bound, disabled, styled |
| `SplitButton` | component | Menus | handler |
| `SplitLayout` | component | Layouts | handler, styled |
| `SplitView` | component | Containers, Data, Documents | bound, bound two ways, disabled, handler, styled |
| `SrishtiRichTextEditor` | component | RichText | handler |
| `SrishtiWindow` | window | 17 of the 17 classes | handler |
| `Stack` | component | Layouts | — |
| `StatusBar` | component | Containers | disabled, styled |
| `StringItem` | value | Lists | — |
| `StringListModel` | object | Lists | — |
| `Surface3DSeries` | object | ChartAxes, Charts | bound |
| `SvgView` | component | Documents | — |
| `SwipeView` | component | Navigation | bound, bound two ways, disabled, handler, styled |
| `Switch` | component | ButtonFamily | bound, bound two ways, disabled, handler, selected, styled |
| `TabPage` | component | Navigation | — |
| `TabView` | component | Navigation | bound, bound two ways, disabled, handler, styled |
| `TableColumn` | object | Data | — |
| `TableView` | component | Data | bound, handler, placeholder |
| `TextArea` | component | Inputs, Menus, Windows | bound, bound two ways, disabled, placeholder, styled |
| `TextField` | component | Inputs, Layouts, Lists, Media, Windows | bound, bound two ways, disabled, handler, placeholder, styled |
| `TextItem` | object | Media | — |
| `TileSource` | value | Media | — |
| `Toast` | component | Feedback, Windows | bound, disabled, handler, styled |
| `ToggleButton` | component | Slots | disabled, handler, selected, styled |
| `ToolBar` | component | Menus | — |
| `ToolBarArea` | component | Menus, Windows | — |
| `ToolBarPlacement` | value | Menus | — |
| `Tooltip` | value | Slots | — |
| `TreeColumn` | object | Data | — |
| `TreeView` | component | Data | bound |
| `Treemap` | component | Charts | bound |
| `UndoStack` | object | Inputs | — |
| `UndoView` | component | Data | bound |
| `VideoView` | component | Media | handler |
| `VirtualKeyboard` | component | Media | bound two ways |
| `VirtualKeyboardLayout` | value | Media | — |
| `WebView` | component | Documents | bound two ways, handler |
| `Window` | window | Windows | — |
| `Wizard` | window | Windows | handler |
| `WizardPage` | value | Windows | — |
| `WrapLayout` | component | Layouts | — |

## Tests

The playground's regression tests are in `examples/uimarkup/test/src/`, built with the
other examples:

- `test_DeclarativePlayground.cpp`
- `test_DeclarativePlaygroundAxes.cpp`
- `test_DeclarativePlaygroundCharts.cpp`
- `test_DeclarativePlaygroundContainers.cpp`
- `test_DeclarativePlaygroundData.cpp`
- `test_DeclarativePlaygroundDates.cpp`
- `test_DeclarativePlaygroundDocuments.cpp`
- `test_DeclarativePlaygroundFeedback.cpp`
- `test_DeclarativePlaygroundLayouts.cpp`
- `test_DeclarativePlaygroundLists.cpp`
- `test_DeclarativePlaygroundMedia.cpp`
- `test_DeclarativePlaygroundMenus.cpp`
- `test_DeclarativePlaygroundNavigation.cpp`
- `test_DeclarativePlaygroundRichText.cpp`
- `test_DeclarativePlaygroundSlots.cpp`
- `test_DeclarativePlaygroundWindows.cpp`

## Not shown

- The tests drive the controls through `UiRobot` and the controllers. Real operating-system input reaches a page
  only where the host lets a tool drive its window; otherwise the pages are checked by their rendered frames.
