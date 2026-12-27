# Workpaper PDF

A fast PDF app for audit workpapers. Opens in a blink, no account, no background services.

**This is build 8**, which adds Prepared by and Reviewed by sign-off stamps. Build 7 brought a fresh look: a clean toolbar, rounded tabs, a start screen with your recent
files, and light and dark themes. It views, searches and prints PDFs, organizes pages, adds tickmarks and
comments, and edits text.

**Quick start:** open a PDF (drag it on, or Ctrl+O). Press F6 for the Marks pane, pick a tickmark, click the page.
Press E and click a line to fix text. Ctrl+S saves. All commands are in the **menu button** at the top left (or press Alt or F10);
Menu > Help > Quick guide opens this guide.

## Install

**From the Microsoft Store (recommended).** Open the Store link Michael sends you and click **Get** (or **Install**).
Microsoft signs the Store copy, so it installs on PCs with **Smart App Control** turned on, with no warning screens.
The Store keeps it up to date. The app is hidden from Store search, so use the link.

**With the installer (only if the Store isn't an option).** Smart App Control blocks this installer, because it isn't signed.
1. Run **WorkpaperPDF-Setup.exe** from the link Michael sends you.
2. On the blue **"Windows protected your PC"** screen, click **More info**, then **Run anyway**.
   You only do this once per version.
3. Follow the installer. It installs just for you, so it doesn't need admin rights.

Use one or the other. If you switch to the Store copy, uninstall the installer copy in Settings > Apps first.
If your antivirus or IT blocks it, ask Michael. Only install from the firm's own link.

To make Workpaper PDF your default PDF app: in the app choose **Help > Make Workpaper PDF the default PDF app**
and set .pdf on the Windows page that opens. Or right-click any PDF, choose **Open with > Choose another app**,
pick **Workpaper PDF** and tick **Always**.

No installer? The zip version runs without installing: unzip it anywhere and run `WorkpaperPDF.exe`.

## Using it

- **Open files:** drag PDFs onto the window, double-click a PDF, or press Ctrl+O. Each file opens in its own tab.
- **Move around:** scroll, drag the page with the mouse, or use the page box at the top (Ctrl+G).
  The thumbnail strip on the left (F4) jumps to any page.
- **Zoom:** Ctrl + mouse wheel, Ctrl+plus / Ctrl+minus, Ctrl+0 actual size, Ctrl+1 fit width, Ctrl+2 fit page.
- **Tabs:** Ctrl+Tab to switch, Ctrl+W or middle-click a tab to close.
- The app remembers the last page you were on in each file, and its window size.
- **Start screen:** with no file open, the app shows your recent files. Click one to reopen it.
- **Menu:** the button at the far left of the toolbar (or Alt / F10) holds every command: File, Edit, View,
  Pages, Marks and Help. Hover any toolbar button to see what it does and its shortcut.
- **Toolbar tools:** buttons for Highlight, Add text and Edit text sit next to Undo / Redo, and Rotate left /
  Rotate right sit on the right. The button of the tool you're using stays lit. Shortcuts still work (H, T, E,
  Ctrl+Shift+R, Ctrl+R). On a narrow window, Print, Insert, Delete and the page arrows move into the menu.
- **Zoom menu:** click the zoom percentage in the toolbar to pick a size, fit width or fit page.
- **Light or dark:** Menu > View > Theme. **Match Windows** (the default) follows your Windows setting.

## Search, print and side pane

- **Search:** press Ctrl+F (or click the search box at the top right), type, press Enter. Every match is
  shaded yellow and the current one orange. Enter or F3 goes to the next, Shift+Enter or Shift+F3 to the previous.
  Case doesn't matter, and amounts match with or without commas and $ signs: `12345.67` finds `$12,345.67`
  (but not `112,345.67`). Esc clears the search.
- **Print:** Ctrl+P prints the file with its tickmarks and comments. File > **Print without marks and comments**
  prints the clean document. Landscape pages turn to fit the paper; oversized pages shrink to fit.
