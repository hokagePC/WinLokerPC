#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

static ULONGLONG g_start = 0;
static ULONGLONG g_warningUntil = 0;
static std::wstring g_input;
static bool g_showInput = false;
static constexpr COLORREF BLUE = RGB(0, 0, 170);

static void fill(HDC dc, const RECT& r, COLORREF color) {
    HBRUSH b = CreateSolidBrush(color);
    FillRect(dc, &r, b);
    DeleteObject(b);
}

static void text(HDC dc, int x, int y, const std::wstring& value,
                 int size = 18, COLORREF color = RGB(255,255,255),
                 bool bold = false, const wchar_t* face = L"Consolas") {
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    HFONT font = CreateFontW(size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, face);
    HFONT old = (HFONT)SelectObject(dc, font);
    TextOutW(dc, x, y, value.c_str(), (int)value.size());
    SelectObject(dc, old);
    DeleteObject(font);
}

static void centered(HDC dc, const RECT& r, int y, const std::wstring& value,
                     int size, COLORREF color, bool bold = false) {
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    HFONT font = CreateFontW(size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    HFONT old = (HFONT)SelectObject(dc, font);
    RECT line = r;
    line.top = y;
    line.bottom = y + size + 12;
    DrawTextW(dc, value.c_str(), -1, &line, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, old);
    DeleteObject(font);
}

static void frame(HDC dc, int x, int y, int w, int h, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = (HPEN)SelectObject(dc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
    Rectangle(dc, x, y, x + w, y + h);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

static void watermark(HDC dc, const RECT& r) {
    centered(dc, r, 10, L"HOKAGE VISUAL DEMO  |  SIMULATION ONLY  |  ESC = EXIT",
             13, RGB(210, 220, 255), true);
}

static void drawIntro(HDC dc, const RECT& r, ULONGLONG elapsed) {
    fill(dc, r, RGB(0,0,0));
    centered(dc, r, r.bottom / 2 - 65, L"HOKAGE", 56, RGB(255,255,255), true);
    centered(dc, r, r.bottom / 2 + 5, L"VISUAL DEMO", 24, RGB(255,65,65), true);
    centered(dc, r, r.bottom / 2 + 55, L"A harmless screen-effect demonstration", 15, RGB(160,160,160));
    watermark(dc, r);
}

static void drawBoot(HDC dc, const RECT& r, ULONGLONG elapsed) {
    fill(dc, r, RGB(105,0,0));
    centered(dc, r, 35, L"ВАС ЗАМЕТИЛИ", 30, RGB(255,255,255), true);
    centered(dc, r, 82, L"BOOT ERROR : 0x0000DEMO", 17, RGB(255,210,210), true);
    centered(dc, r, 112, L"BOOT ERROR : 0x0000FAKE", 17, RGB(255,210,210), true);

    const char* art = R"ART(
                ...
              ;::::;
            ;::::; :;
          ;:::::'   :;
         ;:::::;     ;.
        ,:::::'       ;           OOO\
        ::::::;       ;          OOOOO\
        ;:::::;       ;         OOOOOOOO
       ,;::::::;     ;'         / OOOOOOO
     ;:::::::::`. ,,,;.        /  / DOOOOOO
   .';:::::::::::::::::;,     /  /     DOOOO
  ,::::::;::::::;;;;::::;,   /  /        DOOO
 ;`::::::`'::::::;;;::::: ,#/  /          DOOO
 :`:::::::`;::::::;;::: ;::#  /            DOOO
 ::`:::::::`;:::::::: ;::::# /              DOO
 `:`:::::::`;:::::: ;::::::#/               DOO
  :::`:::::::`;; ;:::::::::##                OO
  ::::`:::::::`;::::::::;:::#                OO
  `:::::`::::::::::::;'`:;::#                O
   `:::::`::::::::;' /  / `:#
    ::::::`:::::;'  /  /   `#
)ART";
    std::istringstream stream(art);
    std::string line;
    std::vector<std::string> lines;
    while (std::getline(stream, line)) lines.push_back(line);
    int visible = (int)((elapsed - 3500) / 170) + 1;
    visible = std::clamp(visible, 0, (int)lines.size());
    HFONT font = CreateFontA(15,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH|FF_MODERN,"Consolas");
    HFONT old = (HFONT)SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255,235,235));
    int y = 155;
    for (int i = 0; i < visible; ++i) {
        TextOutA(dc, 25, y, lines[i].c_str(), (int)lines[i].size());
        y += 18;
    }
    SelectObject(dc, old);
    DeleteObject(font);
    watermark(dc, r);
}

