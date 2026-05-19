#pragma once
//
// GameRenderPanel.h
// =====================================================================
// A double-buffered managed Panel that renders the HRM game state with
// GDI+ (System::Drawing::Drawing2D). Talks to the unmanaged HRM::Engine
// through a raw pointer.
//
// Visual layout (top-down "flat-design" with subtle drop shadows):
//
//     +---------------------------------------------------+
//     |  INBOX                FLOOR                OUTBOX |
//     |  [ 7]                +---+---+---+         [...]  |
//     |  [ 3]                | 0 | 1 | 2 |         [...]  |
//     |  [ 5]                +---+---+---+         [...]  |
//     |                      | 3 | 4 | 5 |                |
//     |                      +---+---+---+                |
//     |                      | 6 | 7 | 8 |                |
//     |                      +---+---+---+                |
//     |                          [worker]                 |
//     +---------------------------------------------------+
//
// Worker movement is animated by linear interpolation (LERP) at 60 FPS
// driven by a Timer in MyForm. We expose moveTo(...) so MyForm can tell
// us where the worker should be heading (after each engine.step()).
// =====================================================================

#include "../Engine/GameCore.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;

    public ref class GameRenderPanel : public Panel
    {
    public:
        GameRenderPanel()
            : m_engine(nullptr),
              m_curX(0.0f), m_curY(0.0f),
              m_tgtX(0.0f), m_tgtY(0.0f),
              m_walkPhase(0.0f),
              m_currentLine(-1),
              m_showWinOverlay(false),
              m_showFailOverlay(false)
        {
            this->SetStyle(
                ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::AllPaintingInWmPaint |
                ControlStyles::UserPaint |
                ControlStyles::ResizeRedraw,
                true);
            this->DoubleBuffered = true;
            this->BackColor = Color::FromArgb(40, 44, 52);
        }

        void attachEngine(HRM::Engine* eng) {
            m_engine = eng;
            recenterWorker();
        }

        // Called by MyForm every 16ms.
        void tick() {
            // Smoothly approach the target.
            float dx = m_tgtX - m_curX;
            float dy = m_tgtY - m_curY;
            float dist = (float)Math::Sqrt(dx * dx + dy * dy);
            if (dist < 0.5f) {
                m_curX = m_tgtX;
                m_curY = m_tgtY;
            } else {
                m_curX += dx * 0.18f;
                m_curY += dy * 0.18f;
                m_walkPhase += 0.25f;
                if (m_walkPhase > 1000.0f) m_walkPhase = 0.0f;
            }
            this->Invalidate();
        }

        bool isWorkerStill() {
            float dx = m_tgtX - m_curX;
            float dy = m_tgtY - m_curY;
            return (dx * dx + dy * dy) < 1.0f;
        }

        // Tell the worker where to go (target = engine.lastMoveTarget).
        void moveTo(HRM::Target tgt, int cell) {
            float x, y;
            getStationPoint(tgt, cell, x, y);
            m_tgtX = x;
            m_tgtY = y;
        }

        void recenterWorker() {
            // Place worker at inbox station initially.
            float x, y;
            getStationPoint(HRM::Target::Inbox, -1, x, y);
            m_curX = m_tgtX = x;
            m_curY = m_tgtY = y;
            this->Invalidate();
        }

        // Highlight the program line currently executing (matches the
        // ListBox in MyForm). -1 = none.
        void setCurrentLine(int line) { m_currentLine = line; }

        void setWinOverlay(bool show)  { m_showWinOverlay = show;  this->Invalidate(); }
        void setFailOverlay(bool show) { m_showFailOverlay = show; this->Invalidate(); }

    protected:
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode      = SmoothingMode::AntiAlias;
            g->InterpolationMode  = InterpolationMode::HighQualityBicubic;
            g->TextRenderingHint  = TextRenderingHint::ClearTypeGridFit;

            drawBackground(g);
            if (m_engine == nullptr) return;

            drawInbox(g);
            drawOutbox(g);
            drawFloor(g);
            drawWorker(g);
            drawHud(g);

            if (m_showWinOverlay)  drawOverlay(g, L"LEVEL COMPLETE!", Color::FromArgb(40, 167, 69));
            if (m_showFailOverlay) drawOverlay(g, L"INCORRECT - TRY AGAIN", Color::FromArgb(220, 53, 69));
        }

        virtual void OnResize(EventArgs^ e) override {
            Panel::OnResize(e);
            // Snap worker so it doesn't fly across the panel after resize.
            recenterWorker();
        }

    private:
        HRM::Engine* m_engine;

        // Worker position in pixels (smoothly lerps toward target).
        float m_curX, m_curY;
        float m_tgtX, m_tgtY;
        float m_walkPhase;

        int   m_currentLine;
        bool  m_showWinOverlay;
        bool  m_showFailOverlay;

        // ----- Layout helpers --------------------------------------
        // The three "zones" (inbox column, floor grid, outbox column)
        // are computed from current panel size every paint so the
        // layout stays responsive.
        property int InboxX        { int get() { return 70; } }
        property int OutboxX       { int get() { return this->ClientSize.Width - 70 - cellSize(); } }
        property int CellPad       { int get() { return 10; } }

        int cellSize() {
            if (m_engine == nullptr) return 80;
            int rows = m_engine->level().floorRows;
            int cols = m_engine->level().floorCols;
            int byW = (this->ClientSize.Width  - 320) / (cols == 0 ? 1 : cols);
            int byH = (this->ClientSize.Height - 140) / (rows == 0 ? 1 : rows);
            int s = byW < byH ? byW : byH;
            if (s < 50)  s = 50;
            if (s > 110) s = 110;
            return s;
        }

        void floorOrigin(int% ox, int% oy) {
            int rows = m_engine->level().floorRows;
            int cols = m_engine->level().floorCols;
            int cs = cellSize();
            ox = (this->ClientSize.Width  - cols * cs) / 2;
            oy = (this->ClientSize.Height - rows * cs) / 2 + 10;
        }

        void floorCellRect(int idx, int% x, int% y, int% w, int% h) {
            int rows = m_engine->level().floorRows;
            int cols = m_engine->level().floorCols;
            int cs   = cellSize();
            int ox, oy; floorOrigin(ox, oy);
            int r = idx / cols;
            int c = idx % cols;
            x = ox + c * cs + CellPad / 2;
            y = oy + r * cs + CellPad / 2;
            w = cs - CellPad;
            h = cs - CellPad;
        }

        // Returns pixel position of "where the worker stands" when at
        // a given target.  cell is ignored for Inbox/Outbox.
        void getStationPoint(HRM::Target t, int cell, float% px, float% py) {
            if (m_engine == nullptr) {
                px = (float)(this->ClientSize.Width / 2);
                py = (float)(this->ClientSize.Height / 2);
                return;
            }
            switch (t) {
            case HRM::Target::Inbox:
            {
                int ox, oy; floorOrigin(ox, oy);
                px = (float)(ox - 60);
                py = (float)(oy + (m_engine->level().floorRows * cellSize()) / 2);
                return;
            }
            case HRM::Target::Outbox:
            {
                int ox, oy; floorOrigin(ox, oy);
                int cs = cellSize();
                px = (float)(ox + m_engine->level().floorCols * cs + 60);
                py = (float)(oy + (m_engine->level().floorRows * cs) / 2);
                return;
            }
            case HRM::Target::Floor:
            {
                int x, y, w, h;
                floorCellRect(cell, x, y, w, h);
                px = (float)(x + w / 2);
                py = (float)(y + h / 2);
                return;
            }
            default:
            {
                // Default to inbox.
                int ox, oy; floorOrigin(ox, oy);
                px = (float)(ox - 60);
                py = (float)(oy + (m_engine->level().floorRows * cellSize()) / 2);
                return;
            }
            }
        }

        // ----- Drawing primitives ----------------------------------
        void drawBackground(Graphics^ g) {
            Rectangle r = this->ClientRectangle;
            LinearGradientBrush^ bg = gcnew LinearGradientBrush(
                r,
                Color::FromArgb(40, 44, 52),
                Color::FromArgb(28, 31, 37),
                LinearGradientMode::Vertical);
            g->FillRectangle(bg, r);
        }

        GraphicsPath^ roundedRect(float x, float y, float w, float h, float radius) {
            GraphicsPath^ path = gcnew GraphicsPath();
            float d = radius * 2.0f;
            path->AddArc(x,           y,           d, d, 180, 90);
            path->AddArc(x + w - d,   y,           d, d, 270, 90);
            path->AddArc(x + w - d,   y + h - d,   d, d,   0, 90);
            path->AddArc(x,           y + h - d,   d, d,  90, 90);
            path->CloseFigure();
            return path;
        }

        void drawShadow(Graphics^ g, GraphicsPath^ path, int alpha) {
            // Quick & cheap drop shadow: translate path down-right by
            // 4 px and draw a semi-transparent black silhouette.
            Matrix^ m = gcnew Matrix();
            m->Translate(4.0f, 5.0f);
            GraphicsPath^ shadow = (GraphicsPath^)path->Clone();
            shadow->Transform(m);
            SolidBrush^ b = gcnew SolidBrush(Color::FromArgb(alpha, 0, 0, 0));
            g->FillPath(b, shadow);
        }

        void drawValueBox(Graphics^ g, float x, float y, float size, HRM::Value v) {
            GraphicsPath^ path = roundedRect(x, y, size, size, 8.0f);
            drawShadow(g, path, 90);

            Color c1 = v.isChar ? Color::FromArgb(255, 152, 0)
                                : Color::FromArgb(78, 154, 241);
            Color c2 = v.isChar ? Color::FromArgb(255, 87,  34)
                                : Color::FromArgb(53,  98, 176);
            LinearGradientBrush^ b = gcnew LinearGradientBrush(
                RectangleF(x, y, size, size),
                c1, c2, LinearGradientMode::Vertical);
            g->FillPath(b, path);
            Pen^ p = gcnew Pen(Color::FromArgb(220, 230, 240, 255), 1.5f);
            g->DrawPath(p, path);

            String^ s = gcnew String(v.toStr().c_str());
            Drawing::Font^ font = gcnew Drawing::Font(L"Segoe UI", size * 0.40f, FontStyle::Bold,
                                    GraphicsUnit::Pixel);
            StringFormat^ fmt = gcnew StringFormat();
            fmt->Alignment     = StringAlignment::Center;
            fmt->LineAlignment = StringAlignment::Center;
            g->DrawString(s, font, Brushes::White,
                          RectangleF(x, y, size, size), fmt);
        }

        void drawFloor(Graphics^ g) {
            int rows = m_engine->level().floorRows;
            int cols = m_engine->level().floorCols;
            int cs   = cellSize();
            int ox, oy; floorOrigin(ox, oy);

            // Faint platform behind the cells.
            GraphicsPath^ pl = roundedRect(
                (float)(ox - 14), (float)(oy - 14),
                (float)(cols * cs + 28), (float)(rows * cs + 28),
                14.0f);
            SolidBrush^ pb = gcnew SolidBrush(Color::FromArgb(50, 0, 0, 0));
            g->FillPath(pb, pl);

            for (int i = 0; i < rows * cols; ++i) {
                int x, y, w, h;
                floorCellRect(i, x, y, w, h);
                GraphicsPath^ path = roundedRect((float)x, (float)y,
                                                 (float)w, (float)h, 8.0f);
                LinearGradientBrush^ b = gcnew LinearGradientBrush(
                    Rectangle(x, y, w, h),
                    Color::FromArgb(86, 92, 104),
                    Color::FromArgb(52, 58, 70),
                    LinearGradientMode::Vertical);
                g->FillPath(b, path);
                Pen^ p = gcnew Pen(Color::FromArgb(180, 30, 34, 42), 1.5f);
                g->DrawPath(p, path);

                // Address (small, bottom-right corner).
                String^ addr = i.ToString();
                Drawing::Font^ smallF = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold,
                                          GraphicsUnit::Pixel);
                SolidBrush^ addrB = gcnew SolidBrush(Color::FromArgb(140, 200, 210, 230));
                g->DrawString(addr, smallF, addrB,
                              (float)(x + w - 18), (float)(y + h - 16));

                // User-supplied text label (e.g. "tmp", "a").
                if (i < (int)m_engine->level().floorLabels.size() &&
                    !m_engine->level().floorLabels[i].empty()) {
                    String^ lbl = gcnew String(m_engine->level().floorLabels[i].c_str());
                    Drawing::Font^ lblF = gcnew Drawing::Font(L"Segoe UI", 11.0f, FontStyle::Italic,
                                            GraphicsUnit::Pixel);
                    SolidBrush^ lblB = gcnew SolidBrush(Color::FromArgb(180, 240, 240, 240));
                    g->DrawString(lbl, lblF, lblB, (float)(x + 4), (float)(y + 2));
                }

                // Value sitting on the tile?
                if (i < (int)m_engine->floor().size() &&
                    !m_engine->floor()[i].empty) {
                    float pad = w * 0.18f;
                    drawValueBox(g, (float)x + pad, (float)y + pad,
                                 (float)w - 2 * pad, m_engine->floor()[i]);
                }
            }
        }

        void drawInbox(Graphics^ g) {
            int ox, oy; floorOrigin(ox, oy);
            int cs = cellSize();
            int rows = m_engine->level().floorRows;
            int colX = ox - 100;
            int topY = oy - 6;
            int boxW = 56;
            int boxH = 50;

            // Header.
            Drawing::Font^ hf = gcnew Drawing::Font(L"Segoe UI", 12.0f, FontStyle::Bold,
                                  GraphicsUnit::Pixel);
            g->DrawString(L"INBOX", hf, Brushes::White,
                          (float)(colX - 6), (float)(topY - 24));

            // Conveyor backdrop.
            int colH = rows * cs + 10;
            GraphicsPath^ bp = roundedRect((float)(colX - 8),
                                           (float)(topY - 4),
                                           (float)(boxW + 16),
                                           (float)(colH),
                                           8.0f);
            SolidBrush^ bb = gcnew SolidBrush(Color::FromArgb(60, 0, 0, 0));
            g->FillPath(bb, bp);

            int idx = m_engine->inboxIndex();
            int remain = (int)m_engine->inbox().size() - idx;
            int maxShow = colH / (boxH + 6);
            if (maxShow < 1) maxShow = 1;
            int n = remain > maxShow ? maxShow : remain;
            for (int i = 0; i < n; ++i) {
                drawValueBox(g, (float)colX, (float)(topY + i * (boxH + 6)),
                             (float)boxW, m_engine->inbox()[idx + i]);
            }
            if (remain > maxShow) {
                String^ more = String::Format(L"+{0}", remain - maxShow);
                Drawing::Font^ mf = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Regular,
                                      GraphicsUnit::Pixel);
                g->DrawString(more, mf, Brushes::White,
                              (float)(colX + 4), (float)(topY + n * (boxH + 6)));
            }
        }

        void drawOutbox(Graphics^ g) {
            int ox, oy; floorOrigin(ox, oy);
            int cs = cellSize();
            int cols = m_engine->level().floorCols;
            int rows = m_engine->level().floorRows;
            int colX = ox + cols * cs + 44;
            int topY = oy - 6;
            int boxW = 56;
            int boxH = 50;

            Drawing::Font^ hf = gcnew Drawing::Font(L"Segoe UI", 12.0f, FontStyle::Bold,
                                  GraphicsUnit::Pixel);
            g->DrawString(L"OUTBOX", hf, Brushes::White,
                          (float)(colX - 6), (float)(topY - 24));

            int colH = rows * cs + 10;
            GraphicsPath^ bp = roundedRect((float)(colX - 8),
                                           (float)(topY - 4),
                                           (float)(boxW + 16),
                                           (float)(colH),
                                           8.0f);
            SolidBrush^ bb = gcnew SolidBrush(Color::FromArgb(60, 0, 0, 0));
            g->FillPath(bb, bp);

            int total = (int)m_engine->outbox().size();
            int maxShow = colH / (boxH + 6);
            if (maxShow < 1) maxShow = 1;
            int start = total > maxShow ? total - maxShow : 0;
            for (int i = start; i < total; ++i) {
                drawValueBox(g, (float)colX,
                             (float)(topY + (i - start) * (boxH + 6)),
                             (float)boxW, m_engine->outbox()[i]);
            }
        }

        void drawWorker(Graphics^ g) {
            float w = (float)cellSize() * 0.45f;
            float h = (float)cellSize() * 0.65f;
            float bob = (float)Math::Sin((double)m_walkPhase) * 3.0f;
            if (isWorkerStill()) bob = 0.0f;

            float x = m_curX - w / 2;
            float y = m_curY - h / 2 + bob;

            // Shadow on the floor.
            SolidBrush^ sh = gcnew SolidBrush(Color::FromArgb(110, 0, 0, 0));
            g->FillEllipse(sh, x + 4.0f, y + h - 6.0f, w, 10.0f);

            // Body (rounded rectangle).
            GraphicsPath^ body = roundedRect(x + w * 0.10f, y + h * 0.30f,
                                             w * 0.80f, h * 0.55f, 6.0f);
            LinearGradientBrush^ bb = gcnew LinearGradientBrush(
                RectangleF(x, y, w, h),
                Color::FromArgb(255, 99, 132),
                Color::FromArgb(200, 50, 80),
                LinearGradientMode::Vertical);
            g->FillPath(bb, body);
            Pen^ bp = gcnew Pen(Color::FromArgb(40, 0, 0, 0), 1.0f);
            g->DrawPath(bp, body);

            // Head.
            float headD = w * 0.55f;
            RectangleF headRect(x + (w - headD) / 2, y + h * 0.04f,
                                headD, headD);
            SolidBrush^ hb = gcnew SolidBrush(Color::FromArgb(255, 219, 172));
            g->FillEllipse(hb, headRect);
            Pen^ hp = gcnew Pen(Color::FromArgb(40, 0, 0, 0), 1.0f);
            g->DrawEllipse(hp, headRect);

            // Eyes.
            SolidBrush^ eb = gcnew SolidBrush(Color::Black);
            float ex = x + (w - headD) / 2 + headD * 0.25f;
            float ey = y + h * 0.04f + headD * 0.45f;
            g->FillEllipse(eb, ex, ey, 2.5f, 2.5f);
            g->FillEllipse(eb, ex + headD * 0.30f, ey, 2.5f, 2.5f);

            // Legs (subtle swing while walking).
            float legPhase = (float)Math::Sin((double)m_walkPhase * 2.0) * 4.0f;
            if (isWorkerStill()) legPhase = 0.0f;
            SolidBrush^ lb = gcnew SolidBrush(Color::FromArgb(70, 70, 90));
            g->FillRectangle(lb, x + w * 0.25f, y + h * 0.85f,
                             w * 0.18f, h * 0.18f - legPhase);
            g->FillRectangle(lb, x + w * 0.55f, y + h * 0.85f,
                             w * 0.18f, h * 0.18f + legPhase);

            // Box on top of head when carrying.
            if (m_engine != nullptr && m_engine->hasHand()) {
                float bx = x + w * 0.20f;
                float by = y - h * 0.08f;
                float bw = w * 0.60f;
                float bh = h * 0.30f;
                drawValueBox(g, bx, by, bw < bh ? bw : bh, m_engine->hand());
            }
        }

        void drawHud(Graphics^ g) {
            // Bottom strip with level name + state badges.
            String^ lvlName = gcnew String(m_engine->level().name.c_str());
            String^ desc    = gcnew String(m_engine->level().description.c_str());

            Drawing::Font^ titleF = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold,
                                      GraphicsUnit::Pixel);
            Drawing::Font^ descF  = gcnew Drawing::Font(L"Segoe UI", 12.0f, FontStyle::Regular,
                                      GraphicsUnit::Pixel);
            g->DrawString(lvlName, titleF, Brushes::White, 14.0f, 8.0f);
            SolidBrush^ db = gcnew SolidBrush(Color::FromArgb(220, 220, 230));
            g->DrawString(desc, descF, db, 14.0f, 32.0f);

            // State badge top-right.
            String^ badge = L"IDLE";
            Color   badgeColor = Color::FromArgb(108, 117, 125);
            switch (m_engine->state()) {
            case HRM::State::Idle:    badge = L"IDLE";    badgeColor = Color::FromArgb(108, 117, 125); break;
            case HRM::State::Running: badge = L"RUNNING"; badgeColor = Color::FromArgb(40, 167, 69);   break;
            case HRM::State::Halted:  badge = L"HALTED";  badgeColor = Color::FromArgb(255, 193,  7);  break;
            case HRM::State::Error:   badge = L"ERROR";   badgeColor = Color::FromArgb(220,  53, 69);  break;
            case HRM::State::Won:     badge = L"WIN";     badgeColor = Color::FromArgb(0,  123, 255);  break;
            }
            Drawing::Font^ bf = gcnew Drawing::Font(L"Segoe UI", 11.0f, FontStyle::Bold,
                                  GraphicsUnit::Pixel);
            SizeF bs = g->MeasureString(badge, bf);
            float bx = (float)this->ClientSize.Width - bs.Width - 28.0f;
            float by = 12.0f;
            GraphicsPath^ bp = roundedRect(bx - 8.0f, by - 2.0f,
                                           bs.Width + 16.0f, bs.Height + 4.0f, 6.0f);
            SolidBrush^ bb = gcnew SolidBrush(badgeColor);
            g->FillPath(bb, bp);
            g->DrawString(badge, bf, Brushes::White, bx, by);

            // Show pc / instruction count.
            String^ info = String::Format(
                L"PC={0}  in={1}/{2}  out={3}/{4}",
                m_engine->pc(),
                m_engine->inboxIndex(),
                (int)m_engine->inbox().size(),
                (int)m_engine->outbox().size(),
                (int)m_engine->level().expectedOutbox.size());
            Drawing::Font^ infoF = gcnew Drawing::Font(L"Consolas", 11.0f, FontStyle::Regular,
                                     GraphicsUnit::Pixel);
            SolidBrush^ ib = gcnew SolidBrush(Color::FromArgb(180, 200, 210, 230));
            g->DrawString(info, infoF, ib, 14.0f,
                          (float)(this->ClientSize.Height - 22));
        }

        void drawOverlay(Graphics^ g, String^ text, Color accent) {
            Rectangle r = this->ClientRectangle;
            SolidBrush^ b = gcnew SolidBrush(Color::FromArgb(140, 0, 0, 0));
            g->FillRectangle(b, r);

            int boxW = 380;
            int boxH = 130;
            int boxX = (r.Width  - boxW) / 2;
            int boxY = (r.Height - boxH) / 2;
            GraphicsPath^ bp = roundedRect((float)boxX, (float)boxY,
                                           (float)boxW, (float)boxH, 12.0f);
            SolidBrush^ bb = gcnew SolidBrush(Color::FromArgb(245, 30, 33, 39));
            g->FillPath(bb, bp);
            Pen^ pp = gcnew Pen(accent, 3.0f);
            g->DrawPath(pp, bp);

            Drawing::Font^ tf = gcnew Drawing::Font(L"Segoe UI", 22.0f, FontStyle::Bold,
                                  GraphicsUnit::Pixel);
            StringFormat^ fmt = gcnew StringFormat();
            fmt->Alignment     = StringAlignment::Center;
            fmt->LineAlignment = StringAlignment::Center;
            g->DrawString(text, tf, Brushes::White,
                          RectangleF((float)boxX, (float)boxY,
                                     (float)boxW, (float)boxH), fmt);
        }
    };

} // namespace HiScript
