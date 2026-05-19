// =============================================================
// Hi Script! — точка входа в приложение.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
//
// Запуск:
//   1. ConfigureBrowserEmulation() → перевод встроенного WebBrowser
//      (он же IE) в режим IE11 edge (11001) — без этого современный YouTube
//      не работает.
//   2. Application::EnableVisualStyles + SetCompatibleTextRenderingDefault(false)
//      → ClearType-рендеринг текста и нормальная Unicode-отрисовка.
//   3. CultureInfo::DefaultThreadCurrentUICulture = saved/ru → отсутствие
//      кракозябр и корректная локализация по умолчанию.
//   4. LocalizationManager::Initialize(...) → загрузка JSON-локалей.
//   5. ContentLoader::ContentRoot = ./Content → XML-уроки.
//   6. TimerService::Start() → глобальный 60FPS таймер.
//   7. Запуск SplashForm, далее ProfileForm/MainMenuForm.
// =============================================================

using namespace System;
using namespace System::IO;
using namespace System::Globalization;
using namespace System::Windows::Forms;

#include "Localization/LocalizationManager.h"
#include "Services/TimerService.h"
#include "Services/SoundService.h"
#include "Data/ContentLoader.h"
#include "Theme.h"
#include "Data/DatabaseManager.h"
#include "Forms/SplashForm.h"

// FEATURE_BROWSER_EMULATION значения:
//   7000  = IE7  (по умолчанию для приложений — этим объясняется, что YouTube
//                 не показывал видео в WebBrowser-контроле)
//   8000  = IE8
//   9000  = IE9
//   10001 = IE10 forced edge mode
//   11001 = IE11 edge mode (рекомендуется для современного веба)
static const int kIE11EdgeMode = 11001;

// Прописываем FEATURE_BROWSER_EMULATION ДО создания любых WebBrowser-контролов.
// Если делать это в конструкторе формы (как было раньше), значение применится
// только при следующем запуске приложения, поэтому первый сеанс останется
// в IE7-режиме и YouTube не загрузится. Делаем здесь, в самом начале main().
static void ConfigureBrowserEmulation() {
    try {
        String^ subKey =
            L"Software\\Microsoft\\Internet Explorer\\Main\\FeatureControl\\FEATURE_BROWSER_EMULATION";

        Microsoft::Win32::RegistryKey^ key = Microsoft::Win32::Registry::CurrentUser->OpenSubKey(subKey, true);
        if (key == nullptr) {
            key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(subKey);
        }
        if (key == nullptr) return;

        // Прописываем для двух возможных имён исполняемого файла:
        //   • реального .exe (например HiScript.exe)
        //   • vshost-обёртки Visual Studio (HiScript.vshost.exe), чтобы Debug-запуск
        //     из VS тоже видел IE11.
        String^ exeName = System::IO::Path::GetFileName(Application::ExecutablePath);
        key->SetValue(exeName, kIE11EdgeMode, Microsoft::Win32::RegistryValueKind::DWord);

        String^ baseName = System::IO::Path::GetFileNameWithoutExtension(exeName);
        String^ vshostName = baseName + ".vshost.exe";
        key->SetValue(vshostName, kIE11EdgeMode, Microsoft::Win32::RegistryValueKind::DWord);

        key->Close();
    } catch (Exception^ ex) {
        System::Diagnostics::Debug::WriteLine("main: ConfigureBrowserEmulation failed: " + ex->Message);
    }
}

[STAThreadAttribute]
int main(array<String^>^ /*args*/) {
    // 1. Первое действие: переключаем встроенный WebBrowser в IE11 edge
    //    режим. Это нужно сделать ДО того, как WinForms создаст любой
    //    WebBrowser-контрол, иначе YouTube будет рендериться в IE7 и
    //    не покажется.
    ConfigureBrowserEmulation();

    // 2. Включаем визуальные стили + современный text-rendering, чтобы
    //    Windows Forms корректно рисовал Unicode (Cyrillic/CJK/Arabic) без кракозябр.
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // 3. По умолчанию ставим RU для UI и InvariantCulture для парсинга чисел/дат
    //    (важно, чтобы сериализация плавающей точки не превращалась в ',' в локалях
    //    с десятичной запятой, что ломает JSON и XML).
    String^ savedLocale = HiScript::DatabaseManager::GetSetting("ui.locale", "ru");
    if (String::IsNullOrEmpty(savedLocale)) savedLocale = "ru";
    try {
        System::Threading::Thread::CurrentThread->CurrentUICulture = gcnew CultureInfo(savedLocale);
        CultureInfo::DefaultThreadCurrentUICulture = gcnew CultureInfo(savedLocale);
    } catch (...) {
        System::Threading::Thread::CurrentThread->CurrentUICulture = gcnew CultureInfo("ru");
        CultureInfo::DefaultThreadCurrentUICulture = gcnew CultureInfo("ru");
    }

    String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;

    // 4. Локализация
    String^ locDir = Path::Combine(baseDir, "Localization");
    HiScript::LocalizationManager::Initialize(locDir);
    HiScript::LocalizationManager::SetLocale(savedLocale);

    // 5. Контент
    HiScript::ContentLoader::ContentRoot = Path::Combine(baseDir, "Content");

    // 6. Тема и звук
    HiScript::Theme::SetTheme(HiScript::DatabaseManager::GetSetting("app.theme", "neon"));
    HiScript::SoundService::LoadSettings();
    HiScript::SoundService::StartBackground();

    // 7. Таймер для анимаций
    HiScript::TimerService::Start();

    // 8. Старт UI
    Application::Run(gcnew HiScript::SplashForm());
    HiScript::SoundService::StopBackground();
    return 0;
}