static void drawBlueScreen(HDC dc, const RECT& r) {
    fill(dc, r, BLUE);
    RECT panel{ r.left + 55, r.top + 65, r.right - 55, r.bottom - 55 };
    frame(dc, panel.left, panel.top, panel.right-panel.left, panel.bottom-panel.top, RGB(255,255,255));
    centered(dc, panel, panel.top + 15, L"HOKAGE CLIENT — ДЕМОНСТРАЦИОННЫЙ ЭКРАН", 20, RGB(255,255,255), true);
    centered(dc, panel, panel.top + 55, L"Это визуальная имитация старого экрана блокировки.", 16, RGB(255,255,255));
    centered(dc, panel, panel.top + 85, L"Никакие файлы не зашифрованы и система не заблокирована.", 14, RGB(255,255,255));
    centered(dc, panel, panel.top + 125, L"ДЕМО-ТАЙМЕР: 48:00:00", 22, RGB(255,255,255), true);

    int left = panel.left + 75;
    int top = panel.top + 185;
    frame(dc, left, top, panel.right - panel.left - 150, 30, RGB(255,255,255));
    std::wstring shown = g_input.empty() ? L"Демо-поле ввода (не отправляет данные)" : g_input;
    text(dc, left + 8, top + 5, shown, 14, RGB(255,255,255));
    centered(dc, panel, top + 45, L"[ F1 — показать предупреждение ]     [ ESC — выход ]", 14, RGB(255,255,255));
    centered(dc, panel, panel.bottom - 45, L"DEMO MODE — НИКАКИХ ИЗМЕНЕНИЙ В WINDOWS", 13, RGB(190,230,255), true);
    watermark(dc, r);
}

static void drawWarning(HDC dc, const RECT& r) {
    fill(dc, r, RGB(120,0,0));
    centered(dc, r, r.bottom/2 - 70, L"ОБНАРУЖЕНА ДЕМО-СИМУЛЯЦИЯ", 27, RGB(255,255,255), true);
    centered(dc, r, r.bottom/2 - 20, L"ЭТО НЕ НАСТОЯЩЕЕ СИСТЕМНОЕ ПРЕДУПРЕЖДЕНИЕ", 17, RGB(255,220,220), true);
    centered(dc, r, r.bottom/2 + 30, L"Нажми ESC, чтобы закрыть программу", 17, RGB(255,255,255));
    watermark(dc, r);
}

static void render(HWND hwnd, HDC dc) {
    RECT r{};
    GetClientRect(hwnd, &r);
    ULONGLONG now = GetTickCount64();
    ULONGLONG elapsed = now - g_start;
    if (now < g_warningUntil) {
        drawWarning(dc, r);
    } else if (elapsed < 2500) {
        drawIntro(dc, r, elapsed);
    } else if (elapsed < 9500) {
        drawBoot(dc, r, elapsed);
    } else {
        drawBlueScreen(dc, r);
    }
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        g_start = GetTickCount64();
        SetTimer(hwnd, 1, 80, nullptr);
        return 0;
    case WM_TIMER:
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) { DestroyWindow(hwnd); return 0; }
        if (wp == VK_F1) { g_warningUntil = GetTickCount64() + 2800; InvalidateRect(hwnd, nullptr, TRUE); return 0; }
        if (wp == VK_BACK && !g_input.empty()) { g_input.pop_back(); InvalidateRect(hwnd, nullptr, TRUE); return 0; }
        break;
    case WM_CHAR:
        if (wp >= 32 && wp < 127 && g_input.size() < 32) {
            g_input.push_back((wchar_t)wp);
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        }
        break;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        render(hwnd, dc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    const wchar_t CLASS_NAME[] = L"HokageVisualDemoWindow";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"Hokage Visual Demo — Simulation Only",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1000, 650,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
