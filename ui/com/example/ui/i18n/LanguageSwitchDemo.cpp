// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the built-in strings in another language -- French, Telugu,
// Chinese, Japanese, and the right-to-left Urdu, Arabic and Hebrew --
// switched while the window is open. In the right-to-left languages the
// layout mirrors along with the text; RightToLeftDemo shows that on its own.
//
// Every caption, tooltip and menu entry the UI module shows a reader comes
// through UiStrings::of, which answers the application's translation when it
// has one and the module's own English otherwise. A translation is a
// util::ResourceBundle holding the keys it knows -- here ListedStrings, a ListResourceBundle
// subclass written in code -- and it may hold any subset: what it lacks falls
// back to English, visibly, so an untranslated key is a gap to fill rather than
// a broken screen. Installing one through UiStrings::setProvider tells every
// open window, and the controls that read their captions once read them again.
#include "com/example/ui/i18n/ListedStrings.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Pair.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;
using namespace com::srishticpp::util;

namespace com::example::ui::i18n {

/** @brief Switches the module's built-in strings between languages while the window stays open. */
class LanguageSwitchDemo {
public:
   static void main(sunused const Array<String>& args) {
      // One provider for every language: it answers the bundle for the
      // locale it is asked about, so a pick in the combo below is a single
      // setLocale() -- one broadcast, the strings and the locale changing
      // together. English is installed as the locale at start, so the
      // window opens exactly as "English" in the combo says, whatever the
      // machine's own language.
      UiStrings::setProvider(Function<SafePointer<ResourceBundle>(Locale)>([](Locale wanted) {
            return(bundleFor(wanted));
         }));
      UiStrings::setLocale(Locale::ENGLISH());

      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create(UiStrings::of("demo.title"_s));

      shell->setSubtitle(UiStrings::of("demo.subtitle"_s));

      SafePointer<Label>             languageLabel = SafePointer<Label>::create(UiStrings::of("demo.language"_s));
      SafePointer<ComboBox<String> > languages     = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("English"_s, u8"Français"_s, u8"తెలుగు"_s,
                                                              u8"中文"_s, u8"日本語"_s, u8"اردو"_s,
                                                              u8"العربية"_s, u8"עברית"_s))));

      languages->selectIndex(0_si);

      // What the module shows: a text area with the find bar over it, a
      // date-time picker, and a button that opens a message dialog. None of
      // them is told about the language; each reads its captions again when
      // UiStrings tells every window.
      SafePointer<TextArea> area = SafePointer<TextArea>::create(UiStrings::of("demo.text"_s));
      SafePointer<FindBar>  bar  = SafePointer<FindBar>::create();

      bar->setTarget(area.getPointer(), SafePointer<Component>(area));
      area->setLayoutParameters(area->layoutParameters().withGrow(1.0_sd));

      SafePointer<DateTimePicker> picker  = SafePointer<DateTimePicker>::create();
      SafePointer<Button>         message = SafePointer<Button>::create(UiStrings::of("demo.message"_s));

      // Every listener below holds the window weakly: the button sits in the
      // window, and the locale listener lives as long as the process, so a
      // strong capture would keep the window and all it holds forever.
      WeakPointer<SrishtiWindow> weakShell(shell);

      (void)message->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([weakShell](SafePointer<Event>) mutable {
            SafePointer<SrishtiWindow> owner = weakShell.lock();

            if (!owner) {
               return;
            }
            // The title and the kind word come from keys and follow a switch
            // made while the dialog is open; the body is the application's
            // and is shown as given.
            // An empty title asks for the module's own.
            MessageDialog dialog(MessageType::INFORMATION, String::EMPTY,
                                 UiStrings::of("demo.body"_s), Array<String>(),
                                 Array<MessageDialogButton>::of(MessageDialogButton::OK,
                                                                MessageDialogButton::CANCEL));

            (void)dialog.show(owner->window());
         }));

      // Picking a language is one setLocale(); the provider answers its bundle. A
      // combo box says its pick changed with VALUE_CHANGED: the value is the
      // item picked.
      // The demo's own two captions are re-read in the listener, which runs
      // after every window was told.
      // Held weakly: the combo keeps its listeners, and one holding the
      // combo would keep the combo alive for ever.
      WeakPointer<ComboBox<String> > weakLanguages(languages);

      (void)languages->addEventListener(EventType::VALUE_CHANGED,
                                        Function<void(SafePointer<Event>)>(
                                           [weakLanguages](SafePointer<Event>) mutable {
            SafePointer<ComboBox<String> > combo = weakLanguages.lock();

            if (!combo) {
               return;
            }
            const Optional<String> picked = combo->selectedItem();

            if (!picked.isPresent()) {
               return;
            }
            const Array<String> names = Array<String>::of("English"_s, u8"Français"_s, u8"తెలుగు"_s, u8"中文"_s,
                                                          u8"日本語"_s, u8"اردو"_s, u8"العربية"_s, u8"עברית"_s);
            const Array<Locale> locales = Array<Locale>::of(Locale::ENGLISH(), Locale("fr"_s), Locale("te"_s),
                                                            Locale::SIMPLIFIED_CHINESE(), Locale("ja"_s),
                                                            Locale("ur"_s), Locale("ar"_s), Locale("he"_s));

            for (sint i = 0_si; i < names.length(); ++i) {
               if (picked.get().equals(names[i])) {
                  UiStrings::setLocale(locales[i]);
               }
            }
         }));
      // The starting text is the demo's own words: it follows the language
      // for as long as the reader has not typed in the area. A flag rather
      // than a comparison of texts: the demo's own setText says so first.
      SafePointer<sbool> typed   = SafePointer<sbool>::create(false);
      SafePointer<sbool> writing = SafePointer<sbool>::create(false);

      (void)area->addEventListener(EventType::VALUE_CHANGED,
                                   Function<void(SafePointer<Event>)>([typed, writing](SafePointer<Event>) mutable {
            if (!writing.get()) {
               typed.get() = true;
            }
         }));

      // One listener for the process: installing another replaces it.
      WeakPointer<Label>    weakLabel(languageLabel);
      WeakPointer<Button>   weakMessage(message);
      WeakPointer<TextArea> weakArea(area);

      UiStrings::setLocaleListener(Function<void()>([weakLabel, weakMessage, weakShell, weakArea, typed,
                                                     writing]() mutable {
            SafePointer<Label>         label  = weakLabel.lock();
            SafePointer<Button>        button = weakMessage.lock();
            SafePointer<SrishtiWindow> owner  = weakShell.lock();
            SafePointer<TextArea>      text   = weakArea.lock();

            if (!label || !button || !owner || !text) {
               return; // the window has gone
            }
            label->setText(UiStrings::of("demo.language"_s));
            owner->setTitle(UiStrings::of("demo.title"_s));
            owner->setSubtitle(UiStrings::of("demo.subtitle"_s));
            if (!typed.get()) {
               writing.get() = true;
               text->setText(UiStrings::of("demo.text"_s));
               writing.get() = false;
            }
            button->setText(UiStrings::of("demo.message"_s));
            owner->setStatusText(themeLine(owner->themeMode())); // the mode in force, not a fixed one
         }));

      SafePointer<Row> choice = SafePointer<Row>::create(8.0_sd);

      choice->addChild(languageLabel);
      choice->addChild(languages);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(14.0_sd)).withGrow(1.0_sd));
      body->addChild(choice);
      body->addChild(bar);
      body->addChild(area);
      body->addChild(picker);
      body->addChild(message);
      shell->setContent(body);
      // The status line names the theme in force, and follows it when the
      // reader picks another from the title bar's theme menu.
      shell->setStatusText(themeLine(shell->themeMode()));
      shell->setAppearanceListener(Function<void(SrishtiAppearance)>([weakShell](SrishtiAppearance) mutable {
            SafePointer<SrishtiWindow> owner = weakShell.lock();

            if (owner) {
               owner->setStatusText(themeLine(owner->themeMode()));
            }
         }));
      shell->setCentredBounds(720.0_sd, 640.0_sd);
      shell->open();
   }

