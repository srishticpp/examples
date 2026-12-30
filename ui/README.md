# ui examples

## Module purpose

Windows, controls, graphics, layout and printing

## Required installation feature

Install the SDK with the `ui` feature selected; these examples are then staged under `<version>/examples/ui/`.

## Primary namespace

`com::srishticpp::ui`

## Start here

[`com/example/ui/windows/HelloWindowDemo.cpp`](com/example/ui/windows/HelloWindowDemo.cpp) — open a window with a label in it.

## Examples by capability

### controls

Buttons, fields, lists, and the rest of the widget set.

- [`com/example/ui/controls/ControlsDemo.cpp`](com/example/ui/controls/ControlsDemo.cpp) — every standard control, and what each one reports.
- [`com/example/ui/controls/CalendarDemo.cpp`](com/example/ui/controls/CalendarDemo.cpp) — every way to ask a reader for a date, on one screen.
- [`com/example/ui/controls/SmallControlsDemo.cpp`](com/example/ui/controls/SmallControlsDemo.cpp) — the small controls: switch, search field, numeric field, spinner, empty state.
- [`com/example/ui/controls/CopyButtonDemo.cpp`](com/example/ui/controls/CopyButtonDemo.cpp) — a copy that says it happened: fixed text, text read at the press, and a label.
- [`com/example/ui/controls/TableColumnsDemo.cpp`](com/example/ui/controls/TableColumnsDemo.cpp) — sorting, column widths, and editing a cell, over one table.
- [`com/example/ui/controls/BreadcrumbDemo.cpp`](com/example/ui/controls/BreadcrumbDemo.cpp) — a trail of places, and the way back up it.
- [`com/example/ui/controls/BannerChipDemo.cpp`](com/example/ui/controls/BannerChipDemo.cpp) — a message that stays, and the tokens a filter is made of.
- [`com/example/ui/controls/SplitButtonDemo.cpp`](com/example/ui/controls/SplitButtonDemo.cpp) — the usual action, and the others behind a chevron.
- [`com/example/ui/controls/RangeSliderDemo.cpp`](com/example/ui/controls/RangeSliderDemo.cpp) — a range slider choosing a band between two thumbs, with a gap kept between them.
- [`com/example/ui/controls/NavigationDemo.cpp`](com/example/ui/controls/NavigationDemo.cpp) — a navigation rail beside the page, and a drawer that slides over it or opens beside it.
- [`com/example/ui/controls/SwipeViewDemo.cpp`](com/example/ui/controls/SwipeViewDemo.cpp) — an onboarding flow: pages that swipe, dots that follow them, and buttons that turn them from code.
- [`com/example/ui/controls/SegmentedControlDemo.cpp`](com/example/ui/controls/SegmentedControlDemo.cpp) — a segmented control switching between modes, with icons and a disabled segment.
- [`com/example/ui/controls/AvatarDemo.cpp`](com/example/ui/controls/AvatarDemo.cpp) — avatars: initials on a colour chosen by the name, a picture, the three shapes, and no name at all.
- [`com/example/ui/controls/RatingControlDemo.cpp`](com/example/ui/controls/RatingControlDemo.cpp) — a rating given in half stars with a preview, and one shown read-only.
- [`com/example/ui/controls/ReadOnlyPlayground.cpp`](com/example/ui/controls/ReadOnlyPlayground.cpp) — read-only controls: every control whose value the reader edits, bound one way to a source, beside the application's own disabled and read-only requests, with an event log.
- [`com/example/ui/controls/ShortcutsAndFocusPlayground.cpp`](com/example/ui/controls/ShortcutsAndFocusPlayground.cpp) — shortcuts, focus and command state: a menu bar set before the window opens, context menus whose shortcuts are their control's, the focus leaving a control that is locked or hidden, controls following their command, a switch following the theme, and menus retitled by setTitle() and by a bound title, which the macOS system menu bar follows, with an event log.
- [`com/example/ui/controls/RadioGroupPlayground.cpp`](com/example/ui/controls/RadioGroupPlayground.cpp) — radio group index: the selection as a number, bound both ways or one way, the buttons bound instead, members joining and leaving, with an event log.
- [`com/example/ui/controls/DialDemo.cpp`](com/example/ui/controls/DialDemo.cpp) — dials: a volume knob with ends, and a wrapping compass bearing.
- [`com/example/ui/controls/PaginationDemo.cpp`](com/example/ui/controls/PaginationDemo.cpp) — pagination over a long list, folding far pages into an ellipsis.
- [`com/example/ui/controls/SkeletonLoaderDemo.cpp`](com/example/ui/controls/SkeletonLoaderDemo.cpp) — skeleton placeholders that shimmer while a profile loads, then give way to it.
- [`com/example/ui/controls/ControlsPlayground.cpp`](com/example/ui/controls/ControlsPlayground.cpp) — a playground for the newer controls: drawer and navigation rail, swipe view, page indicator and pagination, range slider, dial, rating and segmented control, avatars and skeletons, render transforms, list, table and tree models that load in pages, and the splash screen.
- [`completeness/com/example/completeness/DesktopCompletenessPlayground.cpp`](completeness/com/example/completeness/DesktopCompletenessPlayground.cpp) — a playground for the desktop completeness round: a spline, a secondary and a logarithmic axis, radar and polar charts; a timetable of merged cells, a tree whose keyboard stretches a block of cells, a list that draws a rubber band; Miller columns; tool, dialog and pop-up windows and an MDI area; a checkable group box, hyperlinks, command links and seven-segment numbers; context help; drawing recorded as a picture and exported as SVG; a traffic light run by a state machine; and a page that messages the application.
- [`com/example/ui/controls/BrowserViewDemo.cpp`](com/example/ui/controls/BrowserViewDemo.cpp) — a real web page in the platform's own engine. _(needs a reachable server)_
- [`com/example/ui/controls/BrowserViewFormDemo.cpp`](com/example/ui/controls/BrowserViewFormDemo.cpp) — a web video as one field of an ordinary form. _(needs a reachable server)_
- [`com/example/ui/controls/BrowserViewPlayground.cpp`](com/example/ui/controls/BrowserViewPlayground.cpp) — every way a native page meets a framework window, to try by hand. _(needs a reachable server)_
- [`com/example/ui/declarative/DeclarativePlayground.cpp`](com/example/ui/declarative/DeclarativePlayground.cpp) — the declarative playground: every markup tag in every state of its matrix, page by page -- --page navigation shows the breadcrumbs, pagers, page indicators and navigation rails, and --page tabs the tab views and swipe views, each swipe view with the indicator that follows it, as made, bound both ways, bound one way, disabled, styled and styled while disabled; --page feedback shows the avatars, badges, progress bars (determinate and indeterminate), seven-segment displays, spinners and skeleton loaders, and --page notices the banners, toasts and empty states, as made, bound one way, disabled, styled and styled while disabled; --page containers shows the split views (one with a folded pane), expansion panels, accordions and group boxes, and --page surfaces the cards, drawers, scroll views, selection scopes, status bars and resize handles, as made, bound both ways, disabled, bound one way, styled and styled while disabled; --page dates shows the date and time pickers (a moment, a day alone, a time alone) and the range picker, and --page calendars the calendars (a day and a range), as made, bound both ways, disabled, bound one way, styled and styled while disabled; --page inputs shows every text and numeric input (text, password, search, numeric and shortcut fields, sliders, range sliders, dials, ratings, scroll bars and swatches) as made, bound both ways, disabled, bound one way, styled and styled while disabled, with validators and a shared undo stack declared in s:define; --page layouts shows every layout tag with its child constraints (a form of named, required, trailing and spanning rows, a resizable split with a folded pane, docked, bordered, stacked, absolute and wrapping children); the default page is the button family -- switches, chips, radio buttons and their group, links, command links, copy buttons and separators as made, selected, disabled and styled, three controls bound to one property, with right to left, theme, style sheet and enabled switches, an event log and reset.

