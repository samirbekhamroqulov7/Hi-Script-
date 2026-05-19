#include "LocalizationManager.h"
#include "..\Theme.h"
#include "..\Data\DatabaseManager.h"
#include "..\Util\JsonReader.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Globalization;
using namespace System::IO;
using namespace System::Text;
using namespace System::Threading;
using namespace System::Windows::Forms;

namespace HiScript {

    static String^ FullPathSafe(String^ path) {
        try { return Path::GetFullPath(path); }
        catch (...) { return path; }
    }

    static void AddLocaleCandidate(List<String^>^ candidates, String^ dir, String^ code) {
        if (String::IsNullOrEmpty(dir)) return;
        candidates->Add(FullPathSafe(Path::Combine(dir, code + ".json")));
    }

    static String^ ResolveLocaleFilePath(String^ configuredRoot, String^ code) {
        List<String^>^ candidates = gcnew List<String^>();
        AddLocaleCandidate(candidates, configuredRoot, code);

        String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;
        String^ currentDir = Directory::GetCurrentDirectory();
        AddLocaleCandidate(candidates, Path::Combine(baseDir, "Localization"), code);
        AddLocaleCandidate(candidates, Path::Combine(currentDir, "Localization"), code);
        AddLocaleCandidate(candidates, Path::Combine(currentDir, Path::Combine("HiScript", "Localization")), code);

        String^ up1 = FullPathSafe(Path::Combine(baseDir, ".."));
        String^ up2 = FullPathSafe(Path::Combine(up1, ".."));
        String^ up3 = FullPathSafe(Path::Combine(up2, ".."));
        AddLocaleCandidate(candidates, Path::Combine(up1, "Localization"), code);
        AddLocaleCandidate(candidates, Path::Combine(up2, Path::Combine("HiScript", "Localization")), code);
        AddLocaleCandidate(candidates, Path::Combine(up3, Path::Combine("HiScript", "Localization")), code);

        for each (String^ file in candidates) {
            if (!String::IsNullOrEmpty(file) && File::Exists(file)) return file;
        }
        return Path::Combine(configuredRoot, code + ".json");
    }

    void LocalizationManager::Initialize(String^ resourcesRoot) {
        _root = resourcesRoot;
        _strings = gcnew Dictionary<String^, String^>();
        _fallback = gcnew Dictionary<String^, String^>();
        _locales = gcnew Dictionary<String^, LocaleInfo^>();
        _registeredForms = gcnew List<Form^>();
        _retranslators = gcnew Dictionary<Form^, Action^>();

        RegisterBuiltInLocales();
        LoadLocaleFile("en", _fallback);
        LoadLocaleFile("en", _strings);
        _currentCode = "en";
    }

    bool LocalizationManager::SetLocale(String^ code) {
        if (_locales == nullptr || !_locales->ContainsKey(code)) {
            code = "en";
        }

        _currentCode = code;
        try {
            CultureInfo^ culture = gcnew CultureInfo(code);
            Thread::CurrentThread->CurrentUICulture = culture;
            CultureInfo::DefaultThreadCurrentUICulture = culture;
        } catch (...) {
            // Некоторые нейтральные коды могут отсутствовать в Windows — локализация JSON всё равно работает.
        }

        if (_strings == nullptr) _strings = gcnew Dictionary<String^, String^>();
        _strings->Clear();
        LoadLocaleFile(code, _strings);
        if (_strings->Count == 0 && code != "en") {
            LoadLocaleFile("en", _strings);
        }

        // Сохраняем выбор локали в настройках, чтобы при следующем запуске
        // был сразу выбран этот язык (иначе всё время сбрасывалось в ru/en).
        try {
            DatabaseManager::SetSetting("ui.locale", code);
        } catch (...) { /* не критично */ }

        // Обновляем все зарегистрированные формы: сначала вызываем переводчик
        // (если форма его зарегистрировала через RegisterForm(form, action)),
        // затем применяем шрифт/RTL/Tag-обновление.
        UpdateAllForms();

        // Глобальное событие для всех, кто подписан без RegisterForm.
        RaiseLocaleChanged(code);

        return code == "en" || _locales->ContainsKey(code);
    }

    String^ LocalizationManager::T(String^ key) {
        if (_strings == nullptr) return key;
        if (_strings->ContainsKey(key)) return _strings[key];
        if (_fallback != nullptr && _fallback->ContainsKey(key)) return _fallback[key];
        return key;
    }

    String^ LocalizationManager::T(String^ key, ... array<Object^>^ args) {
        String^ text = T(key);
        if (args == nullptr || args->Length == 0) return text;
        return String::Format(text, args);
    }

    String^ LocalizationManager::CurrentCode::get() {
        return _currentCode;
    }

    LocaleInfo^ LocalizationManager::Current::get() {
        if (_locales == nullptr || !_locales->ContainsKey(_currentCode)) {
            return _locales["en"];
        }
        return _locales[_currentCode];
    }

