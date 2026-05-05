#include "LocalizationManager.h"
#include "../Util/JsonReader.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Drawing;
using namespace System::Drawing::Text;
using namespace System::Globalization;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace HiScript {

    // Статические managed-поля инициализируются значением по умолчанию (nullptr) автоматически в CLR.
    // Внешние определения (String^ LocalizationManager::_root; и т.д.) не совместимы с v145.

    // ---------------------------------------------------------
    // Регистрация одной локали
    // ---------------------------------------------------------
    static void Reg(Dictionary<String^, LocaleInfo^>^ map,
                    String^ code, String^ english, String^ native,
                    String^ script, bool rtl) {
        LocaleInfo^ info = gcnew LocaleInfo();
        info->Code = code;
        info->EnglishName = english;
        info->NativeName = native;
        info->Script = script;
        info->Rtl = rtl;
        info->FontFamily = nullptr; // вычисляется ResolveFontForScript при запросе шрифта
        map[code] = info;
    }

    // ---------------------------------------------------------
    // Полный список 180+ локалей (BCP-47).
    // Скрипты: Latin, Cyrillic, Arabic, Han, Hangul, Kana, Hebrew,
    // Devanagari, Bengali, Thai, Myanmar, Khmer, Lao, Sinhala,
    // Ethiopic, Georgian, Armenian, Tibetan, Tamil, Telugu, Gujarati,
    // Kannada, Malayalam, Oriya, Gurmukhi, Tifinagh, Latin-IPA, Vai.
    // ---------------------------------------------------------
    void LocalizationManager::RegisterBuiltInLocales() {
        _locales = gcnew Dictionary<String^, LocaleInfo^>(StringComparer::OrdinalIgnoreCase);
        Dictionary<String^, LocaleInfo^>^ m = _locales;

        // --- Европейские языки на латинице ---
        Reg(m, "en",       "English",          "English",          "Latin", false);
        Reg(m, "en-US",    "English (US)",     "English (US)",     "Latin", false);
        Reg(m, "en-GB",    "English (UK)",     "English (UK)",     "Latin", false);
        Reg(m, "es",       "Spanish",          "Español",          "Latin", false);
        Reg(m, "es-ES",    "Spanish (Spain)",  "Español (España)", "Latin", false);
        Reg(m, "es-MX",    "Spanish (Mexico)", "Español (México)", "Latin", false);
        Reg(m, "es-AR",    "Spanish (Argentina)", "Español (Argentina)", "Latin", false);
        Reg(m, "pt",       "Portuguese",       "Português",         "Latin", false);
        Reg(m, "pt-BR",    "Portuguese (Brazil)","Português (Brasil)","Latin", false);
        Reg(m, "pt-PT",    "Portuguese (Portugal)","Português (Portugal)","Latin", false);
        Reg(m, "fr",       "French",           "Français",          "Latin", false);
        Reg(m, "fr-CA",    "French (Canada)",  "Français (Canada)", "Latin", false);
        Reg(m, "de",       "German",           "Deutsch",           "Latin", false);
        Reg(m, "de-AT",    "German (Austria)", "Deutsch (Österreich)","Latin", false);
        Reg(m, "de-CH",    "German (Switzerland)","Deutsch (Schweiz)","Latin", false);
        Reg(m, "it",       "Italian",          "Italiano",          "Latin", false);
        Reg(m, "nl",       "Dutch",            "Nederlands",        "Latin", false);
        Reg(m, "nl-BE",    "Dutch (Belgium)",  "Nederlands (België)","Latin", false);
        Reg(m, "sv",       "Swedish",          "Svenska",           "Latin", false);
        Reg(m, "no",       "Norwegian",        "Norsk",             "Latin", false);
        Reg(m, "nb",       "Norwegian Bokmål", "Norsk bokmål",      "Latin", false);
        Reg(m, "nn",       "Norwegian Nynorsk","Norsk nynorsk",     "Latin", false);
        Reg(m, "da",       "Danish",           "Dansk",             "Latin", false);
        Reg(m, "fi",       "Finnish",          "Suomi",             "Latin", false);
        Reg(m, "is",       "Icelandic",        "Íslenska",          "Latin", false);
        Reg(m, "fo",       "Faroese",          "Føroyskt",          "Latin", false);
        Reg(m, "ga",       "Irish",            "Gaeilge",           "Latin", false);
        Reg(m, "gd",       "Scottish Gaelic",  "Gàidhlig",          "Latin", false);
        Reg(m, "cy",       "Welsh",            "Cymraeg",           "Latin", false);
        Reg(m, "br",       "Breton",           "Brezhoneg",         "Latin", false);
        Reg(m, "eu",       "Basque",           "Euskara",           "Latin", false);
        Reg(m, "ca",       "Catalan",          "Català",            "Latin", false);
        Reg(m, "gl",       "Galician",         "Galego",            "Latin", false);
        Reg(m, "oc",       "Occitan",          "Occitan",           "Latin", false);
        Reg(m, "ast",      "Asturian",         "Asturianu",         "Latin", false);
        Reg(m, "an",       "Aragonese",        "Aragonés",          "Latin", false);
        Reg(m, "co",       "Corsican",         "Corsu",             "Latin", false);
        Reg(m, "fur",      "Friulian",         "Furlan",            "Latin", false);
        Reg(m, "rm",       "Romansh",          "Rumantsch",         "Latin", false);
        Reg(m, "lb",       "Luxembourgish",    "Lëtzebuergesch",    "Latin", false);
        Reg(m, "wa",       "Walloon",          "Walon",             "Latin", false);
        Reg(m, "scn",      "Sicilian",         "Sicilianu",         "Latin", false);
        Reg(m, "vec",      "Venetian",         "Vèneto",            "Latin", false);
        Reg(m, "lij",      "Ligurian",         "Ligure",            "Latin", false);
        Reg(m, "nap",      "Neapolitan",       "Napulitano",        "Latin", false);
        Reg(m, "lmo",      "Lombard",          "Lombard",           "Latin", false);
        Reg(m, "pms",      "Piedmontese",      "Piemontèis",        "Latin", false);
        Reg(m, "sc",       "Sardinian",        "Sardu",             "Latin", false);

        Reg(m, "pl",       "Polish",           "Polski",            "Latin", false);
        Reg(m, "cs",       "Czech",            "Čeština",           "Latin", false);
        Reg(m, "sk",       "Slovak",           "Slovenčina",        "Latin", false);
        Reg(m, "sl",       "Slovenian",        "Slovenščina",       "Latin", false);
        Reg(m, "hr",       "Croatian",         "Hrvatski",          "Latin", false);
        Reg(m, "bs",       "Bosnian",          "Bosanski",          "Latin", false);
        Reg(m, "sr-Latn",  "Serbian (Latin)",  "Srpski",            "Latin", false);
        Reg(m, "me",       "Montenegrin",      "Crnogorski",        "Latin", false);
        Reg(m, "hu",       "Hungarian",        "Magyar",            "Latin", false);
        Reg(m, "ro",       "Romanian",         "Română",            "Latin", false);
        Reg(m, "mo",       "Moldovan",         "Moldovenește",      "Latin", false);
        Reg(m, "lt",       "Lithuanian",       "Lietuvių",          "Latin", false);
        Reg(m, "lv",       "Latvian",          "Latviešu",          "Latin", false);
        Reg(m, "et",       "Estonian",         "Eesti",             "Latin", false);
        Reg(m, "mt",       "Maltese",          "Malti",             "Latin", false);
        Reg(m, "tr",       "Turkish",          "Türkçe",            "Latin", false);
        Reg(m, "az",       "Azerbaijani",      "Azərbaycan",        "Latin", false);
        Reg(m, "tk",       "Turkmen",          "Türkmençe",         "Latin", false);
        Reg(m, "uz",       "Uzbek",            "Oʻzbekcha",         "Latin", false);
        Reg(m, "uz-Latn",  "Uzbek (Latin)",    "Oʻzbekcha",         "Latin", false);
        Reg(m, "uz-Cyrl",  "Uzbek (Cyrillic)", "Ўзбекча",           "Cyrillic", false);
        Reg(m, "kk",       "Kazakh",           "Қазақша",           "Cyrillic", false);
        Reg(m, "kk-Latn",  "Kazakh (Latin)",   "Qazaqşa",           "Latin", false);
        Reg(m, "ky",       "Kyrgyz",           "Кыргызча",          "Cyrillic", false);
        Reg(m, "tg",       "Tajik",            "Тоҷикӣ",            "Cyrillic", false);
        Reg(m, "mn",       "Mongolian",        "Монгол",            "Cyrillic", false);

        // --- Кириллица ---
        Reg(m, "ru",       "Russian",          "Русский",           "Cyrillic", false);
        Reg(m, "ru-RU",    "Russian (Russia)", "Русский (Россия)",  "Cyrillic", false);
        Reg(m, "be",       "Belarusian",       "Беларуская",        "Cyrillic", false);
        Reg(m, "uk",       "Ukrainian",        "Українська",        "Cyrillic", false);
        Reg(m, "bg",       "Bulgarian",        "Български",         "Cyrillic", false);
        Reg(m, "mk",       "Macedonian",       "Македонски",        "Cyrillic", false);
        Reg(m, "sr",       "Serbian",          "Српски",            "Cyrillic", false);
        Reg(m, "sr-Cyrl",  "Serbian (Cyrillic)","Српски",           "Cyrillic", false);
        Reg(m, "ab",       "Abkhaz",           "Аҧсуа",             "Cyrillic", false);
        Reg(m, "os",       "Ossetian",         "Ирон",              "Cyrillic", false);
        Reg(m, "tt",       "Tatar",            "Татарча",           "Cyrillic", false);
        Reg(m, "ba",       "Bashkir",          "Башҡортса",         "Cyrillic", false);
        Reg(m, "cv",       "Chuvash",          "Чӑвашла",           "Cyrillic", false);
        Reg(m, "ce",       "Chechen",          "Нохчийн",           "Cyrillic", false);
        Reg(m, "cu",       "Church Slavonic",  "Цръковнословѣньскъ","Cyrillic", false);

        // --- Греческий, армянский, грузинский ---
        Reg(m, "el",       "Greek",            "Ελληνικά",          "Greek", false);
        Reg(m, "el-CY",    "Greek (Cyprus)",   "Ελληνικά (Κύπρος)", "Greek", false);
        Reg(m, "hy",       "Armenian",         "Հայերեն",           "Armenian", false);
        Reg(m, "ka",       "Georgian",         "ქართული",           "Georgian", false);

        // --- Иврит, арабский (RTL) ---
        Reg(m, "he",       "Hebrew",           "עברית",             "Hebrew", true);
        Reg(m, "yi",       "Yiddish",          "ייִדיש",             "Hebrew", true);
        Reg(m, "ar",       "Arabic",           "العربية",           "Arabic", true);
        Reg(m, "ar-EG",    "Arabic (Egypt)",   "العربية (مصر)",     "Arabic", true);
        Reg(m, "ar-SA",    "Arabic (Saudi)",   "العربية (السعودية)", "Arabic", true);
        Reg(m, "ar-AE",    "Arabic (UAE)",     "العربية (الإمارات)","Arabic", true);
        Reg(m, "ar-MA",    "Arabic (Morocco)", "العربية (المغرب)",  "Arabic", true);
        Reg(m, "fa",       "Persian",          "فارسی",             "Arabic", true);
        Reg(m, "fa-AF",    "Dari",             "دری",               "Arabic", true);
        Reg(m, "ur",       "Urdu",             "اردو",              "Arabic", true);
        Reg(m, "ps",       "Pashto",           "پښتو",              "Arabic", true);
        Reg(m, "ku",       "Kurdish",          "کوردی",             "Arabic", true);
        Reg(m, "ckb",      "Central Kurdish",  "کوردیی ناوەندی",     "Arabic", true);
        Reg(m, "sd",       "Sindhi",           "سنڌي",              "Arabic", true);
        Reg(m, "ug",       "Uyghur",           "ئۇيغۇرچە",          "Arabic", true);
        Reg(m, "dv",       "Divehi",           "ދިވެހި",            "Thaana",  true);

        // --- Восточная Азия (CJK) ---
        Reg(m, "zh",       "Chinese",          "中文",               "Han",    false);
        Reg(m, "zh-CN",    "Chinese (Simplified)","简体中文",         "Han",    false);
        Reg(m, "zh-TW",    "Chinese (Traditional)","繁體中文",        "Han",    false);
        Reg(m, "zh-HK",    "Chinese (Hong Kong)","繁體中文（香港）",  "Han",    false);
        Reg(m, "zh-SG",    "Chinese (Singapore)","简体中文（新加坡）","Han",    false);
        Reg(m, "ja",       "Japanese",         "日本語",             "Kana",   false);
        Reg(m, "ko",       "Korean",           "한국어",              "Hangul", false);
        Reg(m, "ko-KP",    "Korean (DPRK)",    "조선말",              "Hangul", false);
        Reg(m, "vi",       "Vietnamese",       "Tiếng Việt",         "Latin",  false);

        // --- Юго-Восточная и Южная Азия ---
        Reg(m, "th",       "Thai",             "ไทย",                "Thai",   false);
        Reg(m, "lo",       "Lao",              "ລາວ",                "Lao",    false);
        Reg(m, "km",       "Khmer",            "ខ្មែរ",              "Khmer",  false);
        Reg(m, "my",       "Burmese",          "မြန်မာ",             "Myanmar",false);
        Reg(m, "id",       "Indonesian",       "Bahasa Indonesia",  "Latin",  false);
        Reg(m, "ms",       "Malay",            "Bahasa Melayu",     "Latin",  false);
        Reg(m, "fil",      "Filipino",         "Filipino",          "Latin",  false);
        Reg(m, "tl",       "Tagalog",          "Tagalog",           "Latin",  false);
        Reg(m, "ceb",      "Cebuano",          "Cebuano",           "Latin",  false);
        Reg(m, "ilo",      "Ilocano",          "Ilokano",           "Latin",  false);
        Reg(m, "haw",      "Hawaiian",         "ʻŌlelo Hawaiʻi",    "Latin",  false);
        Reg(m, "mi",       "Maori",            "Te Reo Māori",      "Latin",  false);
        Reg(m, "sm",       "Samoan",           "Gagana Sāmoa",      "Latin",  false);
        Reg(m, "to",       "Tongan",           "Lea fakatonga",     "Latin",  false);
        Reg(m, "fj",       "Fijian",           "Vosa Vakaviti",     "Latin",  false);

        // --- Индийские языки ---
        Reg(m, "hi",       "Hindi",            "हिन्दी",              "Devanagari", false);
        Reg(m, "mr",       "Marathi",          "मराठी",              "Devanagari", false);
        Reg(m, "ne",       "Nepali",           "नेपाली",             "Devanagari", false);
        Reg(m, "sa",       "Sanskrit",         "संस्कृतम्",          "Devanagari", false);
        Reg(m, "kok",      "Konkani",          "कोंकणी",             "Devanagari", false);
        Reg(m, "bn",       "Bengali",          "বাংলা",              "Bengali",    false);
        Reg(m, "as",       "Assamese",         "অসমীয়া",             "Bengali",    false);
        Reg(m, "ta",       "Tamil",            "தமிழ்",              "Tamil",      false);
        Reg(m, "te",       "Telugu",           "తెలుగు",            "Telugu",     false);
        Reg(m, "kn",       "Kannada",          "ಕನ್ನಡ",              "Kannada",    false);
        Reg(m, "ml",       "Malayalam",        "മലയാളം",            "Malayalam",  false);
        Reg(m, "or",       "Odia",             "ଓଡ଼ିଆ",              "Odia",       false);
        Reg(m, "gu",       "Gujarati",         "ગુજરાતી",            "Gujarati",   false);
        Reg(m, "pa",       "Punjabi",          "ਪੰਜਾਬੀ",             "Gurmukhi",   false);
        Reg(m, "si",       "Sinhala",          "සිංහල",              "Sinhala",    false);

        // --- Африка ---
        Reg(m, "am",       "Amharic",          "አማርኛ",              "Ethiopic", false);
        Reg(m, "ti",       "Tigrinya",         "ትግርኛ",              "Ethiopic", false);
        Reg(m, "om",       "Oromo",            "Afaan Oromoo",      "Latin",    false);
        Reg(m, "so",       "Somali",           "Soomaali",          "Latin",    false);
        Reg(m, "sw",       "Swahili",          "Kiswahili",         "Latin",    false);
        Reg(m, "rw",       "Kinyarwanda",      "Kinyarwanda",       "Latin",    false);
        Reg(m, "rn",       "Rundi",            "Ikirundi",          "Latin",    false);
        Reg(m, "lg",       "Ganda",            "Luganda",           "Latin",    false);
        Reg(m, "ny",       "Chichewa",         "Chichewa",          "Latin",    false);
        Reg(m, "sn",       "Shona",            "Shona",             "Latin",    false);
        Reg(m, "st",       "Sesotho",          "Sesotho",           "Latin",    false);
        Reg(m, "tn",       "Tswana",           "Setswana",          "Latin",    false);
        Reg(m, "ts",       "Tsonga",           "Xitsonga",          "Latin",    false);
        Reg(m, "ve",       "Venda",            "Tshivenḓa",         "Latin",    false);
        Reg(m, "xh",       "Xhosa",            "isiXhosa",          "Latin",    false);
        Reg(m, "zu",       "Zulu",             "isiZulu",           "Latin",    false);
        Reg(m, "af",       "Afrikaans",        "Afrikaans",         "Latin",    false);
        Reg(m, "yo",       "Yoruba",           "Yorùbá",            "Latin",    false);
        Reg(m, "ig",       "Igbo",             "Igbo",              "Latin",    false);
        Reg(m, "ha",       "Hausa",            "Hausa",             "Latin",    false);
        Reg(m, "ff",       "Fula",             "Fulfulde",          "Latin",    false);
        Reg(m, "wo",       "Wolof",            "Wolof",             "Latin",    false);
        Reg(m, "bm",       "Bambara",          "Bamanankan",        "Latin",    false);
        Reg(m, "ee",       "Ewe",              "Eʋegbe",            "Latin",    false);
        Reg(m, "ak",       "Akan",             "Akan",              "Latin",    false);
        Reg(m, "tw",       "Twi",              "Twi",               "Latin",    false);

        // --- Северная и Центральная Азия ---
        Reg(m, "bo",       "Tibetan",          "བོད་ཡིག",            "Tibetan",  false);
        Reg(m, "dz",       "Dzongkha",         "རྫོང་ཁ",             "Tibetan",  false);
        Reg(m, "ii",       "Yi",               "ꆈꌠꉙ",              "Yi",       false);

        // --- Америка (коренные) ---
        Reg(m, "qu",       "Quechua",          "Runasimi",          "Latin", false);
        Reg(m, "ay",       "Aymara",           "Aymar aru",         "Latin", false);
        Reg(m, "gn",       "Guarani",          "Avañeʼẽ",           "Latin", false);
        Reg(m, "nah",      "Nahuatl",          "Nāhuatl",           "Latin", false);

        // --- Эсперанто и конланги ---
        Reg(m, "eo",       "Esperanto",        "Esperanto",         "Latin", false);
        Reg(m, "ia",       "Interlingua",      "Interlingua",       "Latin", false);
        Reg(m, "ie",       "Interlingue",      "Interlingue",       "Latin", false);
        Reg(m, "vo",       "Volapük",          "Volapük",           "Latin", false);
        Reg(m, "io",       "Ido",              "Ido",               "Latin", false);
        Reg(m, "jbo",      "Lojban",           "la .lojban.",       "Latin", false);
        Reg(m, "tlh",      "Klingon",          "tlhIngan Hol",      "Latin", false);

        // --- Прочие латиничные ---
        Reg(m, "la",       "Latin",            "Latina",            "Latin", false);
        Reg(m, "fy",       "Western Frisian",  "Frysk",             "Latin", false);
        Reg(m, "li",       "Limburgish",       "Limburgs",          "Latin", false);
        Reg(m, "vls",      "West Flemish",     "West-Vlams",        "Latin", false);
        Reg(m, "kw",       "Cornish",          "Kernewek",          "Latin", false);
        Reg(m, "se",       "Northern Sami",    "Davvisámegiella",   "Latin", false);
    }

    // ---------------------------------------------------------
    // Подбираем шрифт под скрипт.
    // Все эти шрифты входят в стандартную поставку Windows 10/11.
    // ---------------------------------------------------------
    String^ LocalizationManager::ResolveFontForScript(String^ script) {
        if (script == "Han")        return "Microsoft YaHei UI";
        if (script == "Kana")       return "Yu Gothic UI";
        if (script == "Hangul")     return "Malgun Gothic";
        if (script == "Arabic")     return "Segoe UI";          // Segoe UI содержит арабские глифы
        if (script == "Hebrew")     return "Segoe UI";
        if (script == "Thaana")     return "MV Boli";
        if (script == "Thai")       return "Leelawadee UI";
        if (script == "Lao")        return "Leelawadee UI";
        if (script == "Khmer")      return "Leelawadee UI";
        if (script == "Myanmar")    return "Myanmar Text";
        if (script == "Devanagari") return "Nirmala UI";
        if (script == "Bengali")    return "Nirmala UI";
        if (script == "Tamil")      return "Nirmala UI";
        if (script == "Telugu")     return "Nirmala UI";
        if (script == "Kannada")    return "Nirmala UI";
        if (script == "Malayalam")  return "Nirmala UI";
        if (script == "Odia")       return "Nirmala UI";
        if (script == "Gujarati")   return "Nirmala UI";
        if (script == "Gurmukhi")   return "Nirmala UI";
        if (script == "Sinhala")    return "Nirmala UI";
        if (script == "Ethiopic")   return "Ebrima";
        if (script == "Armenian")   return "Sylfaen";
        if (script == "Georgian")   return "Sylfaen";
        if (script == "Greek")      return "Segoe UI";
        if (script == "Cyrillic")   return "Segoe UI";
        if (script == "Tibetan")    return "Microsoft Himalaya";
        if (script == "Yi")         return "Microsoft Yi Baiti";
        return "Segoe UI";
    }

    // ---------------------------------------------------------
    // Загрузка JSON-файла локали в словарь
    // ---------------------------------------------------------
    void LocalizationManager::LoadLocaleFile(String^ code,
                                             Dictionary<String^, String^>^ target) {
        if (String::IsNullOrEmpty(code)) return;
        String^ file = Path::Combine(_root, code + ".json");
        if (!File::Exists(file)) return;

        try {
            JsonValue^ json = JsonReader::ParseFile(file);
            if (json == nullptr || !json->IsObject()) return;

            for each (KeyValuePair<String^, JsonValue^> kv in json->ObjValue) {
                String^ key = kv.Key;
                JsonValue^ v = kv.Value;
                if (v != nullptr && v->IsString()) {
                    target[key] = v->StrValue;
                }
            }
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine(
                "LocalizationManager: ошибка чтения " + file + ": " + ex->Message);
        }
    }

    // ---------------------------------------------------------
    // Инициализация: регистрируем локали + грузим английский fallback.
    // ---------------------------------------------------------
    void LocalizationManager::Initialize(String^ resourcesRoot) {
        _root = resourcesRoot;
        RegisterBuiltInLocales();
        _fallback = gcnew Dictionary<String^, String^>(StringComparer::Ordinal);
        _strings  = gcnew Dictionary<String^, String^>(StringComparer::Ordinal);
        LoadLocaleFile("en", _fallback);
        SetLocale("ru");
    }

    bool LocalizationManager::SetLocale(String^ code) {
        if (String::IsNullOrEmpty(code)) code = "en";
        bool exact = _locales != nullptr && _locales->ContainsKey(code);

        // Если точного нет, пробуем базовый язык до '-'
        if (!exact) {
            int dash = code->IndexOf('-');
            if (dash > 0) {
                String^ base = code->Substring(0, dash);
                if (_locales->ContainsKey(base)) {
                    code = base;
                    exact = true;
                }
            }
        }
        if (!exact) code = "en";

        _currentCode = code;
        _strings->Clear();
        LoadLocaleFile(code, _strings);
        return exact;
    }

    String^ LocalizationManager::T(String^ key) {
        if (key == nullptr) return "";
        String^ v = nullptr;
        if (_strings != nullptr && _strings->TryGetValue(key, v) && !String::IsNullOrEmpty(v)) return v;
        if (_fallback != nullptr && _fallback->TryGetValue(key, v) && !String::IsNullOrEmpty(v)) return v;
        return key;
    }

    String^ LocalizationManager::T(String^ key, ... array<Object^>^ args) {
        String^ tpl = T(key);
        try {
            return String::Format(tpl, args);
        } catch (FormatException^) {
            return tpl;
        }
    }

    String^ LocalizationManager::CurrentCode::get() {
        return _currentCode;
    }

    LocaleInfo^ LocalizationManager::Current::get() {
        if (_locales != nullptr && _currentCode != nullptr &&
            _locales->ContainsKey(_currentCode)) {
            return _locales[_currentCode];
        }
        return nullptr;
    }

    List<LocaleInfo^>^ LocalizationManager::ListLocales() {
        List<LocaleInfo^>^ list = gcnew List<LocaleInfo^>();
        if (_locales == nullptr) return list;
        for each (KeyValuePair<String^, LocaleInfo^> kv in _locales) list->Add(kv.Value);
        return list;
    }

    Font^ LocalizationManager::GetUiFont(float size) {
        return GetUiFont(size, FontStyle::Regular);
    }

    Font^ LocalizationManager::GetUiFont(float size, FontStyle style) {
        LocaleInfo^ info = Current;
        String^ family = info != nullptr ? ResolveFontForScript(info->Script) : "Segoe UI";

        // Проверяем, что шрифт действительно есть в системе.
        try {
            FontFamily^ ff = gcnew FontFamily(family);
            return gcnew Font(ff, size, style, GraphicsUnit::Point);
        } catch (Exception^) {
            return gcnew Font("Segoe UI", size, style, GraphicsUnit::Point);
        }
    }

    // Применить шрифт и направление текста ко всем дочерним элементам формы.
    static void ApplyToControl(Control^ ctrl, Font^ font, bool rtl) {
        try {
            ctrl->Font = font;
        } catch (Exception^) {
            // Некоторые контролы не поддерживают изменение шрифта
        }

        try {
            if (rtl) {
                ctrl->RightToLeft = RightToLeft::Yes;
            } else {
                ctrl->RightToLeft = RightToLeft::No;
            }
        } catch (Exception^) {
            // Некоторые контролы не поддерживают RightToLeft
        }

        for each (Control^ child in ctrl->Controls) {
            ApplyToControl(child, font, rtl);
        }
    }

    void LocalizationManager::ApplyTo(Form^ form) {
        if (form == nullptr) return;
        LocaleInfo^ info = Current;
        bool rtl = info != nullptr && info->Rtl;
        Font^ font = GetUiFont(form->Font != nullptr ? form->Font->Size : 9.0f);
        ApplyToControl(form, font, rtl);
        form->RightToLeftLayout = rtl;
    }
}