### dialogs

Ask, tell, and confirm, in a window of its own.

- [`com/example/ui/dialogs/DialogsDemo.cpp`](com/example/ui/dialogs/DialogsDemo.cpp) — the dialogs a window opens, and how each one answers.
- [`com/example/ui/dialogs/MessagesDemo.cpp`](com/example/ui/dialogs/MessagesDemo.cpp) — every kind of message a window can put in front of a reader.
- [`com/example/ui/dialogs/ToastDemo.cpp`](com/example/ui/dialogs/ToastDemo.cpp) — transient messages that float over the window and take themselves away.
- [`com/example/ui/dialogs/PopoverDemo.cpp`](com/example/ui/dialogs/PopoverDemo.cpp) — panels that belong to a control, on whichever side has room.

### documents

Show a document rather than a control: Markdown, HTML, and pages.

- [`com/example/ui/documents/DocumentViewsDemo.cpp`](com/example/ui/documents/DocumentViewsDemo.cpp) — the three views that show a document rather than a control.

### printing

Print pages painted on a canvas, preview them, set up the page, and save them as a PDF.

- [`com/example/ui/printing/PrintDemo.cpp`](com/example/ui/printing/PrintDemo.cpp) — a report printed, previewed, set up, and saved as a PDF.

### graphics

Draw, and put images on screen.

