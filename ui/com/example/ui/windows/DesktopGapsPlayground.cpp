// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: one window to try by hand what the desktop-gaps work added.
//
//   Animated images -- an APNG decoded from bytes, an animation built from frames, and any GIF, APNG or animated
//                      WebP opened from disk, played in an ImageView that can pause
//   Effects         -- drop shadow, blur and opacity on cards whose spinners keep repainting part of them, and the
//                      same cards through the print preview (effects drawn) and saved as a PDF (effects dropped)
//   Files           -- a FileSystemModel tree of a scratch folder, read lazily and kept live as files come and go
//   Shortcut        -- a ShortcutField that records a chord, the space bar included
//   Undo history    -- an UndoView listing an undo stack as it changes
//   Taskbar         -- progress in each state, a running bar, and a badge on the window's task bar button
//   Capture         -- Window::snapshot of this window, and ScreenCapture of the whole screen
//   Integration     -- one instance with later launches handed over, attention requests, a wake lock, the idle
//                      time, sleep and lock events, a global shortcut, recent documents, a Dock menu, and a drag
//                      that carries a picture
//   More desktop    -- the unsaved mark and the represented file, the screen the window is on, launch at login,
//                      a file type and a link scheme, a custom cursor, the power source and the network, the media
//                      keys, the window's backdrop, the share sheet, and buttons under the taskbar preview
//   Fit and truncation -- labels of every width ending in an ellipsis, left to right and right to left; wide, tall
//                      and small pictures fitted whole into boxes; and a Letter page in the print preview
//
// The status bar says what each step did. The Linux tray menu is in UiTrayAndWindowFlagsDemo.
#include "com/example/ui/windows/Box.hpp"
#include "com/example/ui/windows/CountStep.hpp"
#include "com/example/ui/windows/DragChip.hpp"
#include "com/example/ui/windows/Plate.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/util/Base64.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::print;
using namespace com::srishticpp::ui::undo;
using com::srishticpp::io::File;
using com::srishticpp::time::Duration;
using com::srishticpp::util::Base64;

namespace com::example::ui::windows {

class DesktopGapsPlayground {
public:
   static void main(const Array<String>& args) {
      // One playground per reader: launching it again hands the new command line to this one, which shows it in
      // the status bar, and the second launch exits at once.
      Application::setSingleInstanceKey("com.srishticpp.examples.desktop-gaps-playground"_s);
      // The recent-documents list is kept for the application, under its own identifier.
      Application::setId("com.srishticpp.examples.desktopgaps"_s);
      Application::run(args, Function<void()>([]() {
            SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Desktop gaps playground"_s);
            SafePointer<TabView>       tabs  = SafePointer<TabView>::create();

            shell->setSubtitle("Animated images, effects, live files, shortcuts, undo history, taskbar, capture"_s);
            tabs->addTab(Tab("animated"_s, "Animated images"_s, inset(animatedTab(shell))));
            tabs->addTab(Tab("effects"_s, "Effects"_s, inset(effectsTab(shell))));
            tabs->addTab(Tab("files"_s, "Files"_s, inset(filesTab(shell))));
            tabs->addTab(Tab("shortcut"_s, "Shortcut"_s, inset(shortcutTab(shell))));
            tabs->addTab(Tab("undo"_s, "Undo history"_s, inset(undoTab(shell))));
            tabs->addTab(Tab("taskbar"_s, "Taskbar"_s, inset(taskbarTab(shell))));
            tabs->addTab(Tab("capture"_s, "Capture"_s, inset(captureTab(shell))));
            tabs->addTab(Tab("integration"_s, "Integration"_s, inset(integrationTab(shell))));
            tabs->addTab(Tab("more"_s, "More desktop"_s, inset(moreDesktopTab(shell))));
            tabs->addTab(Tab("fit"_s, "Fit and truncation"_s, inset(fitTab(shell))));
            shell->setContent(tabs);
            WeakPointer<SrishtiWindow> handed = shell;

            Application::setOpenRequestHandler(Function<void(OpenRequest)>([handed](OpenRequest request) {
               SafePointer<SrishtiWindow> window = handed.lock();

               if (window) {
                  window->setStatusText(String::format("open request ({}): {} file(s), {} link(s): {}"_s,
                                                       request.isFromAnotherInstance() ? "another launch"_s :
                                                       "the desktop"_s, request.files().length(),
                                                       request.uris().length(), request.toString()));
                  window->window().activate();
               }
            }));
            shell->setStatusText("Each button says here what it did"_s);
            shell->setCentredBounds(980.0_sd, 680.0_sd);
            shell->open();
         }));
      if (Application::forwardedToRunningInstance()) {
         System::out.println("The playground is already running: this launch was handed to it."_s);
      }
   }

private:
   // ---- Animated images -------------------------------------------------------------------------------

   static SafePointer<Component> animatedTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body   = page();
      SafePointer<ImageView>  view   = SafePointer<ImageView>::create();
      SafePointer<WrapLayout> row    = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      WeakPointer<ImageView>  weak   = view;
      AnimatedImage           sample = AnimatedImage::decode(Base64::decode(sampleApng()));

      view->setScaleMode(ImageView::ScaleMode::FIT);
      view->setAnimatedImage(sample);
      row->addChild(button(shell, "Decoded APNG (3 frames)"_s, [weak]() mutable {
            return(show(weak, AnimatedImage::decode(Base64::decode(sampleApng())), "the APNG, decoded from bytes"_s));
         }));
      row->addChild(button(shell, "Built from frames (12)"_s, [weak]() mutable {
            return(show(weak, generated(), "twelve frames built in code, 80 ms each"_s));
         }));
      row->addChild(button(shell, "Open GIF, APNG or WebP..."_s, [shell, weak]() mutable {
            openAnimation(shell, weak);
            return("choose a file"_s);
         }));
      row->addChild(button(shell, "Play / pause"_s, [weak]() mutable {
            SafePointer<ImageView> held = weak.lock();

            if (!held) {
               return(String::EMPTY);
            }
            held->setPlaying(!held->isPlaying());
            return(String::format("playing: {}, on frame {}"_s, held->isPlaying(), held->currentFrame()));
         }));

      body->addChild(heading("Animated images"_s));
      body->addChild(note("The view plays each frame for its own delay and loops as the file says. Try a large or "
                          "malformed file too: it is refused with a message in the status bar, not a crash."_s));
      body->addChild(row);
      body->addChild(framed(view, 360.0_sd, 280.0_sd));
      return(body);
   }

   static String show(WeakPointer<ImageView> weak, AnimatedImage animation, const String& what) {
      SafePointer<ImageView> held = weak.lock();

      if (held) {
         held->setAnimatedImage(animation);
         held->setPlaying(true);
      }
      return(String::format("{}: {} frames"_s, what, animation.frameCount()));
   }

   /** @brief Twelve frames of a bar sweeping across a square, built pixel by pixel. */
   static AnimatedImage generated() {
      const sint             side = 64_si;
      DynamicArray<Image>    frames(12_si);
      DynamicArray<Duration> delays(12_si);

      for (sint frame = 0_si; frame < 12_si; ++frame) {
         Array<subyte> rgba = Array<subyte>::filled(side * side * 4_si, 0_sub);
         const sint    left = frame * (side - 12_si) / 11_si;

         for (sint y = 0_si; y < side; ++y) {
            for (sint x = 0_si; x < side; ++x) {
               const sint  at    = (y * side + x) * 4_si;
               const sbool inBar = x >= left && x < left + 12_si;

               rgba[at]        = static_cast<subyte>(inBar ? 30_si : 225_si);
               rgba[at + 1_si] = static_cast<subyte>(inBar ? 110_si : 230_si);
               rgba[at + 2_si] = static_cast<subyte>(inBar ? 240_si : 240_si);
               rgba[at + 3_si] = 255_sub;
            }
         }
         frames.add(Image(Bitmap(side, side, Bitmap::PixelFormat::RGBA8, rgba)));
         delays.add(Duration::ofMillis(80_sl));
      }
      return(AnimatedImage::of(frames.releaseAsArray(), delays.releaseAsArray(), 0_si));
   }

   static void openAnimation(SafePointer<SrishtiWindow> shell, WeakPointer<ImageView> weak) {
      const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Open an animation"_s, File(null), String::EMPTY);

      CompletableFuture<FileDialogResult> chosen = FileDialog::show(shell->window(), request);

      onWorker(shell, Function<Function<void()>()>([shell, weak, chosen]() mutable {
            const FileDialogResult result = chosen.get();

            if (!result.isAccepted() || result.files().length() == 0_si) {
               return(Function<void()>([shell]() mutable {
                  shell->setStatusText("no file chosen"_s);
               }));
            }
            const File file = result.files()[0_si];
            String said;
            AnimatedImage animation(null);

            try {
               animation = AnimatedImage::load(file); // decoded here, off the UI thread
               said      = String::format("{}: {} frames, {}"_s, file.getName(), animation.frameCount(),
                                          animation.frameCount() > 1_si ? "animated"_s : "a still"_s);
            } catch (const Throwable& refused) {
               said = String::format("{} refused: {}"_s, file.getName(), refused.getMessage());
            }
            return(Function<void()>([shell, weak, animation, said]() mutable {
               SafePointer<ImageView> held = weak.lock();

               if (held && !animation.isNull()) {
                  held->setAnimatedImage(animation);
                  held->setPlaying(true);
               }
               shell->setStatusText(said);
            }));
         }));
   }

