#pragma once
// =============================================================
// Hi Script! — вспомогательный класс для управления макетом форм
// Автоматически регулирует размеры и позиции контролов
// =============================================================

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class FormLayoutHelper abstract sealed {
    public:
        // Применить оптимальный размер к форме
        static void SetOptimalSize(Form^ form, int width, int height) {
            if (form == nullptr) return;

            // Максимальный размер из экрана
            Screen^ screen = Screen::FromControl(form);
            int maxWidth = screen->WorkingArea.Width;
            int maxHeight = screen->WorkingArea.Height;

            // Ограничиваем размер
            if (width > maxWidth) width = maxWidth - 40;
            if (height > maxHeight) height = maxHeight - 40;

            form->ClientSize = System::Drawing::Size(width, height);
            form->StartPosition = FormStartPosition::CenterScreen;
        }

        // Авто-расчёт минимального размера по контролам
        static void AutoSizeToContent(Form^ form) {
            if (form == nullptr || form->Controls->Count == 0) return;

            int maxX = 32;
            int maxY = 32;

            for each (Control^ ctrl in form->Controls) {
                if (ctrl == nullptr || !ctrl->Visible) continue;

                int ctrlRight = ctrl->Location.X + ctrl->Width + 16;
                int ctrlBottom = ctrl->Location.Y + ctrl->Height + 16;

                if (ctrlRight > maxX) maxX = ctrlRight;
                if (ctrlBottom > maxY) maxY = ctrlBottom;
            }

            SetOptimalSize(form, maxX, maxY);
        }

        // Применить правильный якорь для кнопок (всегда внизу)
        static void AnchorButtonsAtBottom(Form^ form, int bottomMargin) {
            if (form == nullptr) return;

            for each (Control^ ctrl in form->Controls) {
                Button^ btn = dynamic_cast<Button^>(ctrl);
                if (btn != nullptr) {
                    btn->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
                    btn->Top = form->ClientSize.Height - btn->Height - bottomMargin;
                }

                // Кастомные кнопки
                HiScript::NeonButton^ neonBtn = dynamic_cast<HiScript::NeonButton^>(ctrl);
                if (neonBtn != nullptr) {
                    neonBtn->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
                    neonBtn->Top = form->ClientSize.Height - neonBtn->Height - bottomMargin;
                }
            }
        }

        // Центрировать контрол по горизонтали
        static void CenterHorizontally(Form^ form, Control^ ctrl) {
            if (form == nullptr || ctrl == nullptr) return;
            int x = (form->ClientSize.Width - ctrl->Width) / 2;
            if (x < 0) x = 0;
            ctrl->Left = x;
        }

        // Центрировать контрол по вертикали
        static void CenterVertically(Form^ form, Control^ ctrl) {
            if (form == nullptr || ctrl == nullptr) return;
            int y = (form->ClientSize.Height - ctrl->Height) / 2;
            if (y < 0) y = 0;
            ctrl->Top = y;
        }

        // Центрировать контрол по центру формы
        static void Center(Form^ form, Control^ ctrl) {
            CenterHorizontally(form, ctrl);
            CenterVertically(form, ctrl);
        }

        // Применить правильный якорь для прокручиваемого контента
        static void AnchorScrollableContent(Form^ form, Control^ scrollPanel) {
            if (form == nullptr || scrollPanel == nullptr) return;

            scrollPanel->Anchor = AnchorStyles::Top | AnchorStyles::Left | 
                                 AnchorStyles::Right | AnchorStyles::Bottom;
            scrollPanel->Left = 0;
            scrollPanel->Top = 0;
            scrollPanel->Width = form->ClientSize.Width;
            scrollPanel->Height = form->ClientSize.Height;
        }

        // Применить правильный якорь для заголовка (вверху, не двигается)
        static void AnchorHeaderAtTop(Form^ form, Control^ header, int height) {
            if (form == nullptr || header == nullptr) return;

            header->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            header->Left = 0;
            header->Top = 0;
            header->Width = form->ClientSize.Width;
            header->Height = height;
        }

        // Применить правильный якорь для футера (внизу, не двигается)
        static void AnchorFooterAtBottom(Form^ form, Control^ footer, int height) {
            if (form == nullptr || footer == nullptr) return;

            footer->Anchor = AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
            footer->Left = 0;
            footer->Top = form->ClientSize.Height - height;
            footer->Width = form->ClientSize.Width;
            footer->Height = height;
        }

        // Назначить одинаковую ширину множеству контролов
        static void SetUniformWidth(... array<Control^>^ controls) {
            if (controls == nullptr || controls->Length == 0) return;

            int maxWidth = 0;
            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr && ctrl->Width > maxWidth) {
                    maxWidth = ctrl->Width;
                }
            }

            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr) {
                    ctrl->Width = maxWidth;
                }
            }
        }

        // Назначить одинаковую высоту множеству контролов
        static void SetUniformHeight(... array<Control^>^ controls) {
            if (controls == nullptr || controls->Length == 0) return;

            int maxHeight = 0;
            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr && ctrl->Height > maxHeight) {
                    maxHeight = ctrl->Height;
                }
            }

            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr) {
                    ctrl->Height = maxHeight;
                }
            }
        }

        // Распределить контролы вертикально с равным промежутком
        static void DistributeVertically(Form^ form, int topMargin, int spacing, ... array<Control^>^ controls) {
            if (form == nullptr || controls == nullptr) return;

            int y = topMargin;
            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr) {
                    ctrl->Top = y;
                    y += ctrl->Height + spacing;
                }
            }
        }

        // Распределить контролы горизонтально с равным промежутком
        static void DistributeHorizontally(Form^ form, int leftMargin, int spacing, ... array<Control^>^ controls) {
            if (form == nullptr || controls == nullptr) return;

            int x = leftMargin;
            for each (Control^ ctrl in controls) {
                if (ctrl != nullptr) {
                    ctrl->Left = x;
                    x += ctrl->Width + spacing;
                }
            }
        }

        // Проверить выход контролов за границы формы
        static bool ValidateLayout(Form^ form) {
            if (form == nullptr) return true;

            for each (Control^ ctrl in form->Controls) {
                if (ctrl == nullptr || !ctrl->Visible) continue;

                if (ctrl->Left < 0 || ctrl->Top < 0 ||
                    ctrl->Right > form->ClientSize.Width ||
                    ctrl->Bottom > form->ClientSize.Height) {
                    return false;
                }
            }
            return true;
        }

        // Переместить все контролы, которые выходят за границы
        static void FixOutOfBoundsControls(Form^ form) {
            if (form == nullptr) return;

            for each (Control^ ctrl in form->Controls) {
                if (ctrl == nullptr || !ctrl->Visible) continue;

                if (ctrl->Left < 0) ctrl->Left = 0;
                if (ctrl->Top < 0) ctrl->Top = 0;
                if (ctrl->Right > form->ClientSize.Width) {
                    ctrl->Left = form->ClientSize.Width - ctrl->Width;
                    if (ctrl->Left < 0) ctrl->Left = 0;
                }
                if (ctrl->Bottom > form->ClientSize.Height) {
                    ctrl->Top = form->ClientSize.Height - ctrl->Height;
                    if (ctrl->Top < 0) ctrl->Top = 0;
                }
            }
        }
    };
}