- [`com/example/ui/graphics/DrawingDemo.cpp`](com/example/ui/graphics/DrawingDemo.cpp) — everything a canvas draws, in one paint callback.
- [`com/example/ui/graphics/ImagesDemo.cpp`](com/example/ui/graphics/ImagesDemo.cpp) — one picture, and the four ways an image view fits it to a box.
- [`com/example/ui/graphics/ScenePlayground.cpp`](com/example/ui/graphics/ScenePlayground.cpp) — a playground for the graphics scene: a floor plan of rooms, turned and scaled furniture, labels, a door drawn as a path and a handle that takes the pointer; selecting, moving, a rubber band, the keyboard and an event log; and zoom and pan shared by a photo viewer, a diagram and the scene.
- [`com/example/ui/controls/Round6Playground.cpp`](com/example/ui/controls/Round6Playground.cpp) — a playground for path operations and strokes, scene collision and groups, chart zoom, pan, streaming and export, 3D surface, bar and scatter charts, the on-screen keyboard, the camera view and recorder, the "Don't ask again" dialog, and controls bound through their properties, with an event log.
- [`com/example/ui/controls/Round7Playground.cpp`](com/example/ui/controls/Round7Playground.cpp) — a playground for the map view -- tiles drawn by the program, cities, markers, a route, an area, missing tiles and reloads, markers stepped through with Page Down and Page Up and pressed with Enter -- and Lottie playback with speed, looping, scrubbing, reduced motion and unsupported features, with a right-to-left switch and an event log.
- [`com/example/ui/controls/Round8Playground.cpp`](com/example/ui/controls/Round8Playground.cpp) — a playground for graphics effects on a picture -- blur, brightness, contrast, saturation, colourising, a glow and its spread, an inner shadow, a drop shadow, an opacity mask read by alpha or luminance, and opacity -- with presets, a reset and an event log.
- [`com/example/ui/controls/Round9Playground.cpp`](com/example/ui/controls/Round9Playground.cpp) — a playground for particle effects -- a fountain, sparks, snow, confetti and smoke with rate, gravity, shape, bursts, pause, disable and reduced motion -- for elastic scrolling and pan momentum, and for the oauth, biometric, serial and bluetooth modules driven from a window without blocking it, with an event log. _(needs a reachable server)_
- [`com/example/ui/controls/Round10Playground.cpp`](com/example/ui/controls/Round10Playground.cpp) — a playground for date, time and range pickers -- a time-only picker, a date-range picker with presets and a calendar choosing ranges by clicks, drags and Shift -- for an accordion that keeps one section open, and for rich tooltips with titles, content, their own delays and an interactive link, with an event log and reset.
- [`com/example/ui/controls/Round11Playground.cpp`](com/example/ui/controls/Round11Playground.cpp) — a playground for controls inside a disabled container -- a form of every common control in a group box that switches off as one, drawing each control disabled and refusing presses, keys and wheel while each keeps its own enabled flag, with an event log and reset.
- [`com/example/ui/controls/PopupEdgesPlayground.cpp`](com/example/ui/controls/PopupEdgesPlayground.cpp) — a playground for popups at the window's edges -- a combo box, a rich tooltip, a popover and a menu opened from each end of a bar along the top and the bottom, each slid back inside and stopping clear of the edge, right to left too, with an event log and reset.
- [`com/example/ui/graphics/VideoPlaybackDemo.cpp`](com/example/ui/graphics/VideoPlaybackDemo.cpp) — playing video in a window: decode on a worker, show on the UI thread.
- [`com/example/ui/graphics/VideoViewDemo.cpp`](com/example/ui/graphics/VideoViewDemo.cpp) — playing a video with the VideoView control: play, pause, seek and mute.
- [`com/example/ui/graphics/CustomMediaFormatDemo.cpp`](com/example/ui/graphics/CustomMediaFormatDemo.cpp) — adding video and sound formats of the application's own, played by VideoView and AudioPlayer.
- [`com/example/ui/graphics/VideoPlayerDemo.cpp`](com/example/ui/graphics/VideoPlayerDemo.cpp) — a video player with an open-file button, playing what the platform can read.

### layout

Arrange components so they resize sensibly.

- [`com/example/ui/layout/LayoutsDemo.cpp`](com/example/ui/layout/LayoutsDemo.cpp) — every layout container, and the parameter that makes it interesting.
- [`com/example/ui/layout/FormLayoutDemo.cpp`](com/example/ui/layout/FormLayoutDemo.cpp) — a form is two columns, not a stack of labelled boxes.
- [`com/example/ui/layout/ContainerMovePlayground.cpp`](com/example/ui/layout/ContainerMovePlayground.cpp) — moving a control to another place with Container::moveChild(): the keyboard, a composition, an open popup and its bindings stay, a move out of reach costs the focus, and the old remove-and-add is there to compare, with an event log and reset.
- [`com/example/ui/layout/RearrangingControlsPlayground.cpp`](com/example/ui/layout/RearrangingControlsPlayground.cpp) — controls that rearrange their own parts by moving them: a dock rebuilt while a field holds the keyboard and a composition, tool bars reordered and put away, a diff view rebuilt at every edit, with an event log and reset.
- [`com/example/ui/layout/ResizeHandleDemo.cpp`](com/example/ui/layout/ResizeHandleDemo.cpp) — a divider on its own, moving one edge of a layout that already exists.

