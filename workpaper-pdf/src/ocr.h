// OCR for scanned pages: the portable half. Renders a page for a text recogniser and writes what it read
// back into the page as an invisible text layer, so the scan can be searched, highlighted, copied and
// edited while it still looks exactly the same. Portable C++ on top of PDFium, so it can be unit-tested
// anywhere; the recogniser itself (Windows OCR) lives in ocr_win.cpp.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "fpdfview.h"

namespace ocr {

// A page drawn upright, the way it shows on screen (its /Rotate applied), for the recogniser.
struct PageImage {
    int width = 0, height = 0, stride = 0;
    int rotate = 0;              // the page's /Rotate in quarter turns, applied while drawing
    std::vector<uint8_t> bgra;   // 32-bit BGRA, top row first, opaque
};

// One recognised word. The box is in pixels of the PageImage, top-left origin.
struct Word {
    std::u16string text;
    double left = 0, top = 0, right = 0, bottom = 0;
};
using Line = std::vector<Word>;

// Characters of real (visible or invisible) text on the page, ignoring spaces and line breaks.
int TextCharCount(FPDF_PAGE page);

// True when the page looks like a scan: almost no text, so OCR would help.
bool NeedsOcr(FPDF_PAGE page);

// Draws the page at `dpi`, capped so the longer side is at most `maxSide` pixels.
bool Render(FPDF_PAGE page, double dpi, int maxSide, PageImage& out);

// Adds the recognised lines to the page as invisible text that lines up with the words on the scan.
// Returns the number of words written; the page's content is regenerated when any were.
int AddTextLayer(FPDF_DOCUMENT doc, FPDF_PAGE page, const PageImage& img, const std::vector<Line>& lines);

}  // namespace ocr