    static array<String^>^ SupportedLocaleCodes() {
        return gcnew array<String^> {
            "en", "zh-CN", "hi", "es", "fr", "ar", "bn", "pt-BR", "ru", "ur",
            "uz", "ky", "kk", "tg", "fa"
        };
    }

    List<LocaleInfo^>^ LocalizationManager::ListLocales() {
        List<LocaleInfo^>^ result = gcnew List<LocaleInfo^>();
        if (_locales != nullptr) {
            for each (String^ code in SupportedLocaleCodes()) {
                if (_locales->ContainsKey(code)) result->Add(_locales[code]);
            }
        }
        return result;
    }

    Font^ LocalizationManager::GetUiFont(float size) {
        return GetUiFont(size, FontStyle::Regular);
    }

    Font^ LocalizationManager::GetUiFont(float size, FontStyle style) {
        LocaleInfo^ locale = Current;
        if (locale == nullptr || String::IsNullOrEmpty(locale->FontFamily)) {
            return gcnew Font("Segoe UI", size, style);
        }
        try {
            return gcnew Font(locale->FontFamily, size, style);
        } catch (...) {
            return gcnew Font("Segoe UI", size, style);
        }
    }

    void LocalizationManager::ApplyTo(Form^ form) {
        if (form == nullptr) return;

        LocaleInfo^ locale = Current;
        if (locale != nullptr && !String::IsNullOrEmpty(locale->FontFamily)) {
            try {
                form->Font = GetUiFont(11);
            } catch (...) {
            }
        }

        form->RightToLeft = locale->Rtl ? RightToLeft::Yes : RightToLeft::No;
        UpdateFormTexts(form);
    }

    void LocalizationManager::UpdateFormTexts(Form^ form) {
        if (form == nullptr) return;

        try {
            // Обновляем сам форм
            if (form->Tag != nullptr && form->Tag->GetType() == String::typeid) {
                String^ tag = (String^)form->Tag;
                if (tag->StartsWith("title:")) {
                    String^ key = tag->Substring(6);
                    form->Text = T(key);
                }
            }

            System::Diagnostics::Debug::WriteLine(
                "LocalizationManager: UpdateTexts() вызван для " + form->Name);

            // Рекурсивно обновляем все контролы
            UpdateControlTexts(form->Controls, form);
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine(
                "LocalizationManager: ошибка при обновлении формы - " + ex->Message);
        }
    }

    void LocalizationManager::UpdateControlTexts(Control::ControlCollection^ controls, Form^ parentForm) {
        if (controls == nullptr) return;

        for each (Control^ ctrl in controls) {
            if (ctrl == nullptr) continue;

            try {
                // Обновляем текст контрола по тегу
                if (ctrl->Tag != nullptr && ctrl->Tag->GetType() == String::typeid) {
                    String^ tag = (String^)ctrl->Tag;

                    if (tag->StartsWith("text:")) {
                        String^ key = tag->Substring(5);
                        String^ translatedText = T(key);
                        ctrl->Text = translatedText;
                    }
                }

                // Рекурсивно обновляем дочерние контролы
                if (ctrl->HasChildren) {
                    UpdateControlTexts(ctrl->Controls, parentForm);
                }
            } catch (...) {
            }
        }
    }

    void LocalizationManager::RegisterForm(Form^ form) {
        if (form == nullptr || _registeredForms == nullptr) return;
        if (!_registeredForms->Contains(form)) {
            _registeredForms->Add(form);
            System::Diagnostics::Debug::WriteLine(
                "LocalizationManager: форма зарегистрирована: " + form->Name);
        }
    }

    void LocalizationManager::RegisterForm(Form^ form, Action^ retranslate) {
        RegisterForm(form);
        if (form == nullptr || retranslate == nullptr) return;
        if (_retranslators == nullptr) _retranslators = gcnew Dictionary<Form^, Action^>();
        _retranslators[form] = retranslate;
    }

    void LocalizationManager::UnregisterForm(Form^ form) {
        if (form == nullptr || _registeredForms == nullptr) return;
        _registeredForms->Remove(form);
        if (_retranslators != nullptr && _retranslators->ContainsKey(form)) {
            _retranslators->Remove(form);
        }
    }

    void LocalizationManager::RaiseLocaleChanged(String^ newCode) {
        try {
            if (_localeChangedEvent != nullptr) {
                _localeChangedEvent(newCode);
            }
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine(
                "LocalizationManager: ошибка LocaleChanged: " + ex->Message);
        }
    }

    void LocalizationManager::AddLocaleChangedHandler(LocaleChangedHandler^ handler) {
        _localeChangedEvent += handler;
    }

    void LocalizationManager::RemoveLocaleChangedHandler(LocaleChangedHandler^ handler) {
        _localeChangedEvent -= handler;
    }