### performance

Avoid the copy, or the work, when it is not needed.

- [`com/example/ui/performance/ListVirtualizationDemo.cpp`](com/example/ui/performance/ListVirtualizationDemo.cpp) — show a million-row list without building a million widgets.

### localization

The module's built-in strings in another language, switched while the windows are open.

- [`com/example/ui/i18n/LanguageSwitchDemo.cpp`](com/example/ui/i18n/LanguageSwitchDemo.cpp) — the built-in captions, tooltips, menus and calendar in French, Telugu, Chinese, Japanese, Urdu, Arabic or Hebrew, switched live, with the keys a translation lacks visibly falling back to English.
- [`com/example/ui/i18n/RightToLeftDemo.cpp`](com/example/ui/i18n/RightToLeftDemo.cpp) — a whole interface laid out right to left and back while it is open.

### text

Render and measure multilingual text.

- [`com/example/ui/text/TextUnicodeDemo.cpp`](com/example/ui/text/TextUnicodeDemo.cpp) — render multilingual text correctly.
- [`com/example/ui/text/TabsDemo.cpp`](com/example/ui/text/TabsDemo.cpp) — a tab drawn as four of the text's own blanks, not as the missing-glyph box.
- [`com/example/ui/text/FontRegistrationPlayground.cpp`](com/example/ui/text/FontRegistrationPlayground.cpp) — (desktop) a font the application ships, read from fonts/ beside the program through a confined opener and registered with FontManager::registerFont(): labels asking for its family drawn in it, removed and falling back, registered again, and the refusals -- bytes that are no font, a font over the byte limit, a name a system font serves -- with an event log and reset.
- [`com/example/ui/text/CodeViewDemo.cpp`](com/example/ui/text/CodeViewDemo.cpp) — reading code and writing it, in every language CodeView colours, with blocks folded away behind their first line.
- [`com/example/ui/text/InputValidationDemo.cpp`](com/example/ui/text/InputValidationDemo.cpp) — text judged as it is typed: every validator, the input mask grammar, the three completion modes, and the same rules in a text area and a table's cell editor.
- [`com/example/ui/text/DiffViewDemo.cpp`](com/example/ui/text/DiffViewDemo.cpp) — two revisions compared side by side or unified, with change navigation and blocks folding on both sides at once.

### theming

Restyle the whole application, light and dark.

- [`com/example/ui/theming/DarkThemeDemo.cpp`](com/example/ui/theming/DarkThemeDemo.cpp) — modes, accents, and the tokens every control reads.
- [`com/example/ui/theming/StylePlayground.cpp`](com/example/ui/theming/StylePlayground.cpp) — style sheets on components: every pilot control in every state, the four scopes, pseudo-classes, variables, token redefinition, em units, logical paddings, high contrast and diagnostics.

### windows

Open, populate, and manage windows.

- [`com/example/ui/windows/HelloWindowDemo.cpp`](com/example/ui/windows/HelloWindowDemo.cpp) — open a window with a label in it.
- [`com/example/ui/windows/ShellWindowDemo.cpp`](com/example/ui/windows/ShellWindowDemo.cpp) — the application shell window, at the size it opens itself.
- [`com/example/ui/windows/MultiWindowDemo.cpp`](com/example/ui/windows/MultiWindowDemo.cpp) — manage several windows in one application.
- [`com/example/ui/windows/DesktopFeaturesDemo.cpp`](com/example/ui/windows/DesktopFeaturesDemo.cpp) — window control and placement, gestures and kinetic scrolling, and the standard dialogs.
- [`com/example/ui/windows/TrayAndWindowFlagsDemo.cpp`](com/example/ui/windows/TrayAndWindowFlagsDemo.cpp) — an icon in the notification area, and a window always on top, see-through or off the taskbar.
- [`com/example/ui/windows/SplashScreenDemo.cpp`](com/example/ui/windows/SplashScreenDemo.cpp) — a splash screen with a picture, a status line and progress, closed once the main window is up.
- [`com/example/ui/windows/DesktopGapsPlayground.cpp`](com/example/ui/windows/DesktopGapsPlayground.cpp) — animated images, visual effects, a live file tree, a shortcut recorder, undo history, taskbar progress, screen capture, desktop integration, and the window, screen, cursor, power, network, media, backdrop, share and taskbar-preview integration.

### charts

Charts: the plot engine, its axes, and the series that draw themselves.

- [`com/example/ui/charts/ChartDashboardDemo.cpp`](com/example/ui/charts/ChartDashboardDemo.cpp) — the panels a dashboard is made of: gauges, heat maps, candles, boxes and a treemap.
- [`com/example/ui/charts/ChartEngineDemo.cpp`](com/example/ui/charts/ChartEngineDemo.cpp) — one chart control, three kinds of axis, and series that draw themselves.
- [`com/example/ui/charts/ChartGalleryDemo.cpp`](com/example/ui/charts/ChartGalleryDemo.cpp) — the chart types most applications need, from one engine.

