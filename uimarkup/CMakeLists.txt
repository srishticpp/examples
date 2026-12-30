# Copies an example's resource directory beside its program as <name>/, again whenever a file in it changes. A
# POST_BUILD copy ran only when the program was linked again, so an edited document or strings file never reached the
# copy the program reads until some source changed too.
function(srishti_uimarkup_resources target source name)
  file(GLOB_RECURSE files CONFIGURE_DEPENDS "${source}/*")
  set(stamp "${CMAKE_CURRENT_BINARY_DIR}/${target}-${name}.stamp")
  add_custom_command(OUTPUT "${stamp}"
                     COMMAND ${CMAKE_COMMAND} -E copy_directory "${source}" "$<TARGET_FILE_DIR:${target}>/${name}"
                     COMMAND ${CMAKE_COMMAND} -E touch "${stamp}"
                     DEPENDS ${files}
                     VERBATIM)
  add_custom_target(${target}-${name}-resources DEPENDS "${stamp}")
  add_dependencies(${target} ${target}-${name}-resources)
endfunction()

# com::srishticpp::ui::markup -- the metadata layer declarative markup builds on: the component registry, the
# attribute converters and the applier. It runs on the headless backend, so it opens no window.
# Each application component's SR_CLASS is in its .reflect.cpp, one of the program's sources; srishti_reflection()
# makes it register when the program loads, before the registry reads it.
srishti_example(UiMarkupRegistryDemo com/example/uimarkup/registry/MarkupRegistryDemo.cpp
                com/example/uimarkup/registry/Rating.reflect.cpp)
srishti_reflection(UiMarkupRegistryDemo)

# Getting Started with Declarative UI, as its guide page shows it: a window loaded from ui/main.xml beside the
# program through a confined opener. The page includes these sources, and its document is held equal to ui/main.xml.
srishti_ui_example(UiMarkupHello com/example/uimarkup/hello/HelloMarkup.cpp
                   com/example/uimarkup/hello/GreeterController.cpp
                   com/example/uimarkup/hello/GreeterController.reflect.cpp)
srishti_reflection(UiMarkupHello)
srishti_uimarkup_resources(UiMarkupHello "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/hello/ui" ui)

# A window loaded from markup, with its controller, handlers and injections: the loader's playground.
srishti_ui_example(UiMarkupPlayground com/example/uimarkup/loader/MarkupPlayground.cpp
                   com/example/uimarkup/loader/PlaygroundWindow.cpp
                   com/example/uimarkup/loader/PlaygroundController.cpp
                   com/example/uimarkup/loader/PlaygroundController.reflect.cpp)
srishti_reflection(UiMarkupPlayground)

# Bindings declared in markup: one-way and two-way, converters, a path through a model, and a read-only source.
srishti_ui_example(UiMarkupBindings com/example/uimarkup/bindings/BindingsPlayground.cpp
                   com/example/uimarkup/bindings/BindingsWindow.cpp
                   com/example/uimarkup/bindings/BindingsController.cpp com/example/uimarkup/bindings/Customer.cpp
                   com/example/uimarkup/bindings/BindingsController.reflect.cpp
                   com/example/uimarkup/bindings/Customer.reflect.cpp)
srishti_reflection(UiMarkupBindings)

# P9's login window: a credentials form in markup -- declared validators, two-way bindings, a busy state, Enter and
# Escape, a style sheet for light and dark, and English, Spanish and Arabic strings -- with its logic in a C++
# controller over a fake authenticator. ui/ is copied beside the program as login/, the one directory its opener reads.
srishti_ui_example(UiMarkupLogin com/example/uimarkup/login/LoginApp.cpp
                   com/example/uimarkup/login/LoginWindow.cpp
                   com/example/uimarkup/login/LoginController.cpp
                   com/example/uimarkup/login/FakeAuthenticator.cpp
                   com/example/uimarkup/login/LoginController.reflect.cpp)
srishti_reflection(UiMarkupLogin)
srishti_uimarkup_resources(UiMarkupLogin "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/login/ui" login)

# P9's customer management: a table of customers whose cells are templates over each row's record, a search through
# a sort-and-filter proxy, a detail form bound two ways and validated, adding, editing and deleting as undoable steps,
# commands on a menu bar and a tool bar, and the same three languages. ui/ is copied beside the program as customers/.
srishti_ui_example(UiMarkupCustomers com/example/uimarkup/customers/CustomersApp.cpp
                   com/example/uimarkup/customers/CustomersWindow.cpp
                   com/example/uimarkup/customers/CustomersController.cpp
                   com/example/uimarkup/customers/CustomerDirectory.cpp
                   com/example/uimarkup/customers/CustomerChange.cpp
                   com/example/uimarkup/customers/Customer.cpp
                   com/example/uimarkup/customers/CustomersController.reflect.cpp
                   com/example/uimarkup/customers/Customer.reflect.cpp)