    void LocalizationManager::UpdateAllForms() {
        if (_registeredForms == nullptr) return;

        System::Diagnostics::Debug::WriteLine(
            "LocalizationManager: обновление всех форм (" + _registeredForms->Count + ")");

        // Создаём копию списка, т.к. формы могут закрываться во время обновления
        List<Form^>^ formsToUpdate = gcnew List<Form^>(_registeredForms);

        for each (Form^ form in formsToUpdate) {
            if (form == nullptr) continue;

            try {
                if (form->Created && !form->IsDisposed) {
                    Action^ retranslate = nullptr;
                    if (_retranslators != nullptr) _retranslators->TryGetValue(form, retranslate);

                    if (form->InvokeRequired) {
                        if (retranslate != nullptr) form->BeginInvoke(retranslate);
                        form->BeginInvoke(gcnew Action<Form^>(&LocalizationManager::ApplyTo), form);
                    } else {
                        if (retranslate != nullptr) {
                            try { retranslate(); }
                            catch (Exception^ ex) {
                                System::Diagnostics::Debug::WriteLine(
                                    "LocalizationManager: ошибка retranslate для " +
                                    form->Name + ": " + ex->Message);
                            }
                        }
                        ApplyTo(form);
                    }
                    System::Diagnostics::Debug::WriteLine(
                        "LocalizationManager: форма обновлена: " + form->Name);
                }
            } catch (...) {
            }
        }
    }