### diagrams

Diagrams: nodes joined by edges, laid out by hand or worked out from the edges.

- [`com/example/ui/diagrams/DiagramDemo.cpp`](com/example/ui/diagrams/DiagramDemo.cpp) — a flowchart, a dependency graph and a node-and-edge editor from one control.

### math

LaTeX math typeset natively through the shared shaper and the embedded OpenType MATH font.

- [`com/example/ui/math/MathViewDemo.cpp`](com/example/ui/math/MathViewDemo.cpp) — formulas, fractions, radicals, and the four error modes.
- [`com/example/ui/math/MathTextDemo.cpp`](com/example/ui/math/MathTextDemo.cpp) — exam questions: prose with formulas on one baseline.
- [`com/example/ui/math/MathPlayground.cpp`](com/example/ui/math/MathPlayground.cpp) — two panes: LaTeX source live against its native rendering.

### animation

One engine for every moving value: easing, properties, springs, keyframes, sequences, paths and a stress test, on one playground.

- [`com/example/ui/animation/AnimationDemo.cpp`](com/example/ui/animation/AnimationDemo.cpp) — an animation playground: easing, five properties at once, a tunable spring, keyframes, delayed sequences, circle and Bezier paths, and a crowd of up to a thousand runs; eight shapes, colours and sizes moved along eight independent motions; a duration slider with an exact field and presets; a timeline that previews the curve; play, pause, reset, end and a mid-run retarget; an inspector of measured fields and a lifecycle event log.
- [`com/example/ui/animation/TransformsDemo.cpp`](com/example/ui/animation/TransformsDemo.cpp) — render transforms: turn, scale and slide a card without moving the layout around it, still clickable where it is drawn, and animated on the Animator.

### undo

One history for every editable control: the shared undo framework, the Edit menu over the focused control, two controls on one stack, a document of the application's own, and a mark for saved.

- [`com/example/ui/undo/UndoDemo.cpp`](com/example/ui/undo/UndoDemo.cpp) — one Edit menu for every editable control: a text area, two fields sharing one history, a code view and a diagram each on their own stack; a counter that is the application's own document with a command of its own on an UndoGroup; a status line reading the focused stack; and a Mark saved that sets the clean point.

### svg

Static SVG parsed into a document, drawn as vectors by a view or rasterised into a bitmap.

- [`com/example/ui/svg/SvgDemo.cpp`](com/example/ui/svg/SvgDemo.cpp) — one SVG -- gradients with a transform, arcs, a clip path, a mask, a symbol used twice, text with a tspan, group opacity -- shown as vectors by SvgView under each scale mode beside the same document rasterised once into an ImageView.
- [`svg/playground/com/example/svgplayground/SvgPlayground.cpp`](svg/playground/com/example/svgplayground/SvgPlayground.cpp) — the SVG Playground, laid out as a Java package, every class a header and a source side by side in com/example/: eight samples -- a landscape, shapes, gradients, paths and arcs, text, clipping, masks and symbols -- in tabs and a gallery, each drawn as vectors by SvgView beside the same document rasterised at 1x to 8x on a checkered ground that shows transparency, sized by fit, fill, stretch or a 25-800% zoom with the two panes panning together; beside them the document's facts, its outline from SvgDocument::outline() with what the profile skipped, timings of parsing, rasterising and repainting, and its source; Open SVG reads a file of your own (or run it with one's path) and Export PNG writes the bitmap through ImageIO.

### modelview

Lists, tables and trees over models that say what changed: proxies that sort, filter, transpose and concatenate, tree columns, a ready-made item model, forms mapped to rows, painters and editors, carrying rows, item providers and undo.

- [`modelview/com/example/modelview/ModelViewPlayground.cpp`](modelview/com/example/modelview/ModelViewPlayground.cpp) — the Model/View Playground, laid out as a Java package, every class a header and a source side by side in com/example/: a list of names behind a SortFilterListModel with icons and tooltips from item providers, carried by the pointer or Primary+Alt and an arrow; the staff in a TableView with an IconCellPainter and a ChoiceCellEditor on the Team column, a bar and a tick for progress and on site, every cell typed into and rows carried; the company's teams and people in a TreeView behind a FilterTreeModel, carried as a drop validator allows; a StandardItemModel of files in a multi-column TreeView -- headings that sort and resize, values typed over in place, a current cell for the keyboard -- and as a table of its top-level rows; one record of the staff in a form through a DataWidgetMapper, written as each field is left or on Submit; one table through IdentityTableModel, TransposeTableModel and ConcatenateTableModel at once; every move and edit undone, and beside them every event the models fire.

### icons

Icons as a resource: named once, read through the application's opener, varied by theme, and shown by every control made from a command.

