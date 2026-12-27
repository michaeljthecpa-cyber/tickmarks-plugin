// OCR for scanned pages with Windows' own text recognition. See ocr_win.h.
#include "ocr_win.h"

#include <windows.h>
#include <roapi.h>
#include <combaseapi.h>
#include <unknwn.h>
#include <cmath>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Globalization.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Media.Ocr.h>
#include <winrt/Windows.Storage.Streams.h>

using namespace winrt;
using namespace winrt::Windows::Graphics::Imaging;
using namespace winrt::Windows::Media::Ocr;
using winrt::Windows::Storage::Streams::DataWriter;

namespace ocr {

void (*g_trace)(const char*) = nullptr;

namespace {

void Trace(const char* s) { if (g_trace) g_trace(s); }

// Each call runs on its own worker thread, in the multithreaded apartment. The apartment is kept alive for
// the life of the app: C++/WinRT caches the Windows objects it creates, and they would go stale if the
// apartment closed when a worker thread ends.
struct Apartment {
    bool mine;
    Apartment() {
        static CO_MTA_USAGE_COOKIE keep = [] {
            CO_MTA_USAGE_COOKIE c = nullptr;
            CoIncrementMTAUsage(&c);
            return c;
        }();
        (void)keep;
        mine = SUCCEEDED(RoInitialize(RO_INIT_MULTITHREADED));
    }
    ~Apartment() { if (mine) RoUninitialize(); }
};

// The user's own Windows display languages first, then any recogniser installed at all.
OcrEngine MakeEngine() {
    OcrEngine e = OcrEngine::TryCreateFromUserProfileLanguages();
    if (e) return e;
    for (auto const& lang : OcrEngine::AvailableRecognizerLanguages()) {
        e = OcrEngine::TryCreateFromLanguage(lang);
        if (e) return e;
    }
    return nullptr;
}

std::u16string ToU16(const hstring& s) { return std::u16string(s.begin(), s.end()); }

}  // namespace

EngineInfo QueryEngine() {
    Apartment apt;
    EngineInfo info;
    try {
        OcrEngine e = MakeEngine();
        if (!e) return info;
        info.ok = true;
        info.language = e.RecognizerLanguage().DisplayName().c_str();
        info.maxSide = (int)OcrEngine::MaxImageDimension();
    } catch (...) {
        info.ok = false;
    }
    return info;
}

bool Recognize(const PageImage& img, std::vector<Line>& lines, std::wstring& error, double* angleOut) {
    Apartment apt;
    lines.clear();
    try {
        Trace("engine");
        OcrEngine engine = MakeEngine();
        if (!engine) {
            error = L"Windows has no text recognition language installed.";
            return false;
        }
        // Tightly packed BGRA rows, as SoftwareBitmap expects.
        Trace("buffer");
        DataWriter dw;
        for (int y = 0; y < img.height; y++)
            dw.WriteBytes(array_view<const uint8_t>(img.bgra.data() + (size_t)y * img.stride, (uint32_t)img.width * 4));
        SoftwareBitmap bmp = SoftwareBitmap::CreateCopyFromBuffer(dw.DetachBuffer(), BitmapPixelFormat::Bgra8, img.width,
                                                                  img.height, BitmapAlphaMode::Premultiplied);
        Trace("recognize");
        OcrResult result = engine.RecognizeAsync(bmp).get();
        Trace("result");
        // On a skewed scan Windows reads a straightened copy of the image and gives word boxes in that
        // copy's coordinates; turn each box's centre back onto the original image.
        double angle = 0;
        if (auto a = result.TextAngle()) angle = a.Value() * 3.14159265358979323846 / 180.0;
        if (angleOut) *angleOut = angle * 180.0 / 3.14159265358979323846;
        double cs = std::cos(angle), sn = std::sin(angle), cx = img.width / 2.0, cy = img.height / 2.0;
        bool turn = std::fabs(angle) > 1e-4;
        Trace("lines");
        for (auto const& ol : result.Lines()) {
            Line line;
            for (auto const& ow : ol.Words()) {
                auto r = ow.BoundingRect();
                Word w;
                w.text = ToU16(ow.Text());
                double mx = r.X + r.Width / 2.0, my = r.Y + r.Height / 2.0;
                if (turn) {
                    double dx = mx - cx, dy = my - cy;
                    mx = cx + dx * cs - dy * sn;
                    my = cy + dx * sn + dy * cs;
                }
                w.left = mx - r.Width / 2.0;
                w.right = mx + r.Width / 2.0;
                w.top = my - r.Height / 2.0;
                w.bottom = my + r.Height / 2.0;
                line.push_back(std::move(w));
            }
            if (!line.empty()) lines.push_back(std::move(line));
        }
        Trace("done");
        return true;
    } catch (hresult_error const& e) {
        error = e.message().c_str();
    } catch (...) {
        error = L"Text recognition failed.";
    }
    return false;
}

}  // namespace ocr