   // ---- Effects ---------------------------------------------------------------------------------------

   static SafePointer<Component> effectsTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> body  = page();
      SafePointer<Row>    cards = SafePointer<Row>::create(36.0_sd);

      cards->setLayoutParameters(cards->layoutParameters().withMargin(Insets(20.0_sd)));
      cards->addChild(card("Drop shadow"_s,
                           Effect::ofDropShadow(0.0_sd, 6.0_sd, 8.0_sd, Color::of(0.0_sd, 0.0_sd, 0.0_sd, 0.45_sd))));
      cards->addChild(card("Blur 2"_s, Effect::ofBlur(2.0_sd)));
      cards->addChild(card("Opacity 0.5"_s, Effect::ofOpacity(0.5_sd)));
      cards->addChild(card("Shadow + blur"_s,
                           Effect::ofBlur(1.0_sd).withDropShadow(4.0_sd, 4.0_sd, 3.0_sd, Color::of(0.1_sd, 0.2_sd,
                                                                                                   0.6_sd, 0.6_sd))));
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      // Each job is made when its button is pressed: a component's job takes the page size from the component as it
      // stands, and before the tab is laid out the cards have no size, which made a page smaller than a speck.
      row->addChild(button(shell, "Print preview (effects drawn)"_s, [shell, cards]() mutable {
            const PrintJob job = PrintJob::ofComponent("Effects"_s, SafePointer<Component>(cards));
            CompletableFuture<Boolean> previewed = Printer::showPrintPreview(shell->window(), job);

            onWorker(shell, Function<Function<void()>()>([shell, previewed]() mutable {
               const Boolean printed = previewed.get();

               return(Function<void()>([shell, printed]() mutable {
                  shell->setStatusText(printed.boolValue() ? "printed from the preview"_s : "preview closed"_s);
               }));
            }));
            return("the preview shows every blur and shadow"_s);
         }));
      row->addChild(button(shell, "Save as PDF (effects dropped)"_s, [shell, cards]() mutable {
            const PrintJob job = PrintJob::ofComponent("Effects"_s, SafePointer<Component>(cards));
            const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Save the cards as PDF"_s, File(null),
                                            "effects.pdf"_s);

            CompletableFuture<FileDialogResult> chosen = FileDialog::show(shell->window(), request);

            onWorker(shell, Function<Function<void()>()>([shell, job, chosen]() mutable {
               const FileDialogResult result = chosen.get();

               return(Function<void()>([shell, job, result]() mutable {
                  if (!result.isAccepted() || result.files().length() == 0_si) {
                     shell->setStatusText("not saved"_s);
                     return;
                  }
                  PdfPrinter::write(job, result.files()[0_si]); // painted on the UI thread, as components need
                  shell->setStatusText("saved "_s + result.files()[0_si].getPath() +
                                       " -- open it: opacity kept, blur and shadow gone"_s);
               }));
            }));
            return("choose where to save"_s);
         }));

      body->addChild(heading("Blur, drop shadow and opacity"_s));
      body->addChild(note("Each spinner repaints only its own corner of its card, many times a second. The shadow "
                          "and blur around it must stay smooth and whole: no seams, no missing patches. Resize "
                          "the window and hover the buttons; nothing should flicker or tear."_s));
      body->addChild(cards);
      body->addChild(heading("Print preview and PDF differ on purpose"_s));
      body->addChild(note("The preview and a printer rasterize, so they show the effects. A PDF is vector and keeps "
                          "only an effect's opacity: compare the two."_s));
      body->addChild(row);
      return(body);
   }

   /** @brief A card with a title and a spinning spinner, drawn through @p effect. */
   static SafePointer<Component> card(const String& title, const Effect& effect) {
      SafePointer<Stack>   group   = SafePointer<Stack>::create();
      SafePointer<Column>  inside  = SafePointer<Column>::create(10.0_sd);
      SafePointer<Spinner> spinner = SafePointer<Spinner>::create();
      SafePointer<Label>   caption = SafePointer<Label>::create(title);

      spinner->setSpinning(true);
      caption->setHeading(true);
      inside->setLayoutParameters(inside->layoutParameters().withMargin(Insets(16.0_sd)));
      inside->addChild(caption);
      inside->addChild(spinner);
      group->addChild(SafePointer<Plate>::create(170.0_sd, 120.0_sd, true));
      group->addChild(inside);
      group->setEffect(effect);
      return(group);
   }

   // ---- Files -----------------------------------------------------------------------------------------

   static SafePointer<Component> filesTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> body   = page();
      const File          folder = File(System::getProperty("tmp.dir"_s, "."_s), "srishti-playground"_s);

      (void)folder.mkdirs();
      SafePointer<FileSystemModel> files = SafePointer<FileSystemModel>::create(folder);
      SafePointer<TreeView<File> > tree  = SafePointer<TreeView<File> >::create(SafePointer<TreeModel<File> >(files));
      SafePointer<WrapLayout>      row   = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      tree->setItemTextProvider(Function<String(File)>([](File file) {
            return(FileSystemModel::displayName(file));
         }));
      row->addChild(button(shell, "New file"_s, [folder]() mutable {
            const File file(folder, String::format("note-{}.txt"_s, nextFree(folder)));

            return(String::format("created {}: {} -- it appears in the tree without a refresh"_s, file.getName(),
                                  file.createNewFile()));
         }));
      row->addChild(button(shell, "New folder"_s, [folder]() mutable {
            const File dir(folder, String::format("folder-{}"_s, nextFree(folder)));

            return(String::format("created {}: {} -- expand it to read it lazily"_s, dir.getName(), dir.mkdir()));
         }));
      row->addChild(button(shell, "Delete the newest"_s, [folder]() mutable {
            // Whatever in the folder changed last -- made here, in an earlier run, or in Finder -- not a count of what
            // this run made, which starts again at every launch.
            const Array<File> entries = folder.listFiles();
            File newest(null);

            for (sint i = 0_si; !entries.isNull() && i < entries.length(); ++i) {
               if (newest.isNull() || entries[i].lastModified() > newest.lastModified()) {
                  newest = entries[i];
               }
            }
            if (newest.isNull()) {
               return("the folder is empty"_s);
            }
            const sbool gone = newest.deleteFile();

            return(gone ? String::format("deleted {} -- it leaves the tree by itself"_s, newest.getName())
                : String::format("could not delete {}: a folder must be empty first"_s, newest.getName()));
         }));

      body->addChild(heading("A live, lazily read directory tree"_s));
      body->addChild(note("The tree shows "_s + folder.getAbsolutePath() + ". Folders are read only when expanded, "
                          "off the UI thread. Add or delete files here, or in Explorer, Finder or a terminal: the "
                          "tree follows within a moment."_s));
      body->addChild(row);
      body->addChild(framed(tree, 640.0_sd, 320.0_sd));
      return(body);
   }

   // ---- Shortcut --------------------------------------------------------------------------------------

   static SafePointer<Component> shortcutTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>        body   = page();
      SafePointer<ShortcutField> field  = SafePointer<ShortcutField>::create(KeyGesture("Primary+S"_s));
      SafePointer<Label>         stored = SafePointer<Label>::create("Stored as: Primary+S"_s);
      WeakPointer<Label>         weak   = stored;
      WeakPointer<SrishtiWindow> owner  = shell;

      (void)field->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                       [weak, owner](SafePointer<Event> event) {
            ValueEvent *change                = Class::tryCast<ValueEvent>(event.getPointer());
            SafePointer<Label> label          = weak.lock();
            SafePointer<SrishtiWindow> window = owner.lock();

            if (change == null) {
               return;
            }
            const String now = change->newValue().isEmpty() ? "(none)"_s : change->newValue();

            if (label) {
               label->setText("Stored as: "_s + now);
            }
            if (window) {
               window->setStatusText(String::format("recorded: \"{}\" -> \"{}\""_s, change->oldValue(), now));
            }
         }));

      body->addChild(heading("Record a keyboard shortcut"_s));
      body->addChild(note("Click the field, or focus it and press Enter or Space, then press a chord. Try "
                          "Ctrl+Shift+K, a bare F5, and Ctrl+Space: the space bar is recorded and shows as "
                          "\"Space\". Escape keeps the old one, Backspace clears it, Tab moves on."_s));
      body->addChild(note("The command key is stored as Primary, so a shortcut recorded on Windows means Cmd on a "
                          "Mac."_s));
      body->addChild(field);
      body->addChild(stored);
      return(body);
   }

   // ---- Undo history ----------------------------------------------------------------------------------

   static SafePointer<Component> undoTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body    = page();
      SafePointer<UndoStack>  stack   = SafePointer<UndoStack>::create();
      SafePointer<UndoView>   history = SafePointer<UndoView>::create(stack);
      SafePointer<Label>      counter = SafePointer<Label>::create("Counter: 0"_s);
      SafePointer<WrapLayout> row     = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<sint>       value   = SafePointer<sint>::create(0_si);
      WeakPointer<Label>      weak    = counter;

      counter->setHeading(true);
      row->addChild(button(shell, "Add one"_s, [stack, value, weak]() mutable {
            const sint from = value.get();

            value.get() += 1_si;
            (void)stack->push(SafePointer<UndoCommand>(SafePointer<CountStep>::create(weak, value, from, value.get())));
            return(String::format("pushed {} -> {}"_s, from, value.get()));
         }));
      row->addChild(button(shell, "Undo"_s, [stack]() mutable {
            if (!stack->canUndo()) {
               return("nothing to undo"_s);
            }
            (void)stack->undo(); // the step sets the counter back
            return("undone -- the list moves its marker up"_s);
         }));
      row->addChild(button(shell, "Redo"_s, [stack]() mutable {
            if (!stack->canRedo()) {
               return("nothing to redo"_s);
            }
            (void)stack->redo(); // the step sets the counter forward
            return("redone"_s);
         }));

      body->addChild(heading("An undo stack's history, live"_s));
      body->addChild(note("Add a few steps, undo some, then click a row in the list: the stack walks to that point. "
                          "Adding a step after undoing drops the ones that were undone."_s));
      body->addChild(counter);
      body->addChild(row);
      body->addChild(framed(history, 320.0_sd, 260.0_sd));
      return(body);
   }

   // ---- Taskbar ---------------------------------------------------------------------------------------

   static SafePointer<Component> taskbarTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body   = page();
      SafePointer<WrapLayout> states = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> badges = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      states->addChild(progressButton(shell, "None"_s, TaskbarProgress::none()));
      states->addChild(progressButton(shell, "Indeterminate"_s, TaskbarProgress::indeterminate()));
      states->addChild(progressButton(shell, "Normal 40%"_s, TaskbarProgress::of(0.4_sd)));
      states->addChild(progressButton(shell, "Paused 60%"_s,
                                      TaskbarProgress::of(TaskbarProgress::State::PAUSED, 0.6_sd)));
      states->addChild(progressButton(shell, "Failure 80%"_s,
                                      TaskbarProgress::of(TaskbarProgress::State::FAILURE, 0.8_sd)));
      states->addChild(button(shell, "Run 0 -> 100% over 5 s"_s, [shell]() mutable {
            for (sint step = 0_si; step <= 20_si; ++step) {
               later(step * 250_sl, [shell, step]() mutable {
                  shell->window().setTaskbarProgress(step == 20_si ? TaskbarProgress::none()
                                                                : TaskbarProgress::of(step / 20.0_sd));
               });
            }
            return("watch the task bar button fill, then clear"_s);
         }));
      badges->addChild(badgeButton(shell, "Badge 3"_s, "3"_s));
      badges->addChild(badgeButton(shell, "Badge 99+"_s, "99+"_s));
      badges->addChild(badgeButton(shell, "Badge !"_s, "!"_s));
      badges->addChild(badgeButton(shell, "No badge"_s, String::EMPTY));

      body->addChild(heading("Progress and a badge on the task bar button"_s));
      body->addChild(note("Windows shows them on the task bar button, macOS on the Dock icon, and Linux on the "
                          "dock's icon where the dock draws them (Ubuntu Dock, Dash to Dock, Plasma). A dock's badge "
                          "is a count: \"99+\" shows there as 99, and \"!\", having no number, is not shown. "
                          "Keep the task bar or Dock in view while you press each one."_s));
      body->addChild(button(shell, "Does this window show them?"_s, [shell]() mutable {
            // Asked once the window is open: a window's peer, which answers, exists only then.
            return(String::format("supportsTaskbarProgress(): {}"_s, shell->window().supportsTaskbarProgress()));
         }));
      body->addChild(states);
      body->addChild(badges);
      body->addChild(note("Restart Explorer (or the shell) while a value is set: it comes back on its own."_s));
      return(body);
   }

   static SafePointer<Component> progressButton(SafePointer<SrishtiWindow> shell, const String& caption,
                                                TaskbarProgress value) {
      return(button(shell, caption, [shell, value]() mutable {
            shell->window().setTaskbarProgress(value);
            return ("task bar progress: "_s + value.toString());
         }));
   }

   static SafePointer<Component> badgeButton(SafePointer<SrishtiWindow> shell, const String& caption,
                                             const String& text) {
      return(button(shell, caption, [shell, text]() mutable {
            shell->window().setTaskbarBadge(text);
            return (text.isEmpty() ? "badge cleared"_s : "badge \""_s + text + "\""_s);
         }));
   }

   // ---- Capture ---------------------------------------------------------------------------------------

   static SafePointer<Component> captureTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body = page();
      SafePointer<ImageView>  shot = SafePointer<ImageView>::create();
      SafePointer<WrapLayout> row  = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      WeakPointer<ImageView>  weak = shot;

      shot->setScaleMode(ImageView::ScaleMode::FIT);
      row->addChild(button(shell, "Snapshot this window"_s, [shell, weak]() mutable {
            const Image picture         = shell->window().snapshot(1.0_sd);
            SafePointer<ImageView> held = weak.lock();

            if (held) {
               held->setImage(picture);
            }
            return(String::format("Window::snapshot: {} x {} pixels, drawn offscreen -- no permission asked"_s,
                                  picture.bitmap().width(), picture.bitmap().height()));
         }));
      row->addChild(button(shell, "Snapshot at 2x"_s, [shell, weak]() mutable {
            const Image picture         = shell->window().snapshot(2.0_sd);
            SafePointer<ImageView> held = weak.lock();

            if (held) {
               held->setImage(picture);
            }
            return(String::format("Window::snapshot(2): {} x {} pixels"_s, picture.bitmap().width(),
                                  picture.bitmap().height()));
         }));
      row->addChild(button(shell, "Capture the screen"_s, [shell, weak]() mutable {
            if (!ScreenCapture::isSupported()) {
               return("ScreenCapture::isSupported() is false on this desktop"_s);
            }
            CompletableFuture<Image> captured = ScreenCapture::captureScreen(Application::screens()[0_si]);

            onWorker(shell, Function<Function<void()>()>([shell, weak, captured]() mutable {
               const Image picture = captured.get();

               return(Function<void()>([shell, weak, picture]() mutable {
                  SafePointer<ImageView> held = weak.lock();

                  if (held) {
                     held->setImage(picture);
                  }
                  shell->setStatusText(String::format("ScreenCapture: {} x {} pixels of the whole screen"_s,
                                                      picture.bitmap().width(), picture.bitmap().height()));
               }));
            }));
            return("capturing..."_s);
         }));

      body->addChild(heading("Window snapshot and screen capture"_s));
      body->addChild(note(String::format("Screen capture here: {}. A snapshot works everywhere: it draws the window "
                                         "again offscreen. A screen capture reads every application's pixels: "
                                         "Windows and X11 allow it, Wayland through the desktop portal, which "
                                         "declines an application run inside a snap, and macOS once the person "
                                         "grants Screen Recording and relaunches the application."_s,
                                         ScreenCapture::isSupported() ? "supported"_s : "not supported"_s)));
      body->addChild(row);
      body->addChild(framed(shot, 640.0_sd, 360.0_sd));
      return(body);
   }

   // ---- Integration -----------------------------------------------------------------------------------

   static SafePointer<Component> integrationTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>         body      = page();
      SafePointer<WrapLayout>     attention = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout>     power     = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout>     desktop   = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WakeLock>       held      = SafePointer<WakeLock>::create();
      SafePointer<GlobalShortcut> summon    = SafePointer<GlobalShortcut>::create();
      SafePointer<Label>          events    = SafePointer<Label>::create("System events: none yet"_s);
      WeakPointer<Label>          eventLine = events;
      // What the wake lock and the global shortcut are doing, shown here: their effects are outside the window.
      SafePointer<Label> powerState = SafePointer<Label>::create("Wake lock: not held"_s);
      SafePointer<Label> keyState   = SafePointer<Label>::create("Global shortcut: not added"_s);
      WeakPointer<Label> powerLine  = powerState;
      WeakPointer<Label> keyLine    = keyState;
      SafePointer<sint>  presses    = SafePointer<sint>::create(0_si);

      attention->addChild(button(shell, "Ask for attention in 3 s"_s, [shell]() mutable {
            later(3000_sl, [shell]() mutable {
               shell->window().requestAttention();
            });
            return(String::format("supportsAttentionRequest(): {} -- switch to another window now"_s,
                                  shell->window().supportsAttentionRequest()));
         }));
      attention->addChild(button(shell, "Withdraw it"_s, [shell]() mutable {
            shell->window().cancelAttentionRequest();
            return("attention request withdrawn"_s);
         }));
      power->addChild(button(shell, "Keep the screen on"_s, [held, powerLine]() mutable {
            if (!WakeLock::isSupported()) {
               return("WakeLock::isSupported() is false here"_s);
            }
            SafePointer<Label> line = powerLine.lock();

            if (!held->isHeld()) {
               held.get() = WakeLock::acquire("Desktop gaps playground demo"_s, WakeLock::Kind::DISPLAY);
               if (line) {
                  line->setText("Wake lock: HELD -- the display will not dim or turn off, nor the machine idle to "
                                "sleep, until it is released"_s);
               }
               return("wake lock held; press again to release it"_s);
            }
            held->release();
            if (line) {
               line->setText("Wake lock: released"_s);
            }
            return("wake lock released"_s);
         }));
      power->addChild(button(shell, "Idle time in 10 s"_s, [shell]() mutable {
            if (!Desktop::supportsUserIdleTime()) {
               return("Desktop::supportsUserIdleTime() is false here"_s);
            }
            later(10000_sl, [shell]() mutable {
               shell->setStatusText(String::format("idle for {} ms -- leave the mouse and keyboard alone "
                                                   "to see it grow"_s,
                                                   Desktop::userIdleTime().toMillis()));
            });
            return("reading the idle time in ten seconds: leave the mouse and keyboard alone"_s);
         }));
      power->addChild(button(shell, "Global shortcut Ctrl+Alt+Shift+P"_s, [shell, summon, keyLine, presses]() mutable {
            if (!GlobalShortcut::isSupported()) {
               return("GlobalShortcut::isSupported() is false here -- a Wayland session without XWayland gives an "
                      "application no global key"_s);
            }
            SafePointer<Label> line = keyLine.lock();

            if (summon->isActive()) {
               summon->remove();
               if (line) {
                  line->setText("Global shortcut: removed"_s);
               }
               return("global shortcut removed"_s);
            }
            WeakPointer<SrishtiWindow> owner = shell;

            summon.get() = GlobalShortcut::add(KeyGesture::parse("Ctrl+Alt+Shift+P"_s),
                                               Function<void()>([owner, keyLine, presses]() mutable {
               SafePointer<SrishtiWindow> window = owner.lock();
               SafePointer<Label>         shown  = keyLine.lock();

               presses.get() += 1_si;
               if (shown) {
                  shown->setText(String::format("Global shortcut: ACTIVE -- pressed {} time(s)"_s, presses.get()));
               }
               if (window) {
                  // Windows lets no background application take the focus: activate() only works when this
                  // window is already in front, so the task bar button flashes instead.
                  window->window().activate();
                  window->window().requestAttention();
                  window->setStatusText("Ctrl+Alt+Shift+P pressed"_s);
               }
            }));
            if (line) {
               line->setText(String::format("Global shortcut: ACTIVE -- pressed {} time(s)"_s, presses.get()));
            }
            return("added: switch to another application, press Ctrl+Alt+Shift+P, and watch the task bar button"_s);
         }));
      desktop->addChild(button(shell, "Add a recent document"_s, []() mutable {
            // Documents rather than the temporary directory: Windows leaves temporary files out of recent items.
            const File home(System::getProperty("user.home"_s));
            const File folder   = File(home, "Documents"_s).isDirectory() ? File(home, "Documents"_s) : home;
            const File document = File(folder, "srishti-recent-demo.txt"_s);

            // The shell records only a file that exists.
            (void)document.createNewFile();
            Desktop::addRecentDocument(document);
            return(String::format("recorded {} -- see the file manager's recent files (Explorer's Quick access, "
                                  "Finder's Recents, GNOME Files' Recent)"_s, document.getAbsolutePath()));
         }));
      desktop->addChild(button(shell, "Clear recent documents"_s, []() mutable {
            Desktop::clearRecentDocuments();
            return("this application's recent documents cleared"_s);
         }));
      desktop->addChild(button(shell, "Set the Dock menu"_s, [shell]() mutable {
            SafePointer<Menu> dock           = SafePointer<Menu>::create();
            WeakPointer<SrishtiWindow> owner = shell;

            auto sayHello = Function<void()>([owner]() {
               SafePointer<SrishtiWindow> window = owner.lock();

               if (window) {
                  window->setStatusText("hello from the Dock menu"_s);
               }
            });

            dock->addItem(SafePointer<MenuItem>::create("Say hello"_s, Command("dock.hello"_s, sayHello)));
            Application::setDockMenu(dock);
            if (!Application::supportsDockMenu()) {
               return("supportsDockMenu(): false -- no dock has read the menu. Ubuntu Dock and Dash to Dock show it "
                      "once the Dbusmenu introspection data (gir1.2-dbusmenu-glib-0.4) is installed"_s);
            }
            return("supportsDockMenu(): true -- right-click the Dock icon or task bar button"_s);
         }));

      if (Application::supportsSystemEvents()) {
         (void)Application::addSystemEventListener(Function<void(SystemEvent)>([eventLine](SystemEvent event) {
               const String names[] = { "SUSPENDING"_s,       "RESUMED"_s,        "SESSION_LOCKED"_s,
                                        "SESSION_UNLOCKED"_s, "SESSION_ENDING"_s, "POWER_SOURCE_CHANGED"_s,
                                        "NETWORK_CHANGED"_s };
               SafePointer<Label> line = eventLine.lock();

               if (line) {
                  line->setText("System events: last was "_s + names[static_cast<sint>(event)]);
               }
            }));
      }

      body->addChild(heading("The application on the desktop"_s));
      body->addChild(note("Launch the playground a second time, with a file name after it: the second launch exits "
                          "and this window's status bar shows its command line."_s));
      body->addChild(attention);
      body->addChild(power);
      body->addChild(desktop);
      body->addChild(note(String::format("Lock the screen (Win+L, Ctrl+Cmd+Q, Super+L) or sleep the machine and "
                                         "come back. "
                                         "System events here: {}."_s,
                                         Application::supportsSystemEvents() ? "reported"_s : "not reported"_s)));
      body->addChild(powerState);
      body->addChild(keyState);
      body->addChild(events);
      body->addChild(heading("A drag that carries a picture"_s));
      body->addChild(note("Drag the chip onto the box: a translucent picture follows the pointer and the box takes "
                          "the drop."_s));
      body->addChild(dragDemo(shell));
      return(body);
   }

   static SafePointer<Component> dragDemo(SafePointer<SrishtiWindow> shell) {
      SafePointer<Row>   row    = SafePointer<Row>::create(24.0_sd);
      SafePointer<Label> target = SafePointer<Label>::create("Drop here"_s);
      WeakPointer<Label> weak   = target;

      // Centred in its box: left to stretch, the caption sat against the box's left edge.
      target->setLayoutParameters(target->layoutParameters().withAlignment(LayoutParameters::Alignment::CENTER,
                                                                           LayoutParameters::Alignment::CENTER));
      row->addChild(SafePointer<DragChip>::create(shell));
      row->addChild(framed(target, 200.0_sd, 60.0_sd));
      (void)DropTarget::registerTarget(target, Array<ClipboardFormat>::of(ClipboardFormat::text()),
                                       Array<TransferMode>::of(TransferMode::COPY));
      const Function<void(SafePointer<Event>)> accept([](SafePointer<Event> event) {
                                                      DragEvent *drag = Class::tryCast<DragEvent>(event.getPointer());

                                                      if (drag != null) {
                                                         drag->accept(TransferMode::COPY);
                                                      }
            });

      (void)target->addEventListener(EventType::DRAG_ENTER, accept);
      (void)target->addEventListener(EventType::DRAG_OVER, accept);
      (void)target->addEventListener(EventType::DROP, droppedOn(weak));
      return(row);
   }

   /** @brief What the drop box does with a drop: takes a copy and says what it was. */
   static Function<void(SafePointer<Event>)> droppedOn(WeakPointer<Label> weak) {
      return(Function<void(SafePointer<Event>)>([weak](SafePointer<Event> event) {
            DragEvent *drag = Class::tryCast<DragEvent>(event.getPointer());
            SafePointer<Label> label = weak.lock();

            if (drag != null && label) {
               drag->accept(TransferMode::COPY);
               label->setText("Dropped: "_s + drag->content().text());
            }
         }));
   }

   // ---- Fit and truncation ----------------------------------------------------------------------------

   static SafePointer<Component> fitTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> body = page();

      body->addChild(heading("A label with too little room ends in an ellipsis"_s));
      body->addChild(note("The same caption in boxes 24, 60, 120, 200 and 420 points wide, then a short one and an "
                          "empty one. No box may cut a letter in half, and the widest shows the caption whole."_s));
      body->addChild(labelRow(LayoutDirection::LEFT_TO_RIGHT));
      body->addChild(note("The same boxes read right to left, with a caption in Arabic beside the Latin one."_s));
      body->addChild(labelRow(LayoutDirection::RIGHT_TO_LEFT));
      body->addChild(heading("A wrapped label takes the lines its width needs"_s));
      body->addChild(note("One sentence in boxes 60, 120, 200 and 420 points wide, each box as tall as the lines it "
                          "holds. Lines break between words; no line runs out of its box; the widest box holds one "
                          "line."_s));
      body->addChild(wrapRow(LayoutDirection::LEFT_TO_RIGHT));
      body->addChild(note("Read right to left, with a sentence in Arabic: every line ends at the right edge."_s));
      body->addChild(wrapRow(LayoutDirection::RIGHT_TO_LEFT));
      body->addChild(note("Start, centre and end; then a line feed in the text, a word longer than the box and letters "
                          "with combining accents, which break between whole characters; then the same text clipped "
                          "instead."_s));
      body->addChild(wrapCases());
      body->addChild(heading("A fitted picture keeps its shape in any box"_s));
      body->addChild(note("A wide, a tall and a small picture, each in a 160 x 100 and an 80 x 80 box. Each sits whole "
                          "inside its box, the small one at its own size, and none is stretched."_s));
      body->addChild(pictureRow(160.0_sd, 100.0_sd));
      body->addChild(pictureRow(80.0_sd, 80.0_sd));
      body->addChild(heading("A whole page in the print preview"_s));
      body->addChild(note("Two Letter pages: the preview shows the sheet with its edge on a ground of its own, fitted "
                          "to the dialog's width. Turn the page and zoom in and out: it must not scroll sideways "
                          "until zoomed."_s));
      body->addChild(button(shell, "Preview two Letter pages"_s, [shell]() mutable {
            const PrintJob job = PrintJob::of("Letter pages"_s, PageSetup::letter(), 2_si,
                                              Function<void(Canvas&, sint)>([](Canvas& canvas, sint index) {
               // A frame at the printable area's edge and a band whose depth tells the pages apart.
               canvas.strokeRectangle(Rectangle(0.0_sd, 0.0_sd, 468.0_sd, 648.0_sd), Pen(Color::black(), 1.0_sd));
               canvas.fillRectangle(Rectangle(0.0_sd, 0.0_sd, 468.0_sd, 36.0_sd * static_cast<sdouble>(index + 1_si)),
                                    Paint(Color::of(0.2_sd, 0.4_sd, 0.9_sd, 1.0_sd)));
            }));

            (void)Printer::showPrintPreview(shell->window(), job);
            return("the preview shows page 1 of 2"_s);
         }));
      body->addChild(heading("Paper is light whatever the application shows"_s));
      body->addChild(note("Switch the application to the dark theme, then preview this page of controls. The first "
                          "preview is dark ink on white paper; the second names the application's theme as the "
                          "document's, and is printed as the screen shows it."_s));
      SafePointer<Column> sample = SafePointer<Column>::create(8.0_sd);
      SafePointer<Label>  title  = SafePointer<Label>::create("Quarterly summary"_s);
      SafePointer<Label>  text   = SafePointer<Label>::create(
         "Printed from a component: its labels, its button and its field take their colours from the theme."_s);

      title->setHeading(true);
      text->setOverflow(Label::Overflow::WRAP);
      sample->setLayoutParameters(sample->layoutParameters().withMargin(Insets(12.0_sd)));
      sample->addChild(title);
      sample->addChild(text);
      sample->addChild(SafePointer<TextField>::create("A field"_s));
      sample->addChild(SafePointer<Button>::create("A button"_s));
      SafePointer<Box> framed = SafePointer<Box>::create(sample, 420.0_sd, 0.0_sd, true);

      // At its own width: a child of a column is stretched across it otherwise.
      framed->setLayoutParameters(framed->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                           LayoutParameters::Alignment::START));
      body->addChild(framed);
      SafePointer<WrapLayout> previews = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      previews->addChild(button(shell, "Preview the sample"_s, [shell, sample]() mutable {
            (void)Printer::showPrintPreview(shell->window(),
                                            PrintJob::ofComponent("Sample"_s, SafePointer<Component>(sample))
                                            .withPageSetup(PageSetup::letter()));
            return("the preview is light paper, whatever the theme"_s);
         }));
      previews->addChild(button(shell, "Preview it in the application's colours"_s, [shell, sample]() mutable {
            (void)Printer::showPrintPreview(shell->window(),
                                            PrintJob::ofComponent("Sample"_s, SafePointer<Component>(sample))
                                            .withPageSetup(PageSetup::letter())
                                            .withDocumentTheme(theme::ThemeManager::theme()));
            return("the preview is printed as the screen shows it"_s);
         }));
      body->addChild(previews);
      return(body);
   }

   /** @brief "A long title that does not fit" in Arabic, spelled by code point so the source stays ASCII. */
   static String arabicCaption() {
      return(StringBuilder().appendCodePoint(0x0639_si).appendCodePoint(0x0646_si)
             .appendCodePoint(0x0648_si).appendCodePoint(0x0627_si).appendCodePoint(0x0646_si)
             .append(' ').appendCodePoint(0x0637_si).appendCodePoint(0x0648_si)
             .appendCodePoint(0x064A_si).appendCodePoint(0x0644_si).append(' ')
             .appendCodePoint(0x0644_si).appendCodePoint(0x0627_si).append(' ')
             .appendCodePoint(0x064A_si).appendCodePoint(0x062A_si).appendCodePoint(0x0633_si)
             .appendCodePoint(0x0639_si).toString());
   }

   /** @brief A wrapped label of @p text in a box @p width wide and as tall as its lines. */
   static SafePointer<Component> wrapped(const String& text, sdouble width,
                                         Label::TextAlignment alignment = Label::TextAlignment::START,
                                         Label::Overflow overflow       = Label::Overflow::WRAP) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setOverflow(overflow);
      label->setTextAlignment(alignment);
      SafePointer<Box> box = SafePointer<Box>::create(label, width, 0.0_sd, true);

      // As tall as its own lines, from the top of its line: a wrap stretches a child to its line's tallest, which made
      // every box beside the 60-pixel one as tall as it and hid what each width does to the height.
      box->setLayoutParameters(box->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                     LayoutParameters::Alignment::START));
      return(box);
   }

   /** @brief One sentence wrapped in boxes of growing width, read in @p direction. */
   static SafePointer<Component> wrapRow(LayoutDirection direction) {
      const String            sentence = "The quick brown fox jumps over the lazy dog and keeps on running."_s;
      const Array<sdouble>    widths   = Array<sdouble>::of(60.0_sd, 120.0_sd, 200.0_sd, 420.0_sd);
      SafePointer<WrapLayout> row      = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      for (sint i = 0_si; i < widths.length(); ++i) {
         row->addChild(wrapped(sentence, widths[i]));
      }
      if (direction == LayoutDirection::RIGHT_TO_LEFT) {
         const String arabic = String::format("{} {} {}"_s, arabicCaption(), arabicCaption(), arabicCaption());

         row->addChild(wrapped(arabic, 120.0_sd));
         row->addChild(wrapped(arabic, 200.0_sd));
      }
      row->setLayoutDirection(direction);
      return(row);
   }

   /** @brief The alignments, a line feed, a word too long, combining accents, and the clipped mode. */
   static SafePointer<Component> wrapCases() {
      const String  sentence = "Three short lines of text to set."_s;
      StringBuilder accents;

      for (sint i = 0_si; i < 40_si; ++i) {
         accents.append('e').appendCodePoint(0x0301_si);
      }
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      row->addChild(wrapped(sentence, 110.0_sd, Label::TextAlignment::START));
      row->addChild(wrapped(sentence, 110.0_sd, Label::TextAlignment::CENTER));
      row->addChild(wrapped(sentence, 110.0_sd, Label::TextAlignment::END));
      row->addChild(wrapped("First line\nSecond line\n\nAfter an empty one"_s, 150.0_sd));
      row->addChild(wrapped("Donaudampfschifffahrtsgesellschaft sails"_s, 110.0_sd));
      row->addChild(wrapped(accents.toString(), 110.0_sd));
      row->addChild(wrapped("Clipped: cut off at the box's edge"_s, 110.0_sd, Label::TextAlignment::START,
                            Label::Overflow::CLIP));
      return(row);
   }

   /** @brief One caption in boxes of growing width, then a short and an empty one, read in @p direction. */
   static SafePointer<Component> labelRow(LayoutDirection direction) {
      const String            arabic  = arabicCaption();
      const String            caption = "A rather long caption that does not fit"_s;
      const Array<sdouble>    widths  = Array<sdouble>::of(24.0_sd, 60.0_sd, 120.0_sd, 200.0_sd, 420.0_sd);
      SafePointer<WrapLayout> row     = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      for (sint i = 0_si; i < widths.length(); ++i) {
         row->addChild(SafePointer<Box>::create(SafePointer<Label>::create(caption), widths[i], 34.0_sd));
      }
      if (direction == LayoutDirection::RIGHT_TO_LEFT) {
         row->addChild(SafePointer<Box>::create(SafePointer<Label>::create(arabic), 60.0_sd, 34.0_sd));
         row->addChild(SafePointer<Box>::create(SafePointer<Label>::create(arabic), 200.0_sd, 34.0_sd));
      }
      row->addChild(SafePointer<Box>::create(SafePointer<Label>::create("Fits"_s), 60.0_sd, 34.0_sd));
      row->addChild(SafePointer<Box>::create(SafePointer<Label>::create(String::EMPTY), 60.0_sd, 34.0_sd));
      row->setLayoutDirection(direction);
      return(row);
   }

   /** @brief A wide, a tall and a small picture, each fitted into a box @p width by @p height. */
   static SafePointer<Component> pictureRow(sdouble width, sdouble height) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      const Array<Image>      all = Array<Image>::of(picture(320_si, 90_si), picture(90_si, 320_si),
                                                     picture(24_si, 24_si));

      for (sint i = 0_si; i < all.length(); ++i) {
         SafePointer<ImageView> view = SafePointer<ImageView>::create(all[i]);

         view->setScaleMode(ImageView::ScaleMode::FIT);
         row->addChild(SafePointer<Box>::create(view, width, height));
      }
      return(row);
   }

   /** @brief A picture @p width by @p height with a border and a diagonal, so stretching or cropping shows. */
   static Image picture(sint width, sint height) {
      Array<subyte> rgba = Array<subyte>::filled(width * height * 4_si, 0_sub);

      for (sint y = 0_si; y < height; ++y) {
         for (sint x = 0_si; x < width; ++x) {
            const sint  at     = (y * width + x) * 4_si;
            const sbool border = x < 2_si || y < 2_si || x >= width - 2_si || y >= height - 2_si;
            const sbool line   = Math::abs(x * height - y * width) < Math::max(width, height);

            rgba[at]        = static_cast<subyte>(border ? 20_si : line ? 255_si : 60_si + 150_si * x / width);
            rgba[at + 1_si] = static_cast<subyte>(border ? 20_si : line ? 255_si : 160_si);
            rgba[at + 2_si] = static_cast<subyte>(border ? 20_si : line ? 255_si : 60_si + 150_si * y / height);
            rgba[at + 3_si] = 255_sub;
         }
      }
      return(Image(Bitmap(width, height, Bitmap::PixelFormat::RGBA8, rgba)));
   }

   // ---- More desktop ----------------------------------------------------------------------------------

   static SafePointer<Component> moreDesktopTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> body = page();

      body->addChild(heading("The document in the window"_s));
      body->addChild(documentRow(shell));
      body->addChild(heading("Screens"_s));
      body->addChild(screensSection(shell));
      body->addChild(heading("Starting with the desktop"_s));
      body->addChild(startupSection(shell));
      body->addChild(heading("A cursor of its own"_s));
      body->addChild(note("Point into the box: the pointer becomes a drawn crosshair whose centre clicks."_s));
      body->addChild(cursorBox());
      body->addChild(heading("Power and network"_s));
      body->addChild(powerAndNetwork(shell));
      body->addChild(heading("Media keys"_s));
      body->addChild(mediaSection(shell));
      body->addChild(heading("Backdrop, sharing and the taskbar preview"_s));
      body->addChild(windowSection(shell));
      return(body);
   }

   static SafePointer<Component> documentRow(SafePointer<SrishtiWindow> shell) {
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      row->addChild(button(shell, "Mark unsaved / saved"_s, [shell]() mutable {
            // Through the shell, so its own title strip marks it as the task bar button's title does.
            shell->setDocumentModified(!shell->isDocumentModified());
            return(String::format("isDocumentModified(): {} -- the title here and on the task bar button {} "
                                  "a leading *"_s,
                                  shell->isDocumentModified(), shell->isDocumentModified() ? "show"_s : "have lost"_s));
         }));
      row->addChild(button(shell, "Represent a file / none"_s, [shell]() mutable {
            const File document(System::getProperty("user.home"_s), "srishti-represented.txt"_s);

            (void)document.createNewFile();
            // The strip shows its icon and name beside the title: drag them out as the file, or click for its menu.
            shell->setRepresentedFile(shell->representedFile().isNull() ? document : File(null));
            return(shell->representedFile().isNull() ? "representedFile(): none -- the file left the title strip"_s :
                   String::format("representedFile(): {} -- drag its icon out, or click it for its menu"_s,
                                  shell->representedFile().getPath()));
         }));
      return(row);
   }

   static SafePointer<Component> screensSection(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> section = SafePointer<Column>::create(6.0_sd);
      SafePointer<Label>  here    = SafePointer<Label>::create(whereIs(shell));
      SafePointer<Label>  all     = SafePointer<Label>::create(String::format("{} screen(s)"_s,
                                                                              Application::screens().length()));
      WeakPointer<Label>         hereLine = here;
      WeakPointer<Label>         allLine  = all;
      WeakPointer<SrishtiWindow> owner    = shell;

      // The tab is built before its window opens, and a window event goes to the window's content and up from
      // there, never down to this label. So once the window is open, listen on its content for the window's own
      // move to another screen, or a change of its screen's scale.
      EventQueue::current().invokeLater(Function<void()>([hereLine, owner]() mutable {
            SafePointer<Label>         line   = hereLine.lock();
            SafePointer<SrishtiWindow> window = owner.lock();

            if (!line || !window || window->window().isNull()) {
               return;
            }
            line->setText(whereIs(window));
            (void)window->window().content()->addEventListener(
               EventType::WINDOW_SCREEN_CHANGED, Function<void(SafePointer<Event>)>(
                  [hereLine, owner](SafePointer<Event>) mutable {
               SafePointer<Label>         moved = hereLine.lock();
               SafePointer<SrishtiWindow> shown = owner.lock();

               if (moved && shown) {
                  moved->setText("Moved: "_s + whereIs(shown));
               }
            }));
         }));
      (void)Application::addScreenListener(Function<void(Array<Screen>)>([allLine, hereLine, owner](
                                                                            Array<Screen> screens) mutable {
            SafePointer<Label>         line   = allLine.lock();
            SafePointer<Label>         where  = hereLine.lock();
            SafePointer<SrishtiWindow> window = owner.lock();

            if (line) {
               line->setText(String::format("Screens changed: {} screen(s) now"_s, screens.length()));
            }
            if (where && window) {
               where->setText(whereIs(window));
            }
         }));
      section->addChild(note("Drag the window to another monitor, change the display scale in Settings, or plug a "
                             "monitor in: these lines follow."_s));
      section->addChild(here);
      section->addChild(all);
      return(section);
   }

   static String whereIs(SafePointer<SrishtiWindow> shell) {
      const Window window = shell->window();

      return(window.isNull() ? "Show the window to see its screen"_s : describe(window.screen()));
   }

   static String describe(const Screen& screen) {
      if (screen.isNull()) {
         return("This window is on no screen the platform reports"_s);
      }
      // The monitor's own name where the platform reports one, and the name the system knows it by.
      return(String::format("This window is on {} -- {} x {} points at {}x{}"_s,
                            screen.name().equals(screen.id()) ? screen.id() :
                            String::format("{} ({})"_s, screen.name(), screen.id()),
                            static_cast<slong>(screen.bounds().width()), static_cast<slong>(screen.bounds().height()),
                            screen.scale(), screen.isPrimary() ? ", the primary screen"_s : String::EMPTY));
   }

   static SafePointer<Component> startupSection(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     section = SafePointer<Column>::create(6.0_sd);
      SafePointer<WrapLayout> login   = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> opens   = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      login->addChild(button(shell, "Start at sign-in: on / off"_s, []() mutable {
            if (!Desktop::supportsLaunchAtLogin()) {
               return("Desktop::supportsLaunchAtLogin() is false here"_s);
            }
            Desktop::setLaunchAtLogin(!Desktop::isLaunchAtLogin());
            return(String::format("isLaunchAtLogin(): {} -- see Task Manager's Startup apps, Login Items, or the "
                                  "session's autostart folder"_s,
                                  Desktop::isLaunchAtLogin()));
         }));
      opens->addChild(button(shell, "Open .srishtidemo files"_s, []() mutable {
            if (!Desktop::supportsHandlerRegistration()) {
               return("Desktop::supportsHandlerRegistration() is false here: the bundle declares it"_s);
            }
            // The home folder rather than its Documents: OneDrive and folder redirection move Documents elsewhere, and
            // the sample landed in a folder Explorer no longer shows as Documents.
            const File sample(System::getProperty("user.home"_s), "sample.srishtidemo"_s);

            Desktop::registerFileType("srishtidemo"_s, "Srishti demo document"_s);
            // Only a file made here is written: one of that name that is already there keeps its contents.
            // Written, not left empty: a Linux file manager types an empty file by its contents (zero size, so
            // application/x-zerosize) before its name, and opened the sample in a text editor.
            if (sample.createNewFile()) {
               Files::write(sample, "Srishti demo document\n"_s.getBytes());
            }
            if (!sample.isFile()) {
               return(String::format("registered, but {} could not be created"_s, sample.getAbsolutePath()));
            }
            return(String::format("registered: double-click {} -- this window shows the open request"_s,
                                  sample.getAbsolutePath()));
         }));
      opens->addChild(button(shell, "Open srishtidemo:// links"_s, []() mutable {
            if (!Desktop::supportsHandlerRegistration()) {
               return("Desktop::supportsHandlerRegistration() is false here: the bundle declares it"_s);
            }
            Desktop::registerUriScheme("srishtidemo"_s, "Srishti demo link"_s);
            return("registered: open srishtidemo://hello (Win+R, a browser's address bar, or xdg-open) -- this window "
                   "shows the open request"_s);
         }));
      opens->addChild(button(shell, "Forget both"_s, []() mutable {
            if (!Desktop::supportsHandlerRegistration()) {
               return("nothing was registered here"_s);
            }
            Desktop::unregisterFileType("srishtidemo"_s);
            Desktop::unregisterUriScheme("srishtidemo"_s);
            return(String::format("file type registered: {}, link scheme registered: {}"_s,
                                  Desktop::isRegisteredForFileType("srishtidemo"_s),
                                  Desktop::isRegisteredForUriScheme("srishtidemo"_s)));
         }));
      section->addChild(login);
      section->addChild(opens);
      return(section);
   }

   static SafePointer<Component> cursorBox() {
      // A plate rather than a label: a label's text asks for the I-beam over it, and the nearest ask wins.
      SafePointer<Plate> box = SafePointer<Plate>::create(260.0_sd, 90.0_sd, true);

      box->setCustomCursor(CustomCursor(crosshair(), Point(8.0_sd, 8.0_sd)));
      return(box);
   }

   /// A 16-point crosshair ring drawn from 32 pixels a side, for screens at 200%.
   static Image crosshair() {
      const sint           side = 32_si;
      DynamicArray<subyte> pixels(side * side * 4_si);

      for (sint y = 0_si; y < side; ++y) {
         for (sint x = 0_si; x < side; ++x) {
            const sdouble dx     = static_cast<sdouble>(x) - 15.5_sd;
            const sdouble dy     = static_cast<sdouble>(y) - 15.5_sd;
            const sdouble radius = Math::sqrt(dx * dx + dy * dy);
            const sbool   ring   = radius > 10.5_sd && radius < 13.5_sd;
            const sbool   cross  = (Math::abs(dx) < 1.0_sd || Math::abs(dy) < 1.0_sd) && radius < 9.0_sd;
            const sbool   inked  = ring || cross;

            pixels.add(subyte(inked ? 0x20 : 0x00));   // red
            pixels.add(subyte(inked ? 0x90 : 0x00));   // green
            pixels.add(subyte(inked ? 0xff : 0x00));   // blue
            pixels.add(subyte(inked ? 0xff : 0x00));   // alpha
         }
      }
      return(Image(Bitmap(side, side, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray()), 2.0_sd));
   }

   static SafePointer<Component> powerAndNetwork(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column> section     = SafePointer<Column>::create(6.0_sd);
      SafePointer<Label>  power       = SafePointer<Label>::create(powerText());
      SafePointer<Label>  network     = SafePointer<Label>::create(networkText());
      WeakPointer<Label>  powerLine   = power;
      WeakPointer<Label>  networkLine = network;

      (void)Application::addSystemEventListener(Function<void(SystemEvent)>([powerLine, networkLine](
                                                                               SystemEvent event) mutable {
            SafePointer<Label> line = (event == SystemEvent::POWER_SOURCE_CHANGED ? powerLine : networkLine).lock();

            if (line && event == SystemEvent::POWER_SOURCE_CHANGED) {
               line->setText("Changed -- "_s + powerText());
            } else if (line && event == SystemEvent::NETWORK_CHANGED) {
               line->setText("Changed -- "_s + networkText());
            }
         }));
      section->addChild(note("Unplug a laptop's charger, or turn Wi-Fi off and on (or mark it metered in Settings): "
                             "the lines change as the system reports it."_s));
      section->addChild(power);
      section->addChild(network);
      section->addChild(button(shell, "Read both now"_s, [powerLine, networkLine]() mutable {
            SafePointer<Label> powerShown   = powerLine.lock();
            SafePointer<Label> networkShown = networkLine.lock();

            if (powerShown) {
               powerShown->setText(powerText());
            }
            if (networkShown) {
               networkShown->setText(networkText());
            }
            return("read the power source and the network status"_s);
         }));
      return(section);
   }

   static String powerText() {
      if (!Desktop::supportsPowerStatus()) {
         return("Power: not reported here"_s);
      }
      const String  sources[] = { "unknown"_s, "the mains"_s, "the battery"_s };
      const sdouble level     = Desktop::batteryLevel();

      return(String::format("Power: {}, battery {}"_s, sources[static_cast<sint>(Desktop::powerSource())],
                            level < 0.0_sd ? "none"_s : String::format("{}%"_s, static_cast<slong>(level * 100.0_sd))));
   }

   static String networkText() {
      if (!Desktop::supportsNetworkStatus()) {
         return("Network: not reported here"_s);
      }
      const String states[] = { "unknown"_s, "offline"_s, "local network only"_s, "online"_s };

      return(String::format("Network: {}{}"_s, states[static_cast<sint>(Desktop::networkStatus())],
                            Desktop::isNetworkMetered() ? ", metered"_s : String::EMPTY));
   }

   static SafePointer<Component> mediaSection(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     section   = SafePointer<Column>::create(6.0_sd);
      SafePointer<WrapLayout> row       = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<Label>      heard     = SafePointer<Label>::create("Media keys: none pressed yet"_s);
      WeakPointer<Label>      heardLine = heard;

      MediaSession::setCommandHandler(Function<void(MediaCommand)>([heardLine](MediaCommand command) {
            const String names[]    = { "PLAY"_s, "PAUSE"_s, "TOGGLE_PLAY_PAUSE"_s, "STOP"_s, "NEXT"_s, "PREVIOUS"_s };
            SafePointer<Label> line = heardLine.lock();

            if (line) {
               line->setText("Media keys: last was "_s + names[static_cast<sint>(command)]);
            }
            // A real player would play or pause here; the panel follows what it is told.
            if (command == MediaCommand::PLAY) {
               MediaSession::setPlaybackState(MediaPlaybackState::PLAYING);
            } else if (command == MediaCommand::PAUSE || command == MediaCommand::STOP) {
               MediaSession::setPlaybackState(MediaPlaybackState::PAUSED);
            }
         }));
      row->addChild(button(shell, "Play a track"_s, []() mutable {
            if (!MediaSession::isSupported()) {
               return("MediaSession::isSupported() is false here"_s);
            }
            MediaSession::setNowPlaying("Clair de lune"_s, "Claude Debussy"_s, "Suite bergamasque"_s);
            MediaSession::setPlaybackState(MediaPlaybackState::PLAYING);
            return("playing -- open the system's media controls (the quick settings or the top bar's calendar), "
                   "or press the keyboard's media keys"_s);
         }));
      row->addChild(button(shell, "Pause"_s, []() mutable {
            MediaSession::setPlaybackState(MediaPlaybackState::PAUSED);
            return("paused"_s);
         }));
      row->addChild(button(shell, "Leave the media panel"_s, []() mutable {
            MediaSession::clear();
            return("left the system's media controls"_s);
         }));
      section->addChild(row);
      section->addChild(heard);
      return(section);
   }

   static SafePointer<Component> windowSection(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     section  = SafePointer<Column>::create(6.0_sd);
      SafePointer<WrapLayout> backdrop = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> share    = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> preview  = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<sint>       track    = SafePointer<sint>::create(1_si);

      backdrop->addChild(backdropButton(shell, "Mica"_s, WindowBackdrop::MATERIAL));
      backdrop->addChild(backdropButton(shell, "Acrylic"_s, WindowBackdrop::TRANSLUCENT));
      backdrop->addChild(backdropButton(shell, "No backdrop"_s, WindowBackdrop::NONE));
      share->addChild(button(shell, "Share text and a link"_s, [shell]() mutable {
            if (!Desktop::supportsShare()) {
               return("Desktop::supportsShare() is false here"_s);
            }
            Desktop::share(shell->window(), ShareRequest().withTitle("Srishti"_s)
                           .withText("Shared from the desktop gaps playground"_s)
                           .withUri("https://example.com/srishti"_s));
            return("share sheet opened"_s);
         }));
      share->addChild(button(shell, "Share a file"_s, [shell]() mutable {
            if (!Desktop::supportsShare()) {
               return("Desktop::supportsShare() is false here"_s);
            }
            const File document(System::getProperty("user.home"_s), "srishti-represented.txt"_s);

            (void)document.createNewFile();
            Desktop::share(shell->window(), ShareRequest().withTitle("A text file"_s)
                           .withFiles(Array<File>::of(document)));
            return("share sheet opened with "_s + document.getAbsolutePath());
         }));
      preview->addChild(button(shell, "Buttons under the taskbar preview"_s, [shell, track]() mutable {
            Window window = shell->window();

            if (!window.supportsTaskbarButtons()) {
               return("Window::supportsTaskbarButtons() is false here: only Windows puts buttons under a preview. "
                      "The Dock menu on the Integration tab is what a Linux or macOS dock offers instead"_s);
            }
            WeakPointer<SrishtiWindow> owner = shell;
            const Function<void(sint)> step([owner, track](sint by) mutable {
               SafePointer<SrishtiWindow> held = owner.lock();

               track.get() += by;
               if (held) {
                  held->setStatusText(String::format("taskbar preview button: track {}"_s, track.get()));
               }
            });

            auto onPrevious = Function<void()>([step]() mutable {
               Function<void(sint)> moved = step;

               moved.apply(-1_si);
            });
            auto onNext = Function<void()>([step]() mutable {
               Function<void(sint)> moved = step;

               moved.apply(1_si);
            });

            window.setTaskbarButtons(Array<TaskbarButton>::of(
                                        TaskbarButton(glyph(0_si), "Previous track"_s, onPrevious),
                                        TaskbarButton(glyph(1_si), "Next track"_s, onNext)));
            return("hover over the task bar button: Previous and Next sit under the preview"_s);
         }));
      // The window does not exist while the tab is built, so ask once it is open.
      SafePointer<Label> backdropNote = SafePointer<Label>::create("Backdrop here: show the window to find out."_s);

      WeakPointer<Label>         noteLine = backdropNote;
      WeakPointer<SrishtiWindow> owner    = shell;

      EventQueue::current().invokeLater(Function<void()>([noteLine, owner]() mutable {
            SafePointer<Label>         line   = noteLine.lock();
            SafePointer<SrishtiWindow> window = owner.lock();

            if (line && window && !window->window().isNull()) {
               line->setText(String::format("Backdrop here: {}."_s, window->window().supportsBackdrop() ?
                                            "supported (the system's material on Windows and macOS, "
                                            "drawn from the wallpaper on Linux)"_s :
                                            "not supported"_s));
            }
         }));
      section->addChild(note("With a backdrop, the window's background is the material and the cards and controls "
                             "stay opaque over it."_s));
      section->addChild(backdropNote);
      section->addChild(backdrop);
      section->addChild(share);
      section->addChild(preview);
      return(section);
   }

   static SafePointer<Component> backdropButton(SafePointer<SrishtiWindow> shell, const String& caption,
                                                WindowBackdrop value) {
      return(button(shell, caption, [shell, caption, value]() mutable {
            shell->window().setBackdrop(value);
            // Named as the button names it: the enumerator's number told the reader nothing.
            return (String::format("backdrop: {} -- supportsBackdrop(): {}"_s, caption,
                                   shell->window().supportsBackdrop()));
         }));
   }

   /// A 16-point triangle pair from 32 pixels a side: 0 points back, 1 points forward.
   static Image glyph(sint direction) {
      const sint           side = 32_si;
      DynamicArray<subyte> pixels(side * side * 4_si);

      for (sint y = 0_si; y < side; ++y) {
         for (sint x = 0_si; x < side; ++x) {
            const sint  across = direction == 1_si ? x : side - 1_si - x;
            const sint  offset = across < 16_si ? across - 4_si : across - 16_si;
            const sint  height = Math::abs(y - 16_si);
            const sbool inked  = offset >= 0_si && offset < 12_si && height <= 12_si - offset;

            // A mid blue, which reads on the light preview and the dark one alike; white vanished on the light.
            pixels.add(subyte(0x1e));
            pixels.add(subyte(0x78));
            pixels.add(subyte(0xd7));
            pixels.add(subyte(inked ? 0xff : 0x00));
         }
      }
      return(Image(Bitmap(side, side, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray()), 2.0_sd));
   }

   // ---- Helpers ---------------------------------------------------------------------------------------

   /**
    * @brief Runs @p wait on a worker -- it waits on a future, which the UI thread must never do -- and runs on the
    * UI thread the step it answers; a failure is written to the status bar.
    */
   /** @brief The first number n for which neither note-n.txt nor folder-n is in @p folder yet. */
   static sint nextFree(const File& folder) {
      sint number = 1_si;

      while (File(folder, String::format("note-{}.txt"_s, number)).exists() ||
             File(folder, String::format("folder-{}"_s, number)).exists()) {
         number += 1_si;
      }
      return(number);
   }

   static void onWorker(SafePointer<SrishtiWindow> shell, Function<Function<void()>()> wait) {
      EventQueue          owner   = EventQueue::current();
      SafePointer<Thread> waiting = Thread::of([shell, wait, owner]() mutable {
            Function<void()> step;

            try {
               step = wait.apply();
            } catch (const Throwable& failure) {
               const String said = failure.getMessage();

               step = Function<void()>([shell, said]() mutable {
                  shell->setStatusText("failed: "_s + said);
               });
            }
            owner.invokeLater(step);
         });

      waiting->start();
      waiting->detach();
   }

   /** @brief A button whose action returns the line the status bar shows. */
   static SafePointer<Component> button(SafePointer<SrishtiWindow> shell, const String& caption,
                                        Function<String()> act) {
      SafePointer<Button>        made = SafePointer<Button>::create(caption);
      WeakPointer<SrishtiWindow> weak = shell;

      (void)made->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [weak, act](SafePointer<Event>) mutable {
            String said = String::EMPTY;

            // A failure is shown where the reader is looking, not only on the console.
            try {
               said = act.apply();
            } catch (const Throwable& failure) {
               said = "failed: "_s + failure.toString();
            }
            SafePointer<SrishtiWindow> held = weak.lock();

            if (held && !said.isEmpty()) {
               held->setStatusText(said);
            }
         }));
      // At its own width, from the leading edge: a button placed straight in a column was stretched across the
      // whole page, unlike every button beside it in a row.
      made->setLayoutParameters(made->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                       LayoutParameters::Alignment::CENTER));
      return(made);
   }

   /** @brief Runs @p task on the UI thread after @p millis. */
   static void later(slong millis, Function<void()> task) {
      EventQueue          owner  = EventQueue::current();
      SafePointer<Thread> waiter = Thread::of([millis, task, owner]() mutable {
            Thread::sleep(millis);
            owner.invokeLater(task);
         });

      waiter->start();
      waiter->detach();
   }

   /** @brief @p content over a bordered plate of @p width by @p height, which gives it that size. */
   static SafePointer<Component> framed(SafePointer<Component> content, sdouble width, sdouble height) {
      SafePointer<Stack> holder = SafePointer<Stack>::create();

      holder->addChild(SafePointer<Plate>::create(width, height, false));
      holder->addChild(content);
      return(holder);
   }

   static SafePointer<Column> page() {
      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      return(body);
   }

   static SafePointer<Component> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   /** @brief @p page in a column, which keeps its margin, inside a vertical scroll view. */
   static SafePointer<Component> inset(SafePointer<Component> page) {
      SafePointer<Column> holder = SafePointer<Column>::create(0.0_sd);

      holder->addChild(page);
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(SafePointer<Component>(holder));

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroll));
   }

   /** @brief A note in the secondary tone, wrapped to the page's width. */
   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      label->setOverflow(Label::Overflow::WRAP);
      return(SafePointer<Component>(label));
   }

   /// The APNG the Animated images tab decodes from bytes. Written by Pillow: three 24x20 RGBA frames shown 40, 80
   /// and 5 ms, looping forever.
   static String sampleApng() {
      return(
         "iVBORw0KGgoAAAANSUhEUgAAABgAAAAUCAYAAACXtf2DAAAACGFjVEwAAAADAAAAAM7tusAAAAAaZmNUTAAAAAAAAAAYAAAAFAAA"
         "AAAAAAAAAAEAGQAA/vuq6gAAAI1JREFUeJy10NsOwiAQRdFDHatSbGs1/v+faqbRUIoYYIaHFS4PbMAAeFkArRAcAJhmyAe6JigM"
         "HNRRHCBV9DtwVEPpQK+C/gdOYhmBs0hm4FKtIGCrFAaGYhUBV6QycM3wXEdBYEx4BGthYNq5R3sKgflj2cw9pcAtSSHAN+fDeIwJ"
         "A/zn3xfwgbwOvQFVow/QMR9FDgAAABpmY1RMAAAAAQAAABgAAAAUAAAAAAAAAAAAAgAZAAAiKDruAAAAkWZkQVQAAAACeJy10NES"
         "giAQheGDbmKkmUbTK/T+T9gwlUkoCbtcfAN7wz+sekAPBrClEDoAUMXQN1AVQX6gFkdhgETReuAghrYDjQiKBzTbjkDLsjNwzJYQ"
         "MFkSA6dkGYEuwT030P9xm++MwHmD9WZmYFiYfuYXgcAFwPg+QwKBMYoZcGv5/MDdQ4Ircg9eA0/8thDhJ/t7RgAAABpmY1RMAAAA"
         "AwAAABgAAAAUAAAAAAAAAAAAAQDIAAAEVczQAAAAmGZkQVQAAAAEeJy10dcSgyAQheFjsoklxpbR5/L9X0Zn0yxYgF0uvqFc8A8Q"
         "9SiGDEAohBwAomBoClyCoGXgqo7MAKmi7cBNDe0H7iroOBCLWQQSEctA6s0hkHlxDDyceQRyS9179Aw8T7T/uSBQbHgZe8JAOdOs"
         "1h8KgQpA/R1NCoH6kDDAz/K7Ac9NggB/6PyJ+EDeWxoBM0cQN+7yHNsAAAAASUVORK5CYII="_s);
   }
};
} // namespace com::example::ui::windows

SRISHTI_MAIN(com::example::ui::windows::DesktopGapsPlayground)