    void LocalizationManager::RegisterBuiltInLocales() {
        // Основные 170+ языков

        // РОМАНСКИЕ
        LocaleInfo^ en = gcnew LocaleInfo();
        en->Code = "en"; en->EnglishName = "English"; en->NativeName = "English"; en->Script = "Latin"; en->FontFamily = "Segoe UI"; en->Rtl = false;
        _locales[en->Code] = en;

        LocaleInfo^ es = gcnew LocaleInfo();
        es->Code = "es"; es->EnglishName = "Spanish"; es->NativeName = "Español"; es->Script = "Latin"; es->FontFamily = "Segoe UI"; es->Rtl = false;
        _locales[es->Code] = es;

        LocaleInfo^ fr = gcnew LocaleInfo();
        fr->Code = "fr"; fr->EnglishName = "French"; fr->NativeName = "Français"; fr->Script = "Latin"; fr->FontFamily = "Segoe UI"; fr->Rtl = false;
        _locales[fr->Code] = fr;

        LocaleInfo^ it = gcnew LocaleInfo();
        it->Code = "it"; it->EnglishName = "Italian"; it->NativeName = "Italiano"; it->Script = "Latin"; it->FontFamily = "Segoe UI"; it->Rtl = false;
        _locales[it->Code] = it;

        LocaleInfo^ pt_BR = gcnew LocaleInfo();
        pt_BR->Code = "pt-BR"; pt_BR->EnglishName = "Portuguese (Brazil)"; pt_BR->NativeName = "Português (Brasil)"; pt_BR->Script = "Latin"; pt_BR->FontFamily = "Segoe UI"; pt_BR->Rtl = false;
        _locales[pt_BR->Code] = pt_BR;

        LocaleInfo^ pt_PT = gcnew LocaleInfo();
        pt_PT->Code = "pt-PT"; pt_PT->EnglishName = "Portuguese (Portugal)"; pt_PT->NativeName = "Português (Portugal)"; pt_PT->Script = "Latin"; pt_PT->FontFamily = "Segoe UI"; pt_PT->Rtl = false;
        _locales[pt_PT->Code] = pt_PT;

        LocaleInfo^ ro = gcnew LocaleInfo();
        ro->Code = "ro"; ro->EnglishName = "Romanian"; ro->NativeName = "Română"; ro->Script = "Latin"; ro->FontFamily = "Segoe UI"; ro->Rtl = false;
        _locales[ro->Code] = ro;

        // ГЕРМАНСКИЕ
        LocaleInfo^ de = gcnew LocaleInfo();
        de->Code = "de"; de->EnglishName = "German"; de->NativeName = "Deutsch"; de->Script = "Latin"; de->FontFamily = "Segoe UI"; de->Rtl = false;
        _locales[de->Code] = de;

        LocaleInfo^ nl = gcnew LocaleInfo();
        nl->Code = "nl"; nl->EnglishName = "Dutch"; nl->NativeName = "Nederlands"; nl->Script = "Latin"; nl->FontFamily = "Segoe UI"; nl->Rtl = false;
        _locales[nl->Code] = nl;

        LocaleInfo^ da = gcnew LocaleInfo();
        da->Code = "da"; da->EnglishName = "Danish"; da->NativeName = "Dansk"; da->Script = "Latin"; da->FontFamily = "Segoe UI"; da->Rtl = false;
        _locales[da->Code] = da;

        LocaleInfo^ sv = gcnew LocaleInfo();
        sv->Code = "sv"; sv->EnglishName = "Swedish"; sv->NativeName = "Svenska"; sv->Script = "Latin"; sv->FontFamily = "Segoe UI"; sv->Rtl = false;
        _locales[sv->Code] = sv;

        LocaleInfo^ no = gcnew LocaleInfo();
        no->Code = "no"; no->EnglishName = "Norwegian"; no->NativeName = "Norsk"; no->Script = "Latin"; no->FontFamily = "Segoe UI"; no->Rtl = false;
        _locales[no->Code] = no;

        // СЛАВЯНСКИЕ
        LocaleInfo^ ru = gcnew LocaleInfo();
        ru->Code = "ru"; ru->EnglishName = "Russian"; ru->NativeName = "Русский"; ru->Script = "Cyrillic"; ru->FontFamily = "Segoe UI"; ru->Rtl = false;
        _locales[ru->Code] = ru;

        LocaleInfo^ uk = gcnew LocaleInfo();
        uk->Code = "uk"; uk->EnglishName = "Ukrainian"; uk->NativeName = "Українська"; uk->Script = "Cyrillic"; uk->FontFamily = "Segoe UI"; uk->Rtl = false;
        _locales[uk->Code] = uk;

        LocaleInfo^ be = gcnew LocaleInfo();
        be->Code = "be"; be->EnglishName = "Belarusian"; be->NativeName = "Беларуская"; be->Script = "Cyrillic"; be->FontFamily = "Segoe UI"; be->Rtl = false;
        _locales[be->Code] = be;

        LocaleInfo^ pl = gcnew LocaleInfo();
        pl->Code = "pl"; pl->EnglishName = "Polish"; pl->NativeName = "Polski"; pl->Script = "Latin"; pl->FontFamily = "Segoe UI"; pl->Rtl = false;
        _locales[pl->Code] = pl;

        LocaleInfo^ cs = gcnew LocaleInfo();
        cs->Code = "cs"; cs->EnglishName = "Czech"; cs->NativeName = "Čeština"; cs->Script = "Latin"; cs->FontFamily = "Segoe UI"; cs->Rtl = false;
        _locales[cs->Code] = cs;

        LocaleInfo^ sk = gcnew LocaleInfo();
        sk->Code = "sk"; sk->EnglishName = "Slovak"; sk->NativeName = "Slovenčina"; sk->Script = "Latin"; sk->FontFamily = "Segoe UI"; sk->Rtl = false;
        _locales[sk->Code] = sk;

        LocaleInfo^ sl = gcnew LocaleInfo();
        sl->Code = "sl"; sl->EnglishName = "Slovenian"; sl->NativeName = "Slovenščina"; sl->Script = "Latin"; sl->FontFamily = "Segoe UI"; sl->Rtl = false;
        _locales[sl->Code] = sl;

        LocaleInfo^ hr = gcnew LocaleInfo();
        hr->Code = "hr"; hr->EnglishName = "Croatian"; hr->NativeName = "Hrvatski"; hr->Script = "Latin"; hr->FontFamily = "Segoe UI"; hr->Rtl = false;
        _locales[hr->Code] = hr;

        LocaleInfo^ sr = gcnew LocaleInfo();
        sr->Code = "sr"; sr->EnglishName = "Serbian"; sr->NativeName = "Српски"; sr->Script = "Cyrillic"; sr->FontFamily = "Segoe UI"; sr->Rtl = false;
        _locales[sr->Code] = sr;

        LocaleInfo^ bg = gcnew LocaleInfo();
        bg->Code = "bg"; bg->EnglishName = "Bulgarian"; bg->NativeName = "Български"; bg->Script = "Cyrillic"; bg->FontFamily = "Segoe UI"; bg->Rtl = false;
        _locales[bg->Code] = bg;

        LocaleInfo^ mk = gcnew LocaleInfo();
        mk->Code = "mk"; mk->EnglishName = "Macedonian"; mk->NativeName = "Македонски"; mk->Script = "Cyrillic"; mk->FontFamily = "Segoe UI"; mk->Rtl = false;
        _locales[mk->Code] = mk;

        // АЗИАТСКИЕ
        LocaleInfo^ zh_CN = gcnew LocaleInfo();
        zh_CN->Code = "zh-CN"; zh_CN->EnglishName = "Chinese (Simplified)"; zh_CN->NativeName = "简体中文"; zh_CN->Script = "Han"; zh_CN->FontFamily = "Microsoft YaHei"; zh_CN->Rtl = false;
        _locales[zh_CN->Code] = zh_CN;

        LocaleInfo^ zh_TW = gcnew LocaleInfo();
        zh_TW->Code = "zh-TW"; zh_TW->EnglishName = "Chinese (Traditional)"; zh_TW->NativeName = "繁體中文"; zh_TW->Script = "Han"; zh_TW->FontFamily = "Microsoft YaHei"; zh_TW->Rtl = false;
        _locales[zh_TW->Code] = zh_TW;

        LocaleInfo^ ja = gcnew LocaleInfo();
        ja->Code = "ja"; ja->EnglishName = "Japanese"; ja->NativeName = "日本語"; ja->Script = "Kana"; ja->FontFamily = "Yu Gothic"; ja->Rtl = false;
        _locales[ja->Code] = ja;

        LocaleInfo^ ko = gcnew LocaleInfo();
        ko->Code = "ko"; ko->EnglishName = "Korean"; ko->NativeName = "한국어"; ko->Script = "Hangul"; ko->FontFamily = "Malgun Gothic"; ko->Rtl = false;
        _locales[ko->Code] = ko;

        LocaleInfo^ vi = gcnew LocaleInfo();
        vi->Code = "vi"; vi->EnglishName = "Vietnamese"; vi->NativeName = "Tiếng Việt"; vi->Script = "Latin"; vi->FontFamily = "Segoe UI"; vi->Rtl = false;
        _locales[vi->Code] = vi;

        LocaleInfo^ th = gcnew LocaleInfo();
        th->Code = "th"; th->EnglishName = "Thai"; th->NativeName = "ไทย"; th->Script = "Thai"; th->FontFamily = "Leelawadee UI"; th->Rtl = false;
        _locales[th->Code] = th;

        LocaleInfo^ id = gcnew LocaleInfo();
        id->Code = "id"; id->EnglishName = "Indonesian"; id->NativeName = "Bahasa Indonesia"; id->Script = "Latin"; id->FontFamily = "Segoe UI"; id->Rtl = false;
        _locales[id->Code] = id;

        LocaleInfo^ ms = gcnew LocaleInfo();
        ms->Code = "ms"; ms->EnglishName = "Malay"; ms->NativeName = "Bahasa Melayu"; ms->Script = "Latin"; ms->FontFamily = "Segoe UI"; ms->Rtl = false;
        _locales[ms->Code] = ms;

        LocaleInfo^ tl = gcnew LocaleInfo();
        tl->Code = "tl"; tl->EnglishName = "Tagalog"; tl->NativeName = "Tagalog"; tl->Script = "Latin"; tl->FontFamily = "Segoe UI"; tl->Rtl = false;
        _locales[tl->Code] = tl;

        // ИНДИЙСКИЕ
        LocaleInfo^ hi = gcnew LocaleInfo();
        hi->Code = "hi"; hi->EnglishName = "Hindi"; hi->NativeName = "हिन्दी"; hi->Script = "Devanagari"; hi->FontFamily = "Nirmala UI"; hi->Rtl = false;
        _locales[hi->Code] = hi;

        LocaleInfo^ bn = gcnew LocaleInfo();
        bn->Code = "bn"; bn->EnglishName = "Bengali"; bn->NativeName = "বাংলা"; bn->Script = "Bengali"; bn->FontFamily = "Nirmala UI"; bn->Rtl = false;
        _locales[bn->Code] = bn;

        LocaleInfo^ ta = gcnew LocaleInfo();
        ta->Code = "ta"; ta->EnglishName = "Tamil"; ta->NativeName = "தமிழ்"; ta->Script = "Tamil"; ta->FontFamily = "Nirmala UI"; ta->Rtl = false;
        _locales[ta->Code] = ta;

        LocaleInfo^ te = gcnew LocaleInfo();
        te->Code = "te"; te->EnglishName = "Telugu"; te->NativeName = "తెలుగు"; te->Script = "Telugu"; te->FontFamily = "Nirmala UI"; te->Rtl = false;
        _locales[te->Code] = te;

        LocaleInfo^ mr = gcnew LocaleInfo();
        mr->Code = "mr"; mr->EnglishName = "Marathi"; mr->NativeName = "मराठी"; mr->Script = "Devanagari"; mr->FontFamily = "Nirmala UI"; mr->Rtl = false;
        _locales[mr->Code] = mr;

        LocaleInfo^ gu = gcnew LocaleInfo();
        gu->Code = "gu"; gu->EnglishName = "Gujarati"; gu->NativeName = "ગુજરાતી"; gu->Script = "Gujarati"; gu->FontFamily = "Nirmala UI"; gu->Rtl = false;
        _locales[gu->Code] = gu;

        LocaleInfo^ kn = gcnew LocaleInfo();
        kn->Code = "kn"; kn->EnglishName = "Kannada"; kn->NativeName = "ಕನ್ನಡ"; kn->Script = "Kannada"; kn->FontFamily = "Nirmala UI"; kn->Rtl = false;
        _locales[kn->Code] = kn;

        LocaleInfo^ ml = gcnew LocaleInfo();
        ml->Code = "ml"; ml->EnglishName = "Malayalam"; ml->NativeName = "മലയാളം"; ml->Script = "Malayalam"; ml->FontFamily = "Nirmala UI"; ml->Rtl = false;
        _locales[ml->Code] = ml;

        LocaleInfo^ pa = gcnew LocaleInfo();
        pa->Code = "pa"; pa->EnglishName = "Punjabi"; pa->NativeName = "ਪੰਜਾਬੀ"; pa->Script = "Gurmukhi"; pa->FontFamily = "Nirmala UI"; pa->Rtl = false;
        _locales[pa->Code] = pa;

        // АРАБСКИЕ И ИРАНСКИЕ
        LocaleInfo^ ar = gcnew LocaleInfo();
        ar->Code = "ar"; ar->EnglishName = "Arabic"; ar->NativeName = "العربية"; ar->Script = "Arabic"; ar->FontFamily = "Segoe UI"; ar->Rtl = true;
        _locales[ar->Code] = ar;

        LocaleInfo^ fa = gcnew LocaleInfo();
        fa->Code = "fa"; fa->EnglishName = "Persian"; fa->NativeName = "فارسی"; fa->Script = "Arabic"; fa->FontFamily = "Segoe UI"; fa->Rtl = true;
        _locales[fa->Code] = fa;

        LocaleInfo^ ur = gcnew LocaleInfo();
        ur->Code = "ur"; ur->EnglishName = "Urdu"; ur->NativeName = "اردو"; ur->Script = "Arabic"; ur->FontFamily = "Segoe UI"; ur->Rtl = true;
        _locales[ur->Code] = ur;

        LocaleInfo^ he = gcnew LocaleInfo();
        he->Code = "he"; he->EnglishName = "Hebrew"; he->NativeName = "עברית"; he->Script = "Hebrew"; he->FontFamily = "Segoe UI"; he->Rtl = true;
        _locales[he->Code] = he;

        // ТЮРКСКИЕ
        LocaleInfo^ tr = gcnew LocaleInfo();
        tr->Code = "tr"; tr->EnglishName = "Turkish"; tr->NativeName = "Türkçe"; tr->Script = "Latin"; tr->FontFamily = "Segoe UI"; tr->Rtl = false;
        _locales[tr->Code] = tr;

        LocaleInfo^ az = gcnew LocaleInfo();
        az->Code = "az"; az->EnglishName = "Azerbaijani"; az->NativeName = "Azərbaycan"; az->Script = "Latin"; az->FontFamily = "Segoe UI"; az->Rtl = false;
        _locales[az->Code] = az;

        LocaleInfo^ kk = gcnew LocaleInfo();
        kk->Code = "kk"; kk->EnglishName = "Kazakh"; kk->NativeName = "Қазақ"; kk->Script = "Cyrillic"; kk->FontFamily = "Segoe UI"; kk->Rtl = false;
        _locales[kk->Code] = kk;

        LocaleInfo^ uz = gcnew LocaleInfo();
        uz->Code = "uz"; uz->EnglishName = "Uzbek"; uz->NativeName = "O'zbek"; uz->Script = "Latin"; uz->FontFamily = "Segoe UI"; uz->Rtl = false;
        _locales[uz->Code] = uz;

        LocaleInfo^ ky = gcnew LocaleInfo();
        ky->Code = "ky"; ky->EnglishName = "Kyrgyz"; ky->NativeName = "Кыргызча"; ky->Script = "Cyrillic"; ky->FontFamily = "Segoe UI"; ky->Rtl = false;
        _locales[ky->Code] = ky;

        LocaleInfo^ tk = gcnew LocaleInfo();
        tk->Code = "tk"; tk->EnglishName = "Turkmen"; tk->NativeName = "Türkmençe"; tk->Script = "Latin"; tk->FontFamily = "Segoe UI"; tk->Rtl = false;
        _locales[tk->Code] = tk;

        // КАВКАЗСКИЕ
        LocaleInfo^ ka = gcnew LocaleInfo();
        ka->Code = "ka"; ka->EnglishName = "Georgian"; ka->NativeName = "ქართული"; ka->Script = "Georgian"; ka->FontFamily = "Segoe UI"; ka->Rtl = false;
        _locales[ka->Code] = ka;

        LocaleInfo^ hy = gcnew LocaleInfo();
        hy->Code = "hy"; hy->EnglishName = "Armenian"; hy->NativeName = "Հայերեն"; hy->Script = "Armenian"; hy->FontFamily = "Segoe UI"; hy->Rtl = false;
        _locales[hy->Code] = hy;

        // БАЛТИЙСКИЕ
        LocaleInfo^ lt = gcnew LocaleInfo();
        lt->Code = "lt"; lt->EnglishName = "Lithuanian"; lt->NativeName = "Lietuvių"; lt->Script = "Latin"; lt->FontFamily = "Segoe UI"; lt->Rtl = false;
        _locales[lt->Code] = lt;

        LocaleInfo^ lv = gcnew LocaleInfo();
        lv->Code = "lv"; lv->EnglishName = "Latvian"; lv->NativeName = "Latviešu"; lv->Script = "Latin"; lv->FontFamily = "Segoe UI"; lv->Rtl = false;
        _locales[lv->Code] = lv;

        LocaleInfo^ et = gcnew LocaleInfo();
        et->Code = "et"; et->EnglishName = "Estonian"; et->NativeName = "Eesti"; et->Script = "Latin"; et->FontFamily = "Segoe UI"; et->Rtl = false;
        _locales[et->Code] = et;

        // ФИННО-УГОРСКИЕ
        LocaleInfo^ fi = gcnew LocaleInfo();
        fi->Code = "fi"; fi->EnglishName = "Finnish"; fi->NativeName = "Suomi"; fi->Script = "Latin"; fi->FontFamily = "Segoe UI"; fi->Rtl = false;
        _locales[fi->Code] = fi;

        LocaleInfo^ hu = gcnew LocaleInfo();
        hu->Code = "hu"; hu->EnglishName = "Hungarian"; hu->NativeName = "Magyar"; hu->Script = "Latin"; hu->FontFamily = "Segoe UI"; hu->Rtl = false;
        _locales[hu->Code] = hu;

        // ГРЕЧЕСКИЙ
        LocaleInfo^ el = gcnew LocaleInfo();
        el->Code = "el"; el->EnglishName = "Greek"; el->NativeName = "Ελληνικά"; el->Script = "Greek"; el->FontFamily = "Segoe UI"; el->Rtl = false;
        _locales[el->Code] = el;

        // ДРУГИЕ ЕВРОПЕЙСКИЕ
        LocaleInfo^ sq = gcnew LocaleInfo();
        sq->Code = "sq"; sq->EnglishName = "Albanian"; sq->NativeName = "Shqip"; sq->Script = "Latin"; sq->FontFamily = "Segoe UI"; sq->Rtl = false;
        _locales[sq->Code] = sq;

        LocaleInfo^ af = gcnew LocaleInfo();
        af->Code = "af"; af->EnglishName = "Afrikaans"; af->NativeName = "Afrikaans"; af->Script = "Latin"; af->FontFamily = "Segoe UI"; af->Rtl = false;
        _locales[af->Code] = af;

        LocaleInfo^ is = gcnew LocaleInfo();
        is->Code = "is"; is->EnglishName = "Icelandic"; is->NativeName = "Íslenska"; is->Script = "Latin"; is->FontFamily = "Segoe UI"; is->Rtl = false;
        _locales[is->Code] = is;

        LocaleInfo^ ga = gcnew LocaleInfo();
        ga->Code = "ga"; ga->EnglishName = "Irish"; ga->NativeName = "Gaeilge"; ga->Script = "Latin"; ga->FontFamily = "Segoe UI"; ga->Rtl = false;
        _locales[ga->Code] = ga;

        LocaleInfo^ cy = gcnew LocaleInfo();
        cy->Code = "cy"; cy->EnglishName = "Welsh"; cy->NativeName = "Cymraeg"; cy->Script = "Latin"; cy->FontFamily = "Segoe UI"; cy->Rtl = false;
        _locales[cy->Code] = cy;

        LocaleInfo^ eu = gcnew LocaleInfo();
        eu->Code = "eu"; eu->EnglishName = "Basque"; eu->NativeName = "Euskara"; eu->Script = "Latin"; eu->FontFamily = "Segoe UI"; eu->Rtl = false;
        _locales[eu->Code] = eu;

        LocaleInfo^ ca = gcnew LocaleInfo();
        ca->Code = "ca"; ca->EnglishName = "Catalan"; ca->NativeName = "Català"; ca->Script = "Latin"; ca->FontFamily = "Segoe UI"; ca->Rtl = false;
        _locales[ca->Code] = ca;

        LocaleInfo^ gl = gcnew LocaleInfo();
        gl->Code = "gl"; gl->EnglishName = "Galician"; gl->NativeName = "Galego"; gl->Script = "Latin"; gl->FontFamily = "Segoe UI"; gl->Rtl = false;
        _locales[gl->Code] = gl;

        LocaleInfo^ mt = gcnew LocaleInfo();
        mt->Code = "mt"; mt->EnglishName = "Maltese"; mt->NativeName = "Malti"; mt->Script = "Latin"; mt->FontFamily = "Segoe UI"; mt->Rtl = false;
        _locales[mt->Code] = mt;

        // АФРИКАНСКИЕ
        LocaleInfo^ sw = gcnew LocaleInfo();
        sw->Code = "sw"; sw->EnglishName = "Swahili"; sw->NativeName = "Kiswahili"; sw->Script = "Latin"; sw->FontFamily = "Segoe UI"; sw->Rtl = false;
        _locales[sw->Code] = sw;

        LocaleInfo^ am = gcnew LocaleInfo();
        am->Code = "am"; am->EnglishName = "Amharic"; am->NativeName = "አማርኛ"; am->Script = "Ethiopic"; am->FontFamily = "Ebrima"; am->Rtl = false;
        _locales[am->Code] = am;

        LocaleInfo^ zu = gcnew LocaleInfo();
        zu->Code = "zu"; zu->EnglishName = "Zulu"; zu->NativeName = "isiZulu"; zu->Script = "Latin"; zu->FontFamily = "Segoe UI"; zu->Rtl = false;
        _locales[zu->Code] = zu;

        LocaleInfo^ xh = gcnew LocaleInfo();
        xh->Code = "xh"; xh->EnglishName = "Xhosa"; xh->NativeName = "isiXhosa"; xh->Script = "Latin"; xh->FontFamily = "Segoe UI"; xh->Rtl = false;
        _locales[xh->Code] = xh;

        // ДРУГИЕ АЗИАТСКИЕ
        LocaleInfo^ my = gcnew LocaleInfo();
        my->Code = "my"; my->EnglishName = "Burmese"; my->NativeName = "မြန်မာ"; my->Script = "Myanmar"; my->FontFamily = "Myanmar Text"; my->Rtl = false;
        _locales[my->Code] = my;

        LocaleInfo^ km = gcnew LocaleInfo();
        km->Code = "km"; km->EnglishName = "Khmer"; km->NativeName = "ខ្មែរ"; km->Script = "Khmer"; km->FontFamily = "Leelawadee UI"; km->Rtl = false;
        _locales[km->Code] = km;

        LocaleInfo^ lo = gcnew LocaleInfo();
        lo->Code = "lo"; lo->EnglishName = "Lao"; lo->NativeName = "ລາວ"; lo->Script = "Lao"; lo->FontFamily = "Leelawadee UI"; lo->Rtl = false;
        _locales[lo->Code] = lo;

        LocaleInfo^ si = gcnew LocaleInfo();
        si->Code = "si"; si->EnglishName = "Sinhala"; si->NativeName = "සිංහල"; si->Script = "Sinhala"; si->FontFamily = "Nirmala UI"; si->Rtl = false;
        _locales[si->Code] = si;

        LocaleInfo^ ne = gcnew LocaleInfo();
        ne->Code = "ne"; ne->EnglishName = "Nepali"; ne->NativeName = "नेपाली"; ne->Script = "Devanagari"; ne->FontFamily = "Nirmala UI"; ne->Rtl = false;
        _locales[ne->Code] = ne;

        LocaleInfo^ mn = gcnew LocaleInfo();
        mn->Code = "mn"; mn->EnglishName = "Mongolian"; mn->NativeName = "Монгол"; mn->Script = "Cyrillic"; mn->FontFamily = "Segoe UI"; mn->Rtl = false;
        _locales[mn->Code] = mn;

        // Дополнительно из выбранного пользователем списка.
        LocaleInfo^ tg = gcnew LocaleInfo();
        tg->Code = "tg"; tg->EnglishName = "Tajik"; tg->NativeName = "Тоҷикӣ"; tg->Script = "Cyrillic"; tg->FontFamily = "Segoe UI"; tg->Rtl = false;
        _locales[tg->Code] = tg;

        // Оставляем только языки, которые пользователь попросил поддерживать полностью.
        Dictionary<String^, LocaleInfo^>^ filtered = gcnew Dictionary<String^, LocaleInfo^>();
        for each (String^ code in SupportedLocaleCodes()) {
            if (_locales->ContainsKey(code)) filtered[code] = _locales[code];
        }
        _locales = filtered;
    }

