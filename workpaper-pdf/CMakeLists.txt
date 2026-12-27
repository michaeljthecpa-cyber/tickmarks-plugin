cmake_minimum_required(VERSION 3.20)
project(WorkpaperPDF CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# PDFium prebuilt binaries (https://github.com/bblanchon/pdfium-binaries), unpacked by the build.
set(PDFIUM_DIR "${CMAKE_SOURCE_DIR}/third_party/pdfium" CACHE PATH "PDFium binaries")

add_executable(WorkpaperPDF WIN32 src/main.cpp src/pdf.cpp src/pdfops.cpp src/convert.cpp src/marks.cpp src/annots.cpp src/textedit.cpp src/find.cpp src/ocr.cpp src/ocr_win.cpp res/app.rc)
target_compile_definitions(WorkpaperPDF PRIVATE UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_include_directories(WorkpaperPDF PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(WorkpaperPDF PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib" comctl32 comdlg32 shell32 gdi32 user32 advapi32 ole32 oleaut32 windowscodecs uuid msimg32 gdiplus dwmapi uxtheme windowsapp)
target_compile_options(WorkpaperPDF PRIVATE /W3 /utf-8 /O2)
# OCR uses Windows' built-in text recognition through C++/WinRT (headers ship with the Windows SDK),
# which wants C++20 coroutines.
set_source_files_properties(src/ocr_win.cpp PROPERTIES COMPILE_OPTIONS "/std:c++20;/bigobj;/permissive-")
if(CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION AND CMAKE_WINDOWS_KITS_10_DIR)
  target_include_directories(WorkpaperPDF PRIVATE "${CMAKE_WINDOWS_KITS_10_DIR}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/cppwinrt")
endif()
# The manifest comes from app.rc.
target_link_options(WorkpaperPDF PRIVATE /MANIFEST:NO)
add_custom_command(TARGET WorkpaperPDF POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PDFIUM_DIR}/bin/pdfium.dll" "$<TARGET_FILE_DIR:WorkpaperPDF>")

# Unit tests for the page editing engine.
add_executable(ops_test tests/ops_test.cpp src/pdfops.cpp)
target_include_directories(ops_test PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(ops_test PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib")
target_compile_options(ops_test PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)

# Unit tests for tickmarks and comments.
add_executable(annots_test tests/annots_test.cpp src/annots.cpp src/marks.cpp src/pdfops.cpp)
target_include_directories(annots_test PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(annots_test PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib")
target_compile_options(annots_test PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)

# Unit tests for text editing.
add_executable(textedit_test tests/textedit_test.cpp src/textedit.cpp src/pdfops.cpp)
target_include_directories(textedit_test PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(textedit_test PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib")
target_compile_options(textedit_test PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)

# Unit tests for search.
add_executable(find_test tests/find_test.cpp src/find.cpp)
target_include_directories(find_test PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(find_test PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib")
target_compile_options(find_test PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)

# Unit tests for the OCR text layer (the recogniser itself is checked end to end by the build).
add_executable(ocr_test tests/ocr_test.cpp src/ocr.cpp src/textedit.cpp src/pdfops.cpp)
target_include_directories(ocr_test PRIVATE src "${PDFIUM_DIR}/include")
target_link_libraries(ocr_test PRIVATE "${PDFIUM_DIR}/lib/pdfium.dll.lib")
target_compile_options(ocr_test PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)