- [`com/example/ui/icons/IconDemo.cpp`](com/example/ui/icons/IconDemo.cpp) — SVG icons registered by name and read through an opener, commands carrying them into a toolbar, a menu and tab headers, a logo with art for the dark theme, monochrome icons following the theme, and the toolkit's close cross replaced everywhere by registering its built-in name.
- [`icons/playground/com/example/iconplayground/IconPlayground.cpp`](icons/playground/com/example/iconplayground/IconPlayground.cpp) — the Icon Playground: every registered icon and built-in glyph as a gallery drawn through Icon::named, filtered by name, at 12 to 64 pixels, in the light and dark themes; the selected icon on real buttons in every state; commands carrying their icons into a toolbar, a menu, buttons and tabs; theme variants and built-in glyphs replaced and restored everywhere at once; an inspector of what IconRegistry::describe() reports without loading anything; a missing and a malformed resource drawn as nothing and reported; a resource read only when first drawn; and an SVG file of your own registered under a temporary name, with everything taken back when the window closes.

### richtext

Styled text edited in place: runs and paragraphs, a formatting toolbar, one history, and Markdown out.

- [`com/example/ui/richtext/RichTextDemo.cpp`](com/example/ui/richtext/RichTextDemo.cpp) — a rich text editor with character and paragraph toolbars, the framework's Edit menu over its history, and the Markdown it would save shown beside it as it changes.
- [`com/example/ui/richtext/RichTextIconsDemo.cpp`](com/example/ui/richtext/RichTextIconsDemo.cpp) — the built-in rich text formatting glyphs, drawn from SVG in currentColor: a toolbar of commands carrying them drives an editor whose placeholder shows while it is empty, a gallery shows every glyph by its RichTextIcons name, the theme switch recolours them, and registering the bold glyph's name replaces it everywhere.
- [`com/example/ui/richtext/RichTextFieldDemo.cpp`](com/example/ui/richtext/RichTextFieldDemo.cpp) — a rich text field in a form: SrishtiRichTextEditor between a title field and a plain notes area, a few rows tall with its toolbar on a band and More for what does not fit, one Tab stop with Alt+F10 into the toolbar, its changes heard on the field, the preset, rows, read-only and toolbar switched live, and its content read back as plain text and as Markdown.
- [`richtext/editor/com/example/richtexteditor/RichTextEditorApp.cpp`](richtext/editor/com/example/richtexteditor/RichTextEditorApp.cpp) — the Rich Text Editor playground, laid out as a Java package, every class a header and a source side by side in com/example/: the framework's RichTextToolbar, FULL and wrapping, of font family and size, bold, italic, underline, strikethrough, inline code, superscript and subscript, text colour and highlight palettes, a link dialog, paragraph styles and alignment, each marking what a mixed selection holds, and tables -- a sample one to begin with, Tab between its cells, rows, columns and a header from the toolbar and the context menu; a View tab with statistics and the Markdown pane, which names every kind of formatting Markdown would lose and asks before an export drops it; the editor's own context menu, find and replace, word and paragraph selection, links that Primary+click follows, and a clipboard that keeps formatting both ways -- the native fragment within the application and HTML to and from a browser or word processor.

### pdf

The reusable ui::pdf::PdfEditor displays continuous or single pages, navigates bookmarks, searches and copies text, and edits PDFs with undo and save; inspection tabs expose the core PDF model.

- [`pdf/playground/com/example/pdfplayground/PdfPlayground.cpp`](pdf/playground/com/example/pdfplayground/PdfPlayground.cpp) — PDF Playground using ui::pdf::PdfEditor: continuous scrolling, page and bookmark navigation, zoom and fit modes, search, text selection and copy, native page appearance on Windows, optional diagnostic overlays, and structured editing with undo/redo, Open, Save and Save As; inspection tabs show extracted text, content operations, objects, annotations and document metadata.

## APIs demonstrated

