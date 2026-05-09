// =============================================================
// Human Resource Machine Clone — точка входа
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Globalization;
using namespace System::Windows::Forms;

#include "Forms/SplashForm.h"
#include "Forms/LevelSelectForm.h"
#include "Forms/GameForm.h"

// ----- Реализация навигации между формами -----

void HiScript::SplashForm::OnPlayClick(Object^, EventArgs^) {
    this->Hide();
    auto selectForm = gcnew HiScript::LevelSelectForm();
    selectForm->ShowDialog();
    this->Show();
}

void HiScript::LevelSelectForm::OpenLevel(int index) {
    if (index < 0 || index >= levels->Count) return;
    this->Hide();
    auto gameForm = gcnew HiScript::GameForm(levels[index]);
    gameForm->ShowDialog();
    this->Show();
}

[STAThreadAttribute]
int main(array<String^>^ /*args*/) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    System::Threading::Thread::CurrentThread->CurrentUICulture = gcnew CultureInfo("ru");
    CultureInfo::DefaultThreadCurrentUICulture = gcnew CultureInfo("ru");

    Application::Run(gcnew HiScript::SplashForm());
    return 0;
}
