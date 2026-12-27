// Tests for the OCR text layer (the part that does not need Windows). Usage: ocr_test
// Fakes what the recogniser returns and checks the invisible text lands where the words are on the
// scan, upright and on pages turned with /Rotate, without changing how the page looks.
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "fpdf_edit.h"
#include "fpdf_text.h"
#include "fpdfview.h"
#include "../src/ocr.h"
#include "../src/textedit.h"

static int failures = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)

static std::u16string U(const char* s) { return std::u16string(s, s + std::char_traits<char>::length(s)); }

static std::string Narrow(const std::u16string& s) {
    std::string o;
    for (char16_t c : s) o.push_back(c < 128 ? (char)c : '?');
    return o;
}

static std::u16string PageText(FPDF_PAGE p) {
    FPDF_TEXTPAGE tp = FPDFText_LoadPage(p);
    int n = FPDFText_CountChars(tp);
    std::vector<unsigned short> buf(n + 1);
    FPDFText_GetText(tp, 0, n, buf.data());
    FPDFText_ClosePage(tp);
    return std::u16string(buf.begin(), buf.begin() + n);
}

// Centre, in image pixels, of the first character of `what` on the page.
static bool FindInImage(FPDF_PAGE p, const ocr::PageImage& img, const char* what, double& x, double& y) {
    FPDF_TEXTPAGE tp = FPDFText_LoadPage(p);
    std::u16string z = U(what);
    z.push_back(0);
    FPDF_SCHHANDLE h = FPDFText_FindStart(tp, (FPDF_WIDESTRING)z.c_str(), FPDF_MATCHCASE, 0);
    bool ok = FPDFText_FindNext(h);
    if (ok) {
        int i = FPDFText_GetSchResultIndex(h);
        double l, r, b, t;
        FPDFText_GetCharBox(tp, i, &l, &r, &b, &t);
        int dx, dy;
        FPDF_PageToDevice(p, 0, 0, img.width, img.height, img.rotate, (l + r) / 2, (b + t) / 2, &dx, &dy);
        x = dx;
        y = dy;
    }
    FPDFText_FindClose(h);
    FPDFText_ClosePage(tp);
    return ok;
}

static std::vector<ocr::Line> FakeLines() {
    // Two lines as the recogniser would report them, in pixels of a 150 dpi image.
    std::vector<ocr::Line> lines(2);
    lines[0] = {{U("Bank"), 150, 300, 230, 330}, {U("confirmation"), 245, 300, 460, 338}, {U("1,234.56"), 700, 301, 850, 336}};
    // The second line is skewed: each word sits a little lower than the one before.
    lines[1] = {{U("Cash"), 150, 400, 230, 430}, {U("per"), 245, 404, 300, 440}, {U("bank"), 315, 406, 400, 436}};
    return lines;
}

static void CheckPage(FPDF_DOCUMENT doc, int rotate) {
    printf("-- page with /Rotate %d\n", rotate * 90);
    FPDF_PAGE p = FPDFPage_New(doc, FPDF_GetPageCount(doc), 612, 792);
    // Something to look at, so a render before and after can be compared.
    FPDF_PAGEOBJECT box = FPDFPageObj_CreateNewRect(100, 100, 300, 200);
    FPDFPageObj_SetFillColor(box, 200, 200, 200, 255);
    FPDFPath_SetDrawMode(box, FPDF_FILLMODE_ALTERNATE, 0);
    FPDFPage_InsertObject(p, box);
    FPDFPage_GenerateContent(p);
    FPDFPage_SetRotation(p, rotate);

    CHECK(ocr::NeedsOcr(p));
    ocr::PageImage img;
    CHECK(ocr::Render(p, 150, 5000, img));
    int ew = rotate % 2 ? 1650 : 1275, eh = rotate % 2 ? 1275 : 1650;
    CHECK(img.width == ew && img.height == eh);
    CHECK(img.rotate == rotate);
    CHECK((int)img.bgra.size() == img.stride * img.height);

    int words = ocr::AddTextLayer(doc, p, img, FakeLines());
    CHECK(words == 6);
    std::u16string text = PageText(p);
    printf("text: %s\n", Narrow(text).c_str());
    CHECK(text.find(U("Bank confirmation 1,234.56")) != std::u16string::npos);
    CHECK(text.find(U("Cash per bank")) != std::u16string::npos);
    CHECK(!ocr::NeedsOcr(p));

    // Each word's first letter sits inside that word's box on the scan.
    struct { const char* w; double l, t, r, b; } expect[] = {
        {"Bank", 150, 300, 230, 330}, {"confirmation", 245, 300, 460, 338}, {"1,234", 700, 301, 850, 336}, {"bank", 315, 406, 400, 436}};
    for (auto& e : expect) {
        double x, y;
        bool found = FindInImage(p, img, e.w, x, y);
        CHECK(found);
        if (!found) continue;
        printf("%s at %.0f,%.0f (box %.0f,%.0f-%.0f,%.0f)\n", e.w, x, y, e.l, e.t, e.r, e.b);
        // Upside down, a line is one stretched piece, so words land only roughly in place.
        if (rotate == 2) CHECK(x >= 150 && x <= 850);
        else CHECK(x >= e.l - 2 && x <= e.l + (e.r - e.l) / 3);
        CHECK(y >= e.t && y <= e.b);
    }

    // The layer is invisible: the page draws exactly as before.
    ocr::PageImage after;
    CHECK(ocr::Render(p, 150, 5000, after));
    CHECK(after.bgra == img.bgra);

    // Edit text finds the line and knows it is the hidden layer of a scan (so it covers and retypes).
    double px, py;
    FPDF_DeviceToPage(p, 0, 0, img.width, img.height, img.rotate, 300, 318, &px, &py);
    textedit::Line ln;
    CHECK(textedit::LineAt(p, px, py, 3, ln));
    CHECK(ln.invisible);
    printf("edit line: %s\n", Narrow(ln.text).c_str());
    CHECK(ln.text.find(U("confirmation")) != std::u16string::npos);
    // Retyping that line on a scan covers the picture of the old words and writes the new ones on top.
    CHECK(textedit::ReplaceLine(doc, p, ln, U("Bank reconciliation")) == textedit::kCovered);
    CHECK(PageText(p).find(U("Bank reconciliation")) != std::u16string::npos);
    FPDF_ClosePage(p);
}

int main() {
    FPDF_LIBRARY_CONFIG cfg = {};
    cfg.version = 2;
    FPDF_InitLibraryWithConfig(&cfg);
    FPDF_DOCUMENT doc = FPDF_CreateNewDocument();
    for (int r = 0; r < 4; r++) CheckPage(doc, r);

    // Pages with real text are left alone.
    FPDF_PAGE p = FPDFPage_New(doc, FPDF_GetPageCount(doc), 612, 792);
    textedit::AddText(doc, p, U("This statement was printed from accounting software, not scanned."), 72, 700, 11, 0, false, false, 0, 0, 0, 0);
    CHECK(!ocr::NeedsOcr(p));
    FPDF_ClosePage(p);

    FPDF_CloseDocument(doc);
    FPDF_DestroyLibrary();
    printf(failures ? "%d FAILED\n" : "all OCR layer tests passed\n", failures);
    return failures ? 1 : 0;
}