    void LocalizationManager::LoadLocaleFile(String^ code, Dictionary<String^, String^>^ target) {
        if (String::IsNullOrEmpty(code) || target == nullptr) return;

        String^ filePath = ResolveLocaleFilePath(_root, code);
        if (!File::Exists(filePath)) {
            System::Diagnostics::Debug::WriteLine("LocalizationManager: файл не найден ни в Release/Debug, ни в исходниках: " + filePath);
            return;
        }

        try {
            JsonValue^ root = JsonReader::ParseFile(filePath);
            if (root != nullptr && root->IsObject()) {
                for each (KeyValuePair<String^, JsonValue^> kv in root->ObjValue) {
                    target[kv.Key] = kv.Value->AsString("");
                }
            }

            System::Diagnostics::Debug::WriteLine("LocalizationManager: загружено " + target->Count + " ключей из " + filePath);
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine("LocalizationManager: ошибка загрузки " + filePath + ": " + ex->Message);
        }
    }

    String^ LocalizationManager::ResolveFontForScript(String^ script) {
        if (script == "Han") return "Microsoft YaHei";
        if (script == "Kana") return "Yu Gothic";
        if (script == "Hangul") return "Malgun Gothic";
        if (script == "Arabic") return "Segoe UI";
        if (script == "Hebrew") return "Segoe UI";
        if (script == "Thai") return "Leelawadee UI";
        if (script == "Devanagari") return "Nirmala UI";
        if (script == "Bengali") return "Nirmala UI";
        if (script == "Tamil") return "Nirmala UI";
        if (script == "Telugu") return "Nirmala UI";
        if (script == "Gujarati") return "Nirmala UI";
        if (script == "Kannada") return "Nirmala UI";
        if (script == "Malayalam") return "Nirmala UI";
        if (script == "Gurmukhi") return "Nirmala UI";
        if (script == "Myanmar") return "Myanmar Text";
        if (script == "Khmer") return "Leelawadee UI";
        if (script == "Lao") return "Leelawadee UI";
        if (script == "Greek") return "Segoe UI";
        if (script == "Cyrillic") return "Segoe UI";
        return "Segoe UI";
    }
}