- **Side pane (F4):** the tabs at its top switch between **Pages** (thumbnails), **Outline** (the PDF's bookmarks)
  and **Notes** (every tickmark, note, highlight and shape, by page). Click an entry to jump to it.
- **Auto-recovery:** unsaved changes are copied aside every minute. If the app or the PC crashes, the next start
  offers to reopen them.

## Organizing pages

Work in the thumbnail strip on the left (F4 shows or hides it; pick **Pages** at its top).

- **Select pages:** click; Ctrl+click to add pages; Shift+click for a range; Ctrl+A for all.
- **Reorder:** drag selected thumbnails up or down. A blue line shows where they'll land.
- **Copy pages to another file:** drag thumbnails onto that file's tab.
- **Add pages:** drag files from Explorer onto the thumbnails, at the spot you want. PDF, Word (.doc, .docx, .rtf),
  text (.txt, .csv) and image files (.png, .gif, .jpg, .bmp, .tif) all become PDF pages.
  Dropping them on the page area adds them after the current page. With nothing open, they start a new document.
  Word files are converted by the copy of Microsoft Word on your computer, so they look exactly as in Word.
- **Delete:** press Del (or the Delete button). **Duplicate:** Ctrl+D. **Rotate:** the Rotate left / Rotate right
  toolbar buttons, or Ctrl+R right and Ctrl+Shift+R left. They turn the current page, or every page selected in the side pane.
- **Right-click** a thumbnail for more: insert blank page, insert from files, save pages as a new PDF.
- **Undo** anything with Ctrl+Z (redo with Ctrl+Y). Nothing changes on disk until you **Save** (Ctrl+S).
  A `*` next to the file name means there are unsaved changes.
- PDFs dropped on the page area open in their own tabs.
- **Help > Keyboard shortcuts** lists every shortcut.

## Tickmarks and comments

Open the **Marks** pane on the right with the **Marks** button or F6.

- **Tickmarks:** pick a symbol (check, double check, F, CF, PY, TB, N/A and more), a circled number or a circled letter,
  then click the page. Drag instead of clicking to make it any size. Shortcuts: K symbols, N numbers, L letters.
- **Numbers and letters count up** by themselves (1, 2, 3 or A, B, C) when Auto-increment is ticked.
  Use − and + to set the next one.
- **Sign-off stamps:** under **Sign-off**, pick **Prepared by** (P) or **Reviewed by** (R) and click the page.
  The stamp shows your initials and today's date, e.g. `MJ  11/26/2026`. The first time, the app asks for the
  name or initials to use; change it any time with **Change** under Sign-off. Stamps use the current colour,
  can be dragged to any size, and appear in Acrobat's comment list as "Prepared by" or "Reviewed by".
- **Colour and size:** six colours and Small, Medium or Large. Your choices are remembered.
- **Highlight (H):** drag across text. **Note:** click to drop a sticky note and type; Ctrl+Enter or click away to finish.
- **Box, Oval and Pen:** drag to draw.
- **Select (S):** click a mark or comment to move it, drag its corner to resize it, press Del to delete it.
  Double-click a note to edit it. Esc goes back to the hand tool.
- Marks are standard PDF annotations, so they show and print the same in Acrobat and any other PDF reader.
- Ctrl+Z undoes marks too. Save (Ctrl+S) to keep them.

## Editing text

- **Add text (T):** click where the text should start and type. Enter starts a new line. Click away or press
  Ctrl+Enter to finish, Esc to cancel. Pick Sans, Serif or Mono, bold and the size under **New text** in the Marks pane;
  the colour comes from the colour swatches.
- **Edit text (E):** point at any line and a dotted box shows what will change. Click it, retype, press Enter.
  In tables, each cell is its own piece, so you can change one amount without touching the row.
  Clear the box and press Enter to delete the text.
- Where possible the change is made in the PDF itself, in the original font. When that can't be done
  (some fonts only carry the letters already used), the old text is covered with white and retyped in the
  closest standard font, sized to match. Either way, Ctrl+Z undoes it.
- Text in a scanned page is a picture until you run **Read text** (below). After that, Edit text works on it too: the
  old words are covered with white and your text is typed on top.
- **Whole paragraphs:** under **Edit text picks** in the Marks pane, choose **A paragraph**. Pointing now outlines
  the whole paragraph; click it, retype, press Enter, and the lines re-wrap to the paragraph's width at the same
  spacing. If your new text is longer, check it doesn't run into what's below (Ctrl+Z undoes).

## Scanned pages (Read text / OCR)

- A scan or a photo of a page is just a picture, so you can't search, highlight, copy or edit its words. When the page
  you're on is a scan, the status bar says so and the **Read text** button (the scanner icon on the right of the toolbar) lights up.
- Click **Read text** (or Ctrl+Shift+O, or Menu > Pages > Read text on scanned pages). The app reads every scanned page
  in the file and lays the words invisibly over the picture. The pages look exactly the same, but now Search,
  Highlight, copy and Edit text all work. Pages that already have real text are skipped. Press Esc to stop part way.
- It uses the text recognition built into Windows 10 and 11, so nothing goes over the internet and nothing extra is
  installed. It reads in your Windows language. If Windows doesn't have it, the app tells you how to add it
  (Settings > Time & language > Language & region > your language > Language options > Optical character recognition).
- Save afterwards to keep the text in the file. Ctrl+Z takes it out again.
- Small, faint or handwritten text may be misread, so check amounts before you rely on them.

## Uninstall

Settings > Apps > Installed apps > Workpaper PDF > Uninstall.

## For developers

Built on GitHub Actions (`.github/workflows/workpaper-pdf.yml`) with MSVC and CMake.
PDF engine: [PDFium](https://pdfium.googlesource.com/pdfium/) via
[pdfium-binaries](https://github.com/bblanchon/pdfium-binaries). Installer: Inno Setup.
Each build also runs a speed check on `tests/sample-60-pages.pdf` and publishes the timings with the release.
