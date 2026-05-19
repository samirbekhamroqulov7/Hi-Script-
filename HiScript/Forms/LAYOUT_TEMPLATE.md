// Шаблон для всех форм — поместить в OnLoad или после InitializeComponent()

#pragma once
// Убедитесь, что форма имеет:
// 1. ClientSize установлен явно (не полагайтесь на AutoSize)
// 2. StartPosition = FormStartPosition::CenterScreen
// 3. Все контролы имеют явные Left, Top, Width, Height
// 4. FormBorderStyle = FixedSingle (для фиксированного размера)

// ПРИМЕР ДЛЯ КАЖДОЙ ФОРМЫ:
/*

public ref class MyForm : public System::Windows::Forms::Form
{
public:
    MyForm(/* параметры */)
    {
        InitializeComponent();

        // 1. Установить явный размер
        this->ClientSize = System::Drawing::Size(800, 600);

        // 2. Центрировать форму
        this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;

        // 3. Запретить ресайз
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        this->MaximizeBox = false;

        // 4. Использовать FormLayoutHelper для правильного размещения
        HiScript::FormLayoutHelper::AnchorButtonsAtBottom(this, 16);
        HiScript::FormLayoutHelper::FixOutOfBoundsControls(this);

        // 5. Регистрировать форму для локализации
        this->Tag = "title:form_key";
        HiScript::LocalizationManager::RegisterForm(this);
        HiScript::LocalizationManager::ApplyTo(this);
    }

protected:
    ~MyForm()
    {
        HiScript::LocalizationManager::UnregisterForm(this);
        if (components) delete components;
    }

private:
    System::ComponentModel::IContainer^ components;

    void InitializeComponent(void)
    {
        this->components = gcnew System::ComponentModel::Container();

        // Установить свойства ВСЕХ контролов явно
        // ПРАВИЛЬНО:
        this->btnOk->Location = System::Drawing::Point(600, 550);
        this->btnOk->Size = System::Drawing::Size(150, 40);

        // НЕПРАВИЛЬНО (автоматический размер):
        // this->btnOk->AutoSize = true;

        // ...остальные контролы...

        this->ResumeLayout(false);
    }
};

*/
