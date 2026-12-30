# uimarkup examples

## Module purpose

Declarative UI markup registry and attribute binding

## Required installation feature

Install the SDK with the `ui` feature selected; these examples are then staged under `<version>/examples/uimarkup/`.

## Primary namespace

`com::srishticpp::ui::markup`

## Start here

[`com/example/uimarkup/registry/MarkupRegistryDemo.cpp`](com/example/uimarkup/registry/MarkupRegistryDemo.cpp) — look up a framework tag, register an application tag and apply attributes to each.

## Examples by capability

### registry

Use built-in tags directly and register application components. Attributes are converted before any setter runs.

- [`com/example/uimarkup/registry/MarkupRegistryDemo.cpp`](com/example/uimarkup/registry/MarkupRegistryDemo.cpp) — look up a framework tag, register an application tag and apply attributes to each.

### hello

Getting Started with Declarative UI: a window loaded from a document beside the program, with its controller.

- [`com/example/uimarkup/hello/HelloMarkup.cpp`](com/example/uimarkup/hello/HelloMarkup.cpp) — load a greeting window from ui/main.xml through a confined opener and answer its button. _(needs a person at the machine)_

### loader

Load a window from markup with its controller: handlers, injections, the initializer, and show().

- [`com/example/uimarkup/loader/MarkupPlayground.cpp`](com/example/uimarkup/loader/MarkupPlayground.cpp) — load a SrishtiWindow from markup and press its buttons into the controller's event log. _(needs a person at the machine)_

### bindings

Bind component properties to controller properties from markup: one-way and two-way, binding converters, a path through a model, and a read-only source.

- [`com/example/uimarkup/bindings/BindingsPlayground.cpp`](com/example/uimarkup/bindings/BindingsPlayground.cpp) — bind a field, a slider, check boxes and labels to a controller's properties and watch them follow. _(needs a person at the machine)_

### login

A complete application: a login window in markup with a C++ controller. Shows two-way model binding, declarative validation (validators declared in the document, judged as typed and at commit) with error display, a busy state, Enter and Escape handling, localization through %key strings in three languages (Arabic mirrors the window), resources read only through the load's opener, a style sheet for light and dark, and event handling.

- [`com/example/uimarkup/login/LoginApp.cpp`](com/example/uimarkup/login/LoginApp.cpp) — sign in through a validated, localized form whose controller asks a fake authenticator and shows a busy state. _(needs a person at the machine)_

### customers

A complete application: customer management in markup with a C++ controller and model. Shows model binding (a TableView over the application's own table model), cell templates bound to each row's record, a search through a SortFilterTableModel proxy, navigation between a list page and a detail page, a detail form bound two ways and validated, adding, editing and deleting as UndoStack steps, commands shared by a menu bar, a tool bar and buttons, styling, localization in three languages, and a right-to-left layout.

- [`com/example/uimarkup/customers/CustomersApp.cpp`](com/example/uimarkup/customers/CustomersApp.cpp) — browse, search, add, edit and delete customers, with undo, in a table of cell templates and a validated form. _(needs a person at the machine)_

### validator

Build an application's own offline markup validator over its components and controllers, with the SDK's command line, protocol and confinement.

- [`com/example/uimarkup/validator/MeterValidator.cpp`](com/example/uimarkup/validator/MeterValidator.cpp) — validate a view with an application control and controller completely, as srishti-markup cannot.

### mobile

Tasks, a complete mobile application in markup with a C++ controller, which runs unchanged on a desktop, iOS and Android. It shows model binding (a list model, two-way fields bound to a draft), item templates (each task's row), validation (the title and notes checked as they are typed, Save enabled only while they pass), navigation (a page pushed over a bottom bar, popped by Back and by Android's Back), localization (%key and UiStrings, English and Arabic, which turns the layout right to left), resource management (includes, a style sheet and translations read only through the load's opener, compiled in), styling (one style sheet of theme tokens for light and dark) and event handling (handlers, the window's insets and resize, its close request).

- [`com/example/uimarkup/mobile/TasksMobile.cpp`](com/example/uimarkup/mobile/TasksMobile.cpp) — a task list, its detail page and settings, written in markup over a controller, for a phone and a desktop. _(needs a person at the machine)_

### dashboard

A store dashboard in markup over a C++ controller. It shows model binding (four key figures -- a sparkline, a counter, a gauge and a progress bar -- bound to the controller, the filters bound both ways), item and cell templates (the orders table's status column), styling (one style sheet of theme tokens for light, dark and high contrast), event handling (recording a sale, choosing an order, the filters redrawing every figure) and localization (%key captions and translated choices in English and French). The two charts are bound the same way: the revenue chart's days, bars and target line on the axis and series in its slots, and the category pie's names and shares. The charts and the orders share the window by weight (`SplitLayout`), so a growing table scrolls rather than taking the charts' room; a recorded sale is one inserted row, so the chosen order stays chosen; and the window has a least size at which everything still fits in either language. The document, style sheet and translations are files beside the program, read only through one opener confined to their directory.

- [`com/example/uimarkup/dashboard/StoreDashboard.cpp`](com/example/uimarkup/dashboard/StoreDashboard.cpp) — filters, key figures, revenue and category charts and an orders table, all following one model. _(needs a person at the machine)_

## APIs demonstrated

`AbstractTableModel`, `AttributeApplier`, `Command`, `ConfinedDirectory`, `LoadedUi`, `MarkupBindings`, `MarkupException`, `MarkupLoadOptions`, `MarkupLoader`, `MarkupNamespaces`, `MarkupRegistry`, `MarkupTool`, `ResourceBundle`, `SortFilterTableModel`, `TableView`, `ThemeManager`, `UiAttribute`, `UiComponentType`, `UiStrings`, `UiTagType`, `UndoStack`

## Dependencies

These examples also use: [`ui`](../ui/), [`testingui`](../testingui/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/uimarkup/hello/HelloMarkup.cpp` — waits for a person at the machine.
- `com/example/uimarkup/loader/MarkupPlayground.cpp` — waits for a person at the machine.
- `com/example/uimarkup/bindings/BindingsPlayground.cpp` — waits for a person at the machine.
- `com/example/uimarkup/login/LoginApp.cpp` — waits for a person at the machine.
- `com/example/uimarkup/customers/CustomersApp.cpp` — waits for a person at the machine.
- `com/example/uimarkup/mobile/TasksMobile.cpp` — waits for a person at the machine.
- `com/example/uimarkup/dashboard/StoreDashboard.cpp` — waits for a person at the machine.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target UiMarkupRegistryDemo
../build/uimarkup/UiMarkupRegistryDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/uimarkup/UiMarkupRegistryDemo` becomes `../build/uimarkup/Release/UiMarkupRegistryDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/uimarkup/registry/Rating.reflect.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/uimarkup/registry com/example/uimarkup/registry/MarkupRegistryDemo.cpp com/example/uimarkup/registry/Rating.reflect.cpp -o UiMarkupRegistryDemo && ./UiMarkupRegistryDemo
```
