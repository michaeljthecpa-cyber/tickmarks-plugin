// OCR for scanned pages: rendering for the recogniser and the invisible text layer. See ocr.h.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "ocr.h"

#include <algorithm>
#include <cmath>
#include "fpdf_edit.h"
#include "fpdf_text.h"

namespace ocr {

namespace {

// Helvetica's ascender and descender as a share of the font size: a line of text with both tall letters
// and letters that hang below the baseline is about this tall.
const double kAscent = 0.718, kDescent = 0.207;

// Affine map from image pixels to page space, read off three corners of the image.
struct Affine {
    double a, b, c, d, e, f;  // page = (a*x + c*y + e, b*x + d*y + f)
    void Apply(double x, double y, double& px, double& py) const {
        px = a * x + c * y + e;
        py = b * x + d * y + f;
    }
};

Affine ImageToPage(FPDF_PAGE page, const PageImage& img) {
    double x0, y0, x1, y1, x2, y2;
    FPDF_DeviceToPage(page, 0, 0, img.width, img.height, img.rotate, 0, 0, &x0, &y0);
    FPDF_DeviceToPage(page, 0, 0, img.width, img.height, img.rotate, img.width, 0, &x1, &y1);
    FPDF_DeviceToPage(page, 0, 0, img.width, img.height, img.rotate, 0, img.height, &x2, &y2);
    Affine m;
    m.a = (x1 - x0) / img.width;
    m.b = (y1 - y0) / img.width;
    m.c = (x2 - x0) / img.height;
    m.d = (y2 - y0) / img.height;
    m.e = x0;
    m.f = y0;
    return m;
}

bool IsBlank(unsigned int c) { return c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == 0xA0 || c == 0xFFFE || c == 2; }

}  // namespace

int TextCharCount(FPDF_PAGE page) {
    FPDF_TEXTPAGE tp = FPDFText_LoadPage(page);
    if (!tp) return 0;
    int n = FPDFText_CountChars(tp), real = 0;
    for (int i = 0; i < n; i++)
        if (!IsBlank(FPDFText_GetUnicode(tp, i))) real++;
    FPDFText_ClosePage(tp);
    return real;
}

bool NeedsOcr(FPDF_PAGE page) {
    // A scan may carry a page number or a stamp typed on top; anything beyond a few words is real text.
    return TextCharCount(page) < 20;
}

bool Render(FPDF_PAGE page, double dpi, int maxSide, PageImage& out) {
    int q = ((FPDFPage_GetRotation(page) % 4) + 4) % 4;
    double pw = FPDF_GetPageWidthF(page), ph = FPDF_GetPageHeightF(page);  // as shown, /Rotate applied
    double scale = dpi / 72.0;
    double longest = std::max(pw, ph) * scale;
    if (longest > maxSide) scale *= maxSide / longest;
    int w = std::max(1, (int)std::lround(pw * scale)), h = std::max(1, (int)std::lround(ph * scale));
    FPDF_BITMAP bm = FPDFBitmap_Create(w, h, 1);
    if (!bm) return false;
    FPDFBitmap_FillRect(bm, 0, 0, w, h, 0xFFFFFFFF);
    // The rotation argument turns the page the same way /Rotate shows it, so the text reads upright.
    FPDF_RenderPageBitmap(bm, page, 0, 0, w, h, q, FPDF_PRINTING | FPDF_GRAYSCALE);
    out.width = w;
    out.height = h;
    out.rotate = q;
    out.stride = FPDFBitmap_GetStride(bm);
    const uint8_t* src = (const uint8_t*)FPDFBitmap_GetBuffer(bm);
    out.bgra.assign(src, src + (size_t)out.stride * h);
    for (size_t i = 3; i < out.bgra.size(); i += 4) out.bgra[i] = 255;
    FPDFBitmap_Destroy(bm);
    return true;
}

int AddTextLayer(FPDF_DOCUMENT doc, FPDF_PAGE page, const PageImage& img, const std::vector<Line>& lines) {
    if (img.width <= 0 || img.height <= 0) return 0;
    Affine m = ImageToPage(page, img);
    int added = 0;
    for (const Line& raw : lines) {
        Line line;
        for (const Word& w : raw)
            if (!w.text.empty() && w.right > w.left && w.bottom > w.top) line.push_back(w);
        if (line.empty()) continue;
        // One font size for the whole line, from its tallest extent.
        double top = line[0].top, bottom = line[0].bottom;
        for (const Word& w : line) {
            top = std::min(top, w.top);
            bottom = std::max(bottom, w.bottom);
        }
        double sizePx = (bottom - top) / (kAscent + kDescent);
        if (sizePx < 1) continue;
        // Where the baseline sits relative to the middle of the line; applied per word so a slightly skewed
        // scan keeps each word on its own baseline.
        double baseFromMid = bottom - kDescent * sizePx - (top + bottom) / 2;
        int words = (int)line.size();
        bool merged = img.rotate == 2 && words > 1;
        if (merged) {
            // PDFium reads separate upside-down words right to left, so on a page turned half way round the
            // line is written as one piece, stretched from its first word to its last.
            Word all = line[0];
            for (size_t k = 1; k < line.size(); k++) {
                all.text += u' ';
                all.text += line[k].text;
                all.left = std::min(all.left, line[k].left);
                all.right = std::max(all.right, line[k].right);
            }
            all.top = top;
            all.bottom = bottom;
            line.assign(1, all);
        }
        for (size_t k = 0; k < line.size(); k++) {
            const Word& w = line[k];
            double base = (w.top + w.bottom) / 2 + baseFromMid;
            double ox, oy, ex, ey, ux, uy;
            m.Apply(w.left, base, ox, oy);
            m.Apply(w.right, base, ex, ey);
            m.Apply(w.left, base - sizePx, ux, uy);
            double upX = ux - ox, upY = uy - oy;
            double size = std::hypot(upX, upY);
            if (size < 0.5) continue;
            // Measure the word alone, then write it with a trailing space (except at the end of the line),
            // so copied and searched text has real spaces between words.
            std::u16string z = w.text;
            z.push_back(0);
            FPDF_PAGEOBJECT obj = FPDFPageObj_NewTextObj(doc, "Helvetica", (float)size);
            if (!obj) continue;
            if (!FPDFText_SetText(obj, (FPDF_WIDESTRING)z.c_str())) {
                FPDFPageObj_Destroy(obj);
                continue;
            }
            float l, b, r, t;
            double natural = FPDFPageObj_GetBounds(obj, &l, &b, &r, &t) ? r - l : 0;
            if (natural <= 0) {
                FPDFPageObj_Destroy(obj);
                continue;
            }
            if (k + 1 < line.size()) {
                z.back() = u' ';
                z.push_back(0);
                FPDFText_SetText(obj, (FPDF_WIDESTRING)z.c_str());
            }
            FPDFTextObj_SetTextRenderMode(obj, FPDF_TEXTRENDERMODE_INVISIBLE);
            FS_MATRIX mt;
            mt.a = (float)((ex - ox) / natural);
            mt.b = (float)((ey - oy) / natural);
            mt.c = (float)(upX / size);
            mt.d = (float)(upY / size);
            mt.e = (float)ox;
            mt.f = (float)oy;
            FPDFPageObj_SetMatrix(obj, &mt);
            FPDFPage_InsertObject(page, obj);
            added += merged ? words : 1;
        }
    }
    if (added && !FPDFPage_GenerateContent(page)) return 0;
    return added;
}

}  // namespace ocr
