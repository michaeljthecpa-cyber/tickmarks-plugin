// OCR for scanned pages: the Windows half. Reads the words on a page image with the text recognition
// built into Windows 10 and 11 (Windows.Media.Ocr), so nothing extra is installed or shipped.
#pragma once
#include <string>
#include <vector>
#include "ocr.h"

namespace ocr {

struct EngineInfo {
    bool ok = false;
    std::wstring language;   // display name of the language Windows reads in, e.g. "English (United States)"
    int maxSide = 0;         // largest image side the engine accepts, in pixels
};

// Run these on a worker thread: they block, and they set up their own apartment.
EngineInfo QueryEngine();

// Optional progress notes for the command-line check.
extern void (*g_trace)(const char*);
// `angle`, when given, receives the skew Windows measured on the scan, in degrees.
bool Recognize(const PageImage& img, std::vector<Line>& lines, std::wstring& error, double* angle = nullptr);

}  // namespace ocr
