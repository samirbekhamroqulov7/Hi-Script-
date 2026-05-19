#include "BlurEffect.h"

using namespace System::Runtime::InteropServices;

namespace HiScript {

    static void BoxBlurHorizontal(array<unsigned char>^ srcBuf, array<unsigned char>^ dstBuf,
                                  int width, int height, int stride, int radius) {
        // Простейший horizontal box blur в RGBA-пикселях.
        if (radius < 1) {
            Array::Copy(srcBuf, dstBuf, srcBuf->Length);
            return;
        }
        int win = radius * 2 + 1;
        for (int y = 0; y < height; y++) {
            int row = y * stride;
            int a = 0, r = 0, g = 0, b = 0;
            // Префилл
            for (int dx = -radius; dx <= radius; dx++) {
                int xi = dx; if (xi < 0) xi = 0; if (xi >= width) xi = width - 1;
                int p = row + xi * 4;
                b += srcBuf[p + 0];
                g += srcBuf[p + 1];
                r += srcBuf[p + 2];
                a += srcBuf[p + 3];
            }
            for (int x = 0; x < width; x++) {
                int p = row + x * 4;
                dstBuf[p + 0] = (unsigned char)(b / win);
                dstBuf[p + 1] = (unsigned char)(g / win);
                dstBuf[p + 2] = (unsigned char)(r / win);
                dstBuf[p + 3] = (unsigned char)(a / win);
                // Сдвиг окна
                int outX = x - radius; if (outX < 0) outX = 0;
                int inX = x + radius + 1; if (inX >= width) inX = width - 1;
                int pOut = row + outX * 4;
                int pIn  = row + inX * 4;
                b += srcBuf[pIn + 0] - srcBuf[pOut + 0];
                g += srcBuf[pIn + 1] - srcBuf[pOut + 1];
                r += srcBuf[pIn + 2] - srcBuf[pOut + 2];
                a += srcBuf[pIn + 3] - srcBuf[pOut + 3];
            }
        }
    }

    static void BoxBlurVertical(array<unsigned char>^ srcBuf, array<unsigned char>^ dstBuf,
                                int width, int height, int stride, int radius) {
        if (radius < 1) {
            Array::Copy(srcBuf, dstBuf, srcBuf->Length);
            return;
        }
        int win = radius * 2 + 1;
        for (int x = 0; x < width; x++) {
            int col = x * 4;
            int a = 0, r = 0, g = 0, b = 0;
            for (int dy = -radius; dy <= radius; dy++) {
                int yi = dy; if (yi < 0) yi = 0; if (yi >= height) yi = height - 1;
                int p = yi * stride + col;
                b += srcBuf[p + 0];
                g += srcBuf[p + 1];
                r += srcBuf[p + 2];
                a += srcBuf[p + 3];
            }
            for (int y = 0; y < height; y++) {
                int p = y * stride + col;
                dstBuf[p + 0] = (unsigned char)(b / win);
                dstBuf[p + 1] = (unsigned char)(g / win);
                dstBuf[p + 2] = (unsigned char)(r / win);
                dstBuf[p + 3] = (unsigned char)(a / win);
                int outY = y - radius; if (outY < 0) outY = 0;
                int inY = y + radius + 1; if (inY >= height) inY = height - 1;
                int pOut = outY * stride + col;
                int pIn  = inY  * stride + col;
                b += srcBuf[pIn + 0] - srcBuf[pOut + 0];
                g += srcBuf[pIn + 1] - srcBuf[pOut + 1];
                r += srcBuf[pIn + 2] - srcBuf[pOut + 2];
                a += srcBuf[pIn + 3] - srcBuf[pOut + 3];
            }
        }
    }

    Bitmap^ BlurEffect::Apply(Bitmap^ src, int radius, int qualityLevel) {
        if (src == nullptr || qualityLevel <= 0 || radius < 1) {
            return src == nullptr ? nullptr : (gcnew Bitmap(src));
        }
        int passes = qualityLevel; // 1..3 проходов

        Bitmap^ result = gcnew Bitmap(src->Width, src->Height, PixelFormat::Format32bppArgb);
        Graphics^ gx = Graphics::FromImage(result);
        gx->DrawImage(src, 0, 0, src->Width, src->Height);
        delete gx;

        Rectangle full(0, 0, result->Width, result->Height);
        BitmapData^ data = result->LockBits(full, ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);

        int stride = data->Stride;
        int totalBytes = stride * data->Height;
        array<unsigned char>^ buf = gcnew array<unsigned char>(totalBytes);
        array<unsigned char>^ tmp = gcnew array<unsigned char>(totalBytes);
        Marshal::Copy(data->Scan0, buf, 0, totalBytes);

        for (int i = 0; i < passes; i++) {
            BoxBlurHorizontal(buf, tmp, result->Width, result->Height, stride, radius);
            BoxBlurVertical  (tmp, buf, result->Width, result->Height, stride, radius);
        }

        Marshal::Copy(buf, 0, data->Scan0, totalBytes);
        result->UnlockBits(data);
        return result;
    }

    void BlurEffect::ApplyInPlace(Bitmap^ src, Rectangle region, int radius) {
        if (src == nullptr || radius < 1) return;
        Rectangle clip = Rectangle::Intersect(region, Rectangle(0, 0, src->Width, src->Height));
        if (clip.Width <= 0 || clip.Height <= 0) return;
        Bitmap^ tile = src->Clone(clip, PixelFormat::Format32bppArgb);
        Bitmap^ blurred = Apply(tile, radius, 1);
        Graphics^ g = Graphics::FromImage(src);
        g->DrawImage(blurred, clip.X, clip.Y);
        delete g;
        delete blurred;
        delete tile;
    }

    Bitmap^ BlurEffect::GlassBackground(Bitmap^ src, Rectangle region, int radius, int darkenAlpha) {
        if (src == nullptr) return nullptr;
        Bitmap^ tile = src->Clone(
            Rectangle::Intersect(region, Rectangle(0, 0, src->Width, src->Height)),
            PixelFormat::Format32bppArgb);
        Bitmap^ blurred = Apply(tile, radius, 1);
        Graphics^ g = Graphics::FromImage(blurred);
        if (darkenAlpha > 0) {
            SolidBrush^ b = gcnew SolidBrush(Color::FromArgb(darkenAlpha, 0, 0, 0));
            g->FillRectangle(b, 0, 0, blurred->Width, blurred->Height);
            delete b;
        }
        delete g;
        delete tile;
        return blurred;
    }
}
