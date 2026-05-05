// =============================================================
// Hi Script! — точка входа в приложение.
// Разработчик: Hamroqulov Samirbek
//
// Запуск:
//   1. Application::EnableVisualStyles + SetCompatibleTextRenderingDefault(false)
//      → ClearType-рендеринг текста и нормальная Unicode-отрисовка.
//   2. CultureInfo::DefaultThreadCurrentUICulture = "ru" → отсутствие
//      кракозябр и корректная локализация по умолчанию.
//   3. LocalizationManager::Initialize(...) → загрузка JSON-локалей.
//   4. ContentLoader::ContentRoot = ./Content → XML-уроки.
//   5. TimerService::Start() → глобальный 60FPS таймер.
//   6. Запуск SplashForm, далее ProfileForm/MainMenuForm.
// =============================================================

using namespace System;
using namespace System::IO;
using namespace System::Globalization;
using namespace System::Windows::Forms;

#include "Localization/LocalizationManager.h"
#include "Services/TimerService.h"
#include "Services/SoundService.h"
#include "Data/ContentLoader.h"
#include "Forms/SplashForm.h"

[STAThreadAttribute]
int main(array<String^>^ /*args*/) {
    // 1. Включаем визуальные стили + современный text-rendering, чтобы
    //    Windows Forms корректно рисовал Unicode (Cyrillic/CJK/Arabic) без кракозябр.
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // 2. По умолчанию ставим RU для UI и InvariantCulture для парсинга чисел/дат
    //    (важно, чтобы сериализация плавающей точки не превращалась в ',' в локалях
    //    с десятичной запятой, что ломает JSON и XML).
    System::Threading::Thread::CurrentThread->CurrentUICulture = gcnew CultureInfo("ru");
    CultureInfo::DefaultThreadCurrentUICulture = gcnew CultureInfo("ru");

    String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;

    // 3. Локализация
    String^ locDir = Path::Combine(baseDir, "Localization");
    HiScript::LocalizationManager::Initialize(locDir);
    HiScript::LocalizationManager::SetLocale("ru");

    // 4. Контент
    HiScript::ContentLoader::ContentRoot = Path::Combine(baseDir, "Content");

    // 5. Таймер для анимаций
    HiScript::TimerService::Start();

    // 6. Старт UI
    Application::Run(gcnew HiScript::SplashForm());
    return 0;
}