srishti_reflection(UiMarkupCustomers)
srishti_uimarkup_resources(UiMarkupCustomers "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/customers/ui" customers)
# A complete mobile application in markup, Tasks: a navigation stack under a bottom bar, a list drawn by an item
# template, a detail page with two-way bindings and validation, English and Arabic (right to left), one style sheet for
# light and dark, and the safe area and the soft keyboard. Its documents, style sheet and translations are compiled in
# (MobileResources.cmake) and read only through the load's opener, so the same program runs on a desktop and, through
# examples/platform/{android,ios}/uimarkup-tasks, on a phone.
include("${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/mobile/MobileResources.cmake")
set(SRISHTI_UIMARKUP_TASKS_SOURCES
    com/example/uimarkup/mobile/MobileResources.cpp
    com/example/uimarkup/mobile/Task.cpp
    com/example/uimarkup/mobile/Task.reflect.cpp
    com/example/uimarkup/mobile/TasksApp.cpp
    com/example/uimarkup/mobile/TasksController.cpp
    com/example/uimarkup/mobile/TasksController.reflect.cpp)
srishti_ui_example(UiMarkupTasksMobile com/example/uimarkup/mobile/TasksMobile.cpp ${SRISHTI_UIMARKUP_TASKS_SOURCES})
srishti_mobile_resources(UiMarkupTasksMobile)
srishti_reflection(UiMarkupTasksMobile)
# The store dashboard, P9's dashboard example: filters, four key figures bound to the controller, two charts the
# controller draws from the same model, and an orders table with a cell template, in English or French, light or dark.
# Its document, style sheet and translations are files copied beside the program as dashboard/, read only through one
# opener confined to that directory.
set(SRISHTI_UIMARKUP_DASHBOARD_SOURCES
    com/example/uimarkup/dashboard/DashboardController.cpp
    com/example/uimarkup/dashboard/DashboardController.reflect.cpp
    com/example/uimarkup/dashboard/DashboardWindow.cpp
    com/example/uimarkup/dashboard/SalesFigures.cpp)
srishti_ui_example(UiMarkupStoreDashboard com/example/uimarkup/dashboard/StoreDashboard.cpp
                   ${SRISHTI_UIMARKUP_DASHBOARD_SOURCES})
srishti_reflection(UiMarkupStoreDashboard)
# Copied on every build, not only when the program links: an edit to a document or the style sheet changes no object
# file, and a copy made after linking alone left the program and the tests reading the files from before the edit.
add_custom_target(UiMarkupStoreDashboardFiles ALL
                  COMMAND ${CMAKE_COMMAND} -E copy_directory
                          "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/dashboard/resources"
                          "$<TARGET_FILE_DIR:UiMarkupStoreDashboard>/dashboard"
                  VERBATIM)
add_dependencies(UiMarkupStoreDashboard UiMarkupStoreDashboardFiles)

# An application's own markup validator: srishti-markup's command line (MarkupTool) over the application's
# registrations, from public API alone. It checks views/meter.xml -- an application tag and controller -- completely,
# which the SDK's srishti-markup cannot; the views are copied beside the program, which validates them when run bare.
srishti_example(UiMarkupMeterValidator com/example/uimarkup/validator/MeterValidator.cpp
                com/example/uimarkup/validator/MeterController.cpp
                com/example/uimarkup/validator/LevelMeter.reflect.cpp
                com/example/uimarkup/validator/MeterController.reflect.cpp)
srishti_reflection(UiMarkupMeterValidator)
srishti_uimarkup_resources(UiMarkupMeterValidator "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/validator/views"
                           views)