`AbsoluteLayout`, `AccentPalette`, `Accordion`, `Affector`, `AnimatedImage`, `Animation`, `Animator`, `Application`, `AreaSeries`, `AudioMedia`, `AudioMediaProvider`, `AudioPlayer`, `AuthorizationRequest`, `Avatar`, `Axis`, `Badge`, `Banner`, `Bar3DSeries`, `BarSeries`, `BiometricAuthenticator`, `BiometricRequest`, `BiometricResult`, `Bitmap`, `BluetoothAdapter`, `BluetoothDevice`, `BluetoothPairedDevice`, `BluetoothScanResult`, `BluetoothScanner`, `BorderLayout`, `BoxPlotSeries`, `Breadcrumb`, `BrowserEngineState`, `BrowserView`, `Brush`, `Button`, `CalendarView`, `Camera`, `CameraRecorder`, `CameraView`, `CandlestickSeries`, `Canvas`, `Card`, `CategoryAxis`, `CharacterProperty`, `CharacterStyle`, `Chart`, `Chart3D`, `ChartAnnotation`, `ChartExport`, `CheckBox`, `Chip`, `ChoiceCellEditor`, `Class`, `CodeLanguage`, `CodePoint`, `CodeView`, `Color`, `ColorDialog`, `ColorDialogResult`, `Column`, `ColumnView`, `ComboBox`, `Command`, `CommandLinkButton`, `CompletableFuture`, `Completer`, `CompletionFilter`, `CompletionMode`, `Component`, `ConcatenateTableModel`, `ConfinedDirectory`, `Constraints`, `Container`, `ContextHelp`, `ContextMenu`, `CopyButton`, `CornerRadius`, `CustomCursor`, `DataWidgetMapper`, `Date`, `DateRangePicker`, `DateTimeAxis`, `DateTimePicker`, `DefaultListModel`, `DefaultTreeModel`, `DeviceAuthorization`, `DiagramArrangement`, `DiagramNode`, `DiagramView`, `Dial`, `Dialog`, `DialogAction`, `DialogResult`, `DiffMode`, `DiffModel`, `DiffView`, `DockLayout`, `DockPanel`, `DockWorkspace`, `DoubleValidator`, `DragSource`, `Drawer`, `Duration`, `Easing`, `EdgeStyle`, `Effect`, `EllipseItem`, `Emitter`, `EmptyState`, `Event`, `EventQueue`, `EventType`, `ExpansionPanel`, `File`, `FileDialog`, `FileDialogFilter`, `FileDialogMode`, `FileDialogRequest`, `FileDialogResult`, `FileSystemModel`, `Files`, `FillRule`, `FilterTreeModel`, `FindBar`, `Font`, `FontDialog`, `FontFormatException`, `FontManager`, `FontRegistration`, `FontRegistrationOptions`, `FormLayout`, `FormatLoss`, `FormatLossException`, `FunctionValidator`, `GattCharacteristic`, `GattClient`, `GattService`, `Gauge`, `GeoPoint`, `GestureEvent`, `GlobalShortcut`, `Gradient`, `GradientStop`, `GraphemeText`, `GraphicsItem`, `GraphicsItemGroup`, `GraphicsScene`, `GraphicsView`, `Grid`, `GroupBox`, `HeatMapSeries`, `HistogramSeries`, `HtmlView`, `Hyperlink`, `Icon`, `IconCellPainter`, `IconRegistration`, `IconRegistry`, `IdToken`, `IdentityTableModel`, `Image`, `ImageIO`, `ImageView`, `InputDialog`, `InputDialogResult`, `InputMask`, `Insets`, `IntegerValidator`, `Interpolators`, `KeyGesture`, `Label`, `LatexSupport`, `LatexValidationResult`, `LayoutDirection`, `LayoutParameters`, `LcdNumber`, `LegendPosition`, `LineItem`, `LineSeries`, `ListModel`, `ListModelEvent`, `ListResourceBundle`, `ListView`, `LoadedUi`, `Locale`, `LogView`, `LogarithmicAxis`, `LossPolicy`, `LottieComposition`, `LottieView`, `MapMarker`, `MapPolygon`, `MapPolyline`, `MapView`, `MarkdownDialect`, `MarkdownFormat`, `MarkdownView`, `MarkupLoader`, `MarkupRegistry`, `MaskMode`, `MathErrorMode`, `MathTextView`, `MathView`, `MdiArea`, `MdiSubWindow`, `MediaSession`, `Menu`, `MenuBar`, `MenuItem`, `MessageDialog`, `MessageDialogButton`, `MessageType`, `NavigationRail`, `NetworkStatus`, `NodeShape`, `NumericAxis`, `NumericField`, `OAuthClient`, `OAuthDiscovery`, `OpenRequest`, `Orientation`, `PageIndicator`, `PageSetup`, `Pagination`, `Paint`, `ParagraphStyle`, `ParticleShape`, `ParticleSystem`, `ParticleView`, `PasswordField`, `Path`, `PathBuilder`, `PathGeometry`, `PathItem`, `PdfAnnotation`, `PdfAnnotationType`, `PdfArray`, `PdfContentOperation`, `PdfContentOperationSequence`, `PdfDate`, `PdfDestination`, `PdfDictionary`, `PdfDocument`, `PdfDocumentInfo`, `PdfDocumentMetadata`, `PdfDocumentTextExtractor`, `PdfEditor`, `PdfForm`, `PdfFormField`, `PdfInteger`, `PdfLoadOptions`, `PdfMarkupAnnotation`, `PdfName`, `PdfObject`, `PdfObjectReference`, `PdfObjectType`, `PdfOutline`, `PdfOutlineItem`, `PdfOutlineWriter`, `PdfPage`, `PdfPageContentStream`, `PdfPages`, `PdfParseIssue`, `PdfParseOptions`, `PdfPassword`, `PdfPasswordException`, `PdfPosition`, `PdfPrinter`, `PdfReal`, `PdfRectangle`, `PdfRotation`, `PdfStream`, `PdfString`, `PdfTextExtractionOptions`, `PdfTextPage`, `Pen`, `Picture`, `PictureRecorder`, `PieChart`, `PointerButton`, `PointerEvent`, `PolarChart`, `Popover`, `PopoverPlacement`, `PrintJob`, `Printable`, `Printer`, `ProgressBar`, `ProgressDialog`, `Property`, `PropertyBinding`, `RadarChart`, `RadioButton`, `RadioGroup`, `RangeSlider`, `RatingControl`, `Rectangle`, `RectangleItem`, `RegexValidator`, `ResizeHandle`, `ResourceBundle`, `RichTextBlock`, `RichTextCursor`, `RichTextDocument`, `RichTextEditor`, `RichTextIcons`, `RichTextRun`, `RichTextToolbar`, `RichTextToolbarPreset`, `Row`, `Scatter3DSeries`, `ScatterSeries`, `ScreenCapture`, `ScrollBarPolicy`, `ScrollView`, `SearchField`, `SegmentedControl`, `SelectionScope`, `SelectionStyle`, `Separator`, `SerialPort`, `SerialPortConfig`, `SerialPortInfo`, `SerialReadStatus`, `Series`, `ShareRequest`, `ShortcutField`, `SimpleDateFormat`, `Size`, `SkeletonLoader`, `Slider`, `SortFilterListModel`, `Sparkline`, `Spinner`, `SplashScreen`, `SplitButton`, `SplitLayout`, `SplitView`, `SrishtiRichTextEditor`, `SrishtiWindow`, `Stack`, `StandardIcon`, `StandardItem`, `StandardItemModel`, `StateMachine`, `StatusBar`, `StringListModel`, `Stroke`, `StyleDiagnostic`, `StyleSheet`, `StyleSheetException`, `Surface3DSeries`, `SvgCanvas`, `SvgDocument`, `SvgElement`, `SvgRenderer`, `SvgView`, `SwipeView`, `Switch`, `SystemEvent`, `SystemTray`, `Tab`, `TabView`, `TableCellEditor`, `TableCellKind`, `TableCellPainter`, `TableColumn`, `TableModel`, `TableModelEvent`, `TableStatus`, `TableView`, `TaskbarButton`, `TaskbarProgress`, `TextArea`, `TextBaseline`, `TextField`, `TextItem`, `TextLayout`, `Theme`, `ThemeColorToken`, `ThemeManager`, `ThemeMetricToken`, `ThemeMode`, `Thread`, `TileKey`, `TileSource`, `Timeline`, `Toast`, `ToggleButton`, `TokenResponse`, `ToolBar`, `ToolBarArea`, `Tooltip`, `Transform`, `TransposeTableModel`, `TrayIcon`, `TreeColumn`, `TreeModel`, `TreeModelEvent`, `TreeView`, `Treemap`, `Typeface`, `UiStrings`, `UndoCommand`, `UndoGroup`, `UndoStack`, `UndoView`, `ValidationState`, `ValueEvent`, `VideoFrame`, `VideoIO`, `VideoMedia`, `VideoMediaProvider`, `VideoReader`, `VideoSource`, `VideoView`, `VideoWriterBuilder`, `ViewportNavigator`, `VirtualKeyboard`, `WakeLock`, `WebPageReply`, `WebPageRequest`, `WebView`, `Window`, `WindowBackdrop`, `WindowKind`, `Wizard`, `WizardPage`, `WordBreaker`, `WrapLayout`