private:
   /** @brief One key and its text. */
   static Pair<String, String> entry(const String& key, const String& value) {
      return(Pair<String, String>(key, value));
   }

   /** @brief The demo's own captions, in English; the module's English is built in. */
   static SafePointer<ResourceBundle> english() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"Language switch"_s));
      pairs.add(entry("demo.subtitle"_s, u8"the built-in strings, in the language picked below"_s));
      pairs.add(entry("demo.language"_s, "Language"_s));
      pairs.add(entry("demo.message"_s, "Show a message"_s));
      pairs.add(entry("demo.text"_s, "Type here, then search with the bar above."_s));
      pairs.add(entry("demo.body"_s, "The buttons below are the module's own, and follow the language."_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief French for the keys it knows; "find.*" is left out on purpose, and shows in English. */
   static SafePointer<ResourceBundle> french() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"Changement de langue"_s));
      pairs.add(entry("demo.subtitle"_s, u8"les textes intégrés, dans la langue choisie ci-dessous"_s));
      pairs.add(entry("demo.language"_s, "Langue"_s));
      pairs.add(entry("demo.message"_s, "Afficher un message"_s));
      pairs.add(entry("demo.text"_s, u8"Tapez ici, puis cherchez avec la barre ci-dessus."_s));
      pairs.add(entry("demo.body"_s, u8"Les boutons ci-dessous sont ceux du module et suivent la langue."_s));
      pairs.add(entry("dialog.ok"_s, "D'accord"_s));
      pairs.add(entry("dialog.cancel"_s, "Annuler"_s));
      pairs.add(entry("dialog.close"_s, "Fermer"_s));
      pairs.add(entry("message.title"_s, "Message"_s));
      pairs.add(entry("message.kind.information"_s, "Information"_s));
      pairs.add(entry("edit.undo"_s, u8"Annuler la frappe"_s));
      pairs.add(entry("edit.redo"_s, u8"Rétablir"_s));
      pairs.add(entry("edit.cut"_s, "Couper"_s));
      pairs.add(entry("edit.copy"_s, "Copier"_s));
      pairs.add(entry("edit.paste"_s, "Coller"_s));
      pairs.add(entry("edit.selectAll"_s, u8"Tout sélectionner"_s));
      pairs.add(entry("edit.wrapLongLines"_s, "Renvoyer les lignes longues"_s));
      pairs.add(entry("dateTime.time"_s, "Heure"_s));
      pairs.add(entry("dateTime.timeZone"_s, "Fuseau horaire"_s));
      pairs.add(entry("dateTime.today"_s, "Aujourd'hui"_s));
      pairs.add(entry("dateTime.apply"_s, "Appliquer"_s));
      pairs.add(entry("window.theme.caption"_s, u8"Thème : {0}"_s));
      pairs.add(entry("window.theme.light"_s, "Clair"_s));
      pairs.add(entry("window.theme.dark"_s, "Sombre"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"Contraste élevé"_s));
      pairs.add(entry("window.theme.system"_s, u8"Système"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Telugu for the keys it knows, the find bar included. */
   static SafePointer<ResourceBundle> telugu() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"భాష మార్పు"_s));
      pairs.add(entry("demo.subtitle"_s, u8"అంతర్నిర్మిత పదాలు, క్రింద ఎంచుకున్న భాషలో"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"పొడవైన పంక్తులను చుట్టు"_s));
      pairs.add(entry("demo.language"_s, u8"భాష"_s));
      pairs.add(entry("demo.message"_s, u8"సందేశం చూపించు"_s));
      pairs.add(entry("demo.text"_s, u8"ఇక్కడ టైప్ చేసి, పై పట్టీతో వెతకండి."_s));
      pairs.add(entry("demo.body"_s, u8"క్రింది బటన్లు మాడ్యూల్ వే, భాషను అనుసరిస్తాయి."_s));
      pairs.add(entry("dialog.ok"_s, u8"సరే"_s));
      pairs.add(entry("dialog.cancel"_s, u8"రద్దు"_s));
      pairs.add(entry("dialog.close"_s, u8"మూసివేయి"_s));
      pairs.add(entry("message.title"_s, u8"సందేశం"_s));
      pairs.add(entry("message.kind.information"_s, u8"సమాచారం"_s));
      pairs.add(entry("edit.undo"_s, u8"రద్దు చేయి"_s));
      pairs.add(entry("edit.redo"_s, u8"మళ్ళీ చేయి"_s));
      pairs.add(entry("edit.cut"_s, u8"కత్తిరించు"_s));
      pairs.add(entry("edit.copy"_s, u8"కాపీ"_s));
      pairs.add(entry("edit.paste"_s, u8"అతికించు"_s));
      pairs.add(entry("edit.selectAll"_s, u8"అన్నీ ఎంచుకో"_s));
      pairs.add(entry("find.placeholder"_s, u8"వెతుకు"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"మార్చు"_s));
      pairs.add(entry("find.noResults"_s, u8"ఫలితాలు లేవు"_s));
      pairs.add(entry("find.count"_s, u8"{1}లో {0}"_s));
      pairs.add(entry("find.matchCase"_s, u8"అక్షర స్థాయి సరిపోల్చు"_s));
      pairs.add(entry("dateTime.time"_s, u8"సమయం"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"సమయ మండలం"_s));
      pairs.add(entry("dateTime.today"_s, u8"ఈరోజు"_s));
      pairs.add(entry("dateTime.apply"_s, u8"వర్తించు"_s));
      pairs.add(entry("window.theme.caption"_s, u8"థీమ్: {0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"వెలుతురు"_s));
      pairs.add(entry("window.theme.dark"_s, u8"చీకటి"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"అధిక వ్యత్యాసం"_s));
      pairs.add(entry("window.theme.system"_s, u8"సిస్టమ్"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Simplified Chinese for the keys it knows. */
   static SafePointer<ResourceBundle> chinese() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"切换语言"_s));
      pairs.add(entry("demo.subtitle"_s, u8"内置文字，以下方所选语言显示"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"自动换行"_s));
      pairs.add(entry("demo.language"_s, u8"语言"_s));
      pairs.add(entry("demo.message"_s, u8"显示消息"_s));
      pairs.add(entry("demo.text"_s, u8"在此输入，然后用上方的搜索栏查找。"_s));
      pairs.add(entry("demo.body"_s, u8"下面的按钮属于模块本身，会随语言切换。"_s));
      pairs.add(entry("dialog.ok"_s, u8"确定"_s));
      pairs.add(entry("dialog.cancel"_s, u8"取消"_s));
      pairs.add(entry("dialog.close"_s, u8"关闭"_s));
      pairs.add(entry("message.title"_s, u8"消息"_s));
      pairs.add(entry("message.kind.information"_s, u8"信息"_s));
      pairs.add(entry("edit.undo"_s, u8"撤销"_s));
      pairs.add(entry("edit.redo"_s, u8"重做"_s));
      pairs.add(entry("edit.cut"_s, u8"剪切"_s));
      pairs.add(entry("edit.copy"_s, u8"复制"_s));
      pairs.add(entry("edit.paste"_s, u8"粘贴"_s));
      pairs.add(entry("edit.selectAll"_s, u8"全选"_s));
      pairs.add(entry("find.placeholder"_s, u8"查找"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"替换"_s));
      pairs.add(entry("find.noResults"_s, u8"无结果"_s));
      pairs.add(entry("find.count"_s, u8"第 {0} 个，共 {1} 个"_s));
      pairs.add(entry("find.matchCase"_s, u8"区分大小写"_s));
      pairs.add(entry("dateTime.time"_s, u8"时间"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"时区"_s));
      pairs.add(entry("dateTime.today"_s, u8"今天"_s));
      pairs.add(entry("dateTime.apply"_s, u8"应用"_s));
      pairs.add(entry("window.theme.caption"_s, u8"主题：{0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"浅色"_s));
      pairs.add(entry("window.theme.dark"_s, u8"深色"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"高对比度"_s));
      pairs.add(entry("window.theme.system"_s, u8"跟随系统"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Japanese for the keys it knows. */
   static SafePointer<ResourceBundle> japanese() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"言語の切り替え"_s));
      pairs.add(entry("demo.subtitle"_s, u8"組み込みの文字列を、下で選んだ言語で表示"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"長い行を折り返す"_s));
      pairs.add(entry("demo.language"_s, u8"言語"_s));
      pairs.add(entry("demo.message"_s, u8"メッセージを表示"_s));
      pairs.add(entry("demo.text"_s, u8"ここに入力して、上の検索バーで探してください。"_s));
      pairs.add(entry("demo.body"_s, u8"下のボタンはモジュール自身のもので、言語に合わせて変わります。"_s));
      pairs.add(entry("dialog.ok"_s, u8"OK"_s));
      pairs.add(entry("dialog.cancel"_s, u8"キャンセル"_s));
      pairs.add(entry("dialog.close"_s, u8"閉じる"_s));
      pairs.add(entry("message.title"_s, u8"メッセージ"_s));
      pairs.add(entry("message.kind.information"_s, u8"情報"_s));
      pairs.add(entry("edit.undo"_s, u8"取り消す"_s));
      pairs.add(entry("edit.redo"_s, u8"やり直す"_s));
      pairs.add(entry("edit.cut"_s, u8"切り取り"_s));
      pairs.add(entry("edit.copy"_s, u8"コピー"_s));
      pairs.add(entry("edit.paste"_s, u8"貼り付け"_s));
      pairs.add(entry("edit.selectAll"_s, u8"すべて選択"_s));
      pairs.add(entry("find.placeholder"_s, u8"検索"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"置換"_s));
      pairs.add(entry("find.noResults"_s, u8"結果なし"_s));
      pairs.add(entry("find.count"_s, u8"{1} 件中 {0} 件目"_s));
      pairs.add(entry("find.matchCase"_s, u8"大文字と小文字を区別"_s));
      pairs.add(entry("dateTime.time"_s, u8"時刻"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"タイムゾーン"_s));
      pairs.add(entry("dateTime.today"_s, u8"今日"_s));
      pairs.add(entry("dateTime.apply"_s, u8"適用"_s));
      pairs.add(entry("window.theme.caption"_s, u8"テーマ：{0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"ライト"_s));
      pairs.add(entry("window.theme.dark"_s, u8"ダーク"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"ハイコントラスト"_s));
      pairs.add(entry("window.theme.system"_s, u8"システム"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Urdu for the keys it knows. The text reads right to left; the layout stays left to right. */
   static SafePointer<ResourceBundle> urdu() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"زبان کی تبدیلی"_s));
      pairs.add(entry("demo.subtitle"_s, u8"اندرونی عبارات، نیچے چنی گئی زبان میں"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"لمبی سطریں لپیٹیں"_s));
      pairs.add(entry("demo.language"_s, u8"زبان"_s));
      pairs.add(entry("demo.message"_s, u8"پیغام دکھائیں"_s));
      pairs.add(entry("demo.text"_s, u8"یہاں لکھیں، پھر اوپر والی پٹی سے تلاش کریں۔"_s));
      pairs.add(entry("demo.body"_s, u8"نیچے والے بٹن ماڈیول کے اپنے ہیں اور زبان کے ساتھ بدلتے ہیں۔"_s));
      pairs.add(entry("dialog.ok"_s, u8"ٹھیک ہے"_s));
      pairs.add(entry("dialog.cancel"_s, u8"منسوخ کریں"_s));
      pairs.add(entry("dialog.close"_s, u8"بند کریں"_s));
      pairs.add(entry("message.title"_s, u8"پیغام"_s));
      pairs.add(entry("message.kind.information"_s, u8"معلومات"_s));
      pairs.add(entry("edit.undo"_s, u8"واپس لیں"_s));
      pairs.add(entry("edit.redo"_s, u8"دوبارہ کریں"_s));
      pairs.add(entry("edit.cut"_s, u8"کاٹیں"_s));
      pairs.add(entry("edit.copy"_s, u8"نقل کریں"_s));
      pairs.add(entry("edit.paste"_s, u8"چسپاں کریں"_s));
      pairs.add(entry("edit.selectAll"_s, u8"سب منتخب کریں"_s));
      pairs.add(entry("find.placeholder"_s, u8"تلاش"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"تبدیل کریں"_s));
      pairs.add(entry("find.noResults"_s, u8"کوئی نتیجہ نہیں"_s));
      pairs.add(entry("find.count"_s, u8"{1} میں سے {0}"_s));
      pairs.add(entry("find.matchCase"_s, u8"حروف کی شکل ملائیں"_s));
      pairs.add(entry("dateTime.time"_s, u8"وقت"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"ٹائم زون"_s));
      pairs.add(entry("dateTime.today"_s, u8"آج"_s));
      pairs.add(entry("dateTime.apply"_s, u8"لاگو کریں"_s));
      pairs.add(entry("window.theme.caption"_s, u8"تھیم: {0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"ہلکا"_s));
      pairs.add(entry("window.theme.dark"_s, u8"گہرا"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"زیادہ تضاد"_s));
      pairs.add(entry("window.theme.system"_s, u8"سسٹم"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Arabic for the keys it knows. Right to left: the text reads that way; the layout does not mirror yet. */
   static SafePointer<ResourceBundle> arabic() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"تبديل اللغة"_s));
      pairs.add(entry("demo.subtitle"_s, u8"النصوص المضمنة، باللغة المختارة أدناه"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"التفاف الأسطر الطويلة"_s));
      pairs.add(entry("demo.language"_s, u8"اللغة"_s));
      pairs.add(entry("demo.message"_s, u8"عرض رسالة"_s));
      pairs.add(entry("demo.text"_s, u8"اكتب هنا، ثم ابحث باستخدام الشريط أعلاه."_s));
      pairs.add(entry("demo.body"_s, u8"الأزرار أدناه خاصة بالوحدة نفسها وتتبع اللغة."_s));
      pairs.add(entry("dialog.ok"_s, u8"موافق"_s));
      pairs.add(entry("dialog.cancel"_s, u8"إلغاء"_s));
      pairs.add(entry("dialog.close"_s, u8"إغلاق"_s));
      pairs.add(entry("message.title"_s, u8"رسالة"_s));
      pairs.add(entry("message.kind.information"_s, u8"معلومات"_s));
      pairs.add(entry("edit.undo"_s, u8"تراجع"_s));
      pairs.add(entry("edit.redo"_s, u8"إعادة"_s));
      pairs.add(entry("edit.cut"_s, u8"قص"_s));
      pairs.add(entry("edit.copy"_s, u8"نسخ"_s));
      pairs.add(entry("edit.paste"_s, u8"لصق"_s));
      pairs.add(entry("edit.selectAll"_s, u8"تحديد الكل"_s));
      pairs.add(entry("find.placeholder"_s, u8"بحث"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"استبدال"_s));
      pairs.add(entry("find.noResults"_s, u8"لا توجد نتائج"_s));
      pairs.add(entry("find.count"_s, u8"{0} من {1}"_s));
      pairs.add(entry("find.matchCase"_s, u8"مطابقة حالة الأحرف"_s));
      pairs.add(entry("dateTime.time"_s, u8"الوقت"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"المنطقة الزمنية"_s));
      pairs.add(entry("dateTime.today"_s, u8"اليوم"_s));
      pairs.add(entry("dateTime.apply"_s, u8"تطبيق"_s));
      pairs.add(entry("window.theme.caption"_s, u8"السمة: {0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"فاتح"_s));
      pairs.add(entry("window.theme.dark"_s, u8"داكن"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"تباين عالٍ"_s));
      pairs.add(entry("window.theme.system"_s, u8"النظام"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief Hebrew for the keys it knows. Right to left: the text reads that way; the layout does not mirror yet. */
   static SafePointer<ResourceBundle> hebrew() {
      DynamicArray<Pair<String, String> > pairs;

      pairs.add(entry("demo.title"_s, u8"החלפת שפה"_s));
      pairs.add(entry("demo.subtitle"_s, u8"המחרוזות המובנות, בשפה שנבחרה למטה"_s));
      pairs.add(entry("edit.wrapLongLines"_s, u8"גלישת שורות ארוכות"_s));
      pairs.add(entry("demo.language"_s, u8"שפה"_s));
      pairs.add(entry("demo.message"_s, u8"הצג הודעה"_s));
      pairs.add(entry("demo.text"_s, u8"הקלידו כאן, ואז חפשו בעזרת הסרגל שלמעלה."_s));
      pairs.add(entry("demo.body"_s, u8"הכפתורים למטה שייכים למודול עצמו ומשתנים עם השפה."_s));
      pairs.add(entry("dialog.ok"_s, u8"אישור"_s));
      pairs.add(entry("dialog.cancel"_s, u8"ביטול"_s));
      pairs.add(entry("dialog.close"_s, u8"סגירה"_s));
      pairs.add(entry("message.title"_s, u8"הודעה"_s));
      pairs.add(entry("message.kind.information"_s, u8"מידע"_s));
      pairs.add(entry("edit.undo"_s, u8"ביטול פעולה"_s));
      pairs.add(entry("edit.redo"_s, u8"ביצוע חוזר"_s));
      pairs.add(entry("edit.cut"_s, u8"גזירה"_s));
      pairs.add(entry("edit.copy"_s, u8"העתקה"_s));
      pairs.add(entry("edit.paste"_s, u8"הדבקה"_s));
      pairs.add(entry("edit.selectAll"_s, u8"בחירת הכול"_s));
      pairs.add(entry("find.placeholder"_s, u8"חיפוש"_s));
      pairs.add(entry("find.replacePlaceholder"_s, u8"החלפה"_s));
      pairs.add(entry("find.noResults"_s, u8"אין תוצאות"_s));
      pairs.add(entry("find.count"_s, u8"{0} מתוך {1}"_s));
      pairs.add(entry("find.matchCase"_s, u8"התאמת רישיות"_s));
      pairs.add(entry("dateTime.time"_s, u8"שעה"_s));
      pairs.add(entry("dateTime.timeZone"_s, u8"אזור זמן"_s));
      pairs.add(entry("dateTime.today"_s, u8"היום"_s));
      pairs.add(entry("dateTime.apply"_s, u8"החלה"_s));
      pairs.add(entry("window.theme.caption"_s, u8"ערכת נושא: {0}"_s));
      pairs.add(entry("window.theme.light"_s, u8"בהיר"_s));
      pairs.add(entry("window.theme.dark"_s, u8"כהה"_s));
      pairs.add(entry("window.theme.highContrast"_s, u8"ניגודיות גבוהה"_s));
      pairs.add(entry("window.theme.system"_s, u8"מערכת"_s));
      return(SafePointer<ResourceBundle>(SafePointer<ListedStrings>::create(pairs.releaseAsArray())));
   }

   /** @brief The status line's words: "Theme: Dark", or whichever mode is in force, in the language in force. */
   static String themeLine(ThemeMode mode) {
      const String key = mode == ThemeMode::LIGHT ? "window.theme.light"_s :
                         mode == ThemeMode::DARK ? "window.theme.dark"_s :
                         mode == ThemeMode::HIGH_CONTRAST ? "window.theme.highContrast"_s :
                         "window.theme.system"_s;

      return(UiStrings::of("window.theme.caption"_s, UiStrings::of(key)));
   }

   /** The demo's bundle for a locale, by its language: English for any it does not have. */
   static SafePointer<ResourceBundle> bundleFor(Locale locale) {
      const String language = locale.getLanguage();

      if (language.equals("fr"_s)) {
         return(french());
      }
      if (language.equals("te"_s)) {
         return(telugu());
      }
      if (language.equals("zh"_s)) {
         return(chinese());
      }
      if (language.equals("ja"_s)) {
         return(japanese());
      }
      if (language.equals("ur"_s)) {
         return(urdu());
      }
      if (language.equals("ar"_s)) {
         return(arabic());
      }
      if (language.equals("he"_s) || language.equals("iw"_s)) {
         return(hebrew());
      }
      return(english());
   }
};
} // namespace com::example::ui::i18n

SRISHTI_UI_MAIN(com::example::ui::i18n::LanguageSwitchDemo)