# The two playgrounds' layouts, held by a test: each opens on the headless backend and must show its whole view at the
# size it opens at and at its minimum, and the bindings playground's controls must hold still while its log fills.
# Markup has no scroll view yet, so a layout that runs past its window hides what it shows. The test keeps the
# framework's layout (test/src/test_*.cpp) and opens the views the programs open, through their *Window classes.
if(BUILD_TESTING AND NOT (ANDROID OR CMAKE_SYSTEM_NAME STREQUAL "Android" OR CMAKE_SYSTEM_NAME STREQUAL "iOS"))
  srishti_example(runsrishticppuimarkupExamplesTests test/src/test_UiMarkupPlaygrounds.cpp
                  com/example/uimarkup/loader/PlaygroundWindow.cpp
                  com/example/uimarkup/loader/PlaygroundController.cpp
                  com/example/uimarkup/loader/PlaygroundController.reflect.cpp
                  com/example/uimarkup/bindings/BindingsWindow.cpp
                  com/example/uimarkup/bindings/BindingsController.cpp com/example/uimarkup/bindings/Customer.cpp
                  com/example/uimarkup/bindings/BindingsController.reflect.cpp
                  com/example/uimarkup/bindings/Customer.reflect.cpp
                  test/src/test_DeclarativePlayground.cpp
                  test/src/test_DeclarativePlaygroundLayouts.cpp
                  test/src/test_DeclarativePlaygroundDates.cpp
                  test/src/test_DeclarativePlaygroundContainers.cpp
                  test/src/test_DeclarativePlaygroundFeedback.cpp
                  test/src/test_DeclarativePlaygroundNavigation.cpp
                  test/src/test_DeclarativePlaygroundWindows.cpp
                  test/src/test_DeclarativePlaygroundMenus.cpp
                  test/src/test_DeclarativePlaygroundLists.cpp
                  test/src/test_DeclarativePlaygroundData.cpp
                  test/src/test_DeclarativePlaygroundDocuments.cpp
                  test/src/test_DeclarativePlaygroundMedia.cpp
                  test/src/test_DeclarativePlaygroundCharts.cpp
                  test/src/test_DeclarativePlaygroundAxes.cpp
                  test/src/test_DeclarativePlaygroundSlots.cpp
                  test/src/test_DeclarativePlaygroundRichText.cpp
                  test/src/test_UiMarkupTasksMobile.cpp
                  test/src/test_UiMarkupStoreDashboard.cpp
                  test/src/test_UiMarkupStoreDashboardLayout.cpp
                  ${SRISHTI_UIMARKUP_TASKS_SOURCES}
                  ${SRISHTI_UIMARKUP_DASHBOARD_SOURCES}
                  com/example/uimarkup/login/LoginWindow.cpp
                  com/example/uimarkup/login/LoginController.cpp
                  com/example/uimarkup/login/FakeAuthenticator.cpp
                  com/example/uimarkup/login/LoginController.reflect.cpp
                  test/src/test_LoginExample.cpp
                  com/example/uimarkup/customers/CustomersWindow.cpp
                  com/example/uimarkup/customers/CustomersController.cpp
                  com/example/uimarkup/customers/CustomerDirectory.cpp
                  com/example/uimarkup/customers/CustomerChange.cpp
                  com/example/uimarkup/customers/Customer.cpp
                  com/example/uimarkup/customers/CustomersController.reflect.cpp
                  com/example/uimarkup/customers/Customer.reflect.cpp
                  test/src/test_CustomersExample.cpp)
  srishti_mobile_resources(runsrishticppuimarkupExamplesTests)
  # The dashboard's files beside the runner, where DashboardWindow::resources() looks for them: on every build.
  add_custom_target(runsrishticppuimarkupExamplesTestsFiles ALL
                    COMMAND ${CMAKE_COMMAND} -E copy_directory
                            "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/dashboard/resources"
                            "$<TARGET_FILE_DIR:runsrishticppuimarkupExamplesTests>/dashboard"
                    VERBATIM)
  add_dependencies(runsrishticppuimarkupExamplesTests runsrishticppuimarkupExamplesTestsFiles)
  # The login and customers windows read login/ and customers/ beside the running program. Beside each application's
  # own program they are copied for it; on macOS that is inside its .app bundle, where this runner never looks, so the
  # runner has copies of its own there (every Login and Customers test failed to open its directory). Elsewhere the
  # applications and the runner share one directory, and a second copy into it would race the first in a parallel
  # build, so the runner waits for the applications' copies instead.
  if(APPLE)
    srishti_uimarkup_resources(runsrishticppuimarkupExamplesTests
                               "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/login/ui" login)
    srishti_uimarkup_resources(runsrishticppuimarkupExamplesTests
                               "${CMAKE_CURRENT_SOURCE_DIR}/com/example/uimarkup/customers/ui" customers)
  else()
    add_dependencies(runsrishticppuimarkupExamplesTests UiMarkupLogin-login-resources
                     UiMarkupCustomers-customers-resources)
  endif()
  # The declarative playground lives with the ui examples, under examples/ui/com/example/ui/declarative; its page and
  # controller are compiled here so this runner holds its layout and behaviour too.
  target_sources(runsrishticppuimarkupExamplesTests PRIVATE
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ButtonFamilyPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ButtonFamilyController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ButtonFamilyController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/LayoutsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/LayoutsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/LayoutsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/PlaygroundBench.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/PlaygroundBench.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DatesPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DatesController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DatesController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ContainersPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ContainersController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ContainersController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/FeedbackPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/FeedbackController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/FeedbackController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/NavigationPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/NavigationController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/NavigationController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/WindowsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/WindowsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/WindowsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DialogsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DialogsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MenusPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MenusController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MenusController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/Contact.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/Contact.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ListsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ListsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ListsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DataPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DataController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DataController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DocumentsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DocumentsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/DocumentsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MediaPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MediaController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/MediaController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartAxesPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartAxesController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/ChartAxesController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/SlotsPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/SlotsController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/SlotsController.reflect.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/RichTextPage.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/RichTextController.cpp"
                 "${CMAKE_CURRENT_SOURCE_DIR}/../ui/com/example/ui/declarative/RichTextController.reflect.cpp")
  target_include_directories(runsrishticppuimarkupExamplesTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../ui")
  srishti_reflection(runsrishticppuimarkupExamplesTests)
  # The login and customer examples read their documents, style sheets and strings from beside the program, as the
  # programs do, so the tests load exactly the files that ship.
  # The runner is built beside the two programs, so their copies are its own: it waits for them rather than copying
  # into the same directories itself, which two copies running at once could not both do.
  add_dependencies(runsrishticppuimarkupExamplesTests UiMarkupLogin-login-resources
                   UiMarkupCustomers-customers-resources)
  add_test(NAME runsrishticppuimarkupExamplesTests COMMAND runsrishticppuimarkupExamplesTests)
endif()