## Dependencies

These examples also use: [`collection`](../collection/), [`compute`](../compute/), [`concurrent`](../concurrent/), [`image`](../image/), [`io`](../io/), [`lang`](../lang/), [`pdf`](../pdf/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/ui/controls/BrowserViewDemo.cpp` — needs a reachable server.
- `com/example/ui/controls/BrowserViewFormDemo.cpp` — needs a reachable server.
- `com/example/ui/controls/BrowserViewPlayground.cpp` — needs a reachable server.
- `com/example/ui/controls/Round9Playground.cpp` — needs a reachable server.

## Notes

Desktop only (Windows, macOS, Linux), and each example opens a window, so the group is excluded from the smoke run.

An SDK installed without the Desktop UI feature does not ship these.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target UiHelloWindowDemo
open ../build/ui/UiHelloWindowDemo.app          # macOS
../build/ui/UiHelloWindowDemo                   # Linux
```

On a multi-config generator (Visual Studio, Xcode) the bundle lands in a per-config directory instead — `../build/ui/UiHelloWindowDemo.app` becomes `../build/ui/Release/UiHelloWindowDemo.app` under Xcode, and `../build/ui/Release/UiHelloWindowDemo.exe` under Visual Studio. The build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/ui/windows/HelloWindowDemo.cpp -o UiHelloWindowDemo && ./UiHelloWindowDemo
```
