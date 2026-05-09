 
#include <windows.h>
#include <string>

// دالة فحص قوة الباسورد
std::wstring CheckPassword(std::wstring pass) {
    if (pass.length() < 6) return L"Status: Very Weak 🔴";
    bool hasNum = false, hasCap = false;
    for (char c : pass) {
        if (isdigit(c)) hasNum = true;
        if (isupper(c)) hasCap = true;
    }
    if (hasNum && hasCap) return L"Status: Strong ✅";
    return L"Status: Medium 🟡";
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static HWND hEdit, hButton, hStatus;
    switch (uMsg) {
    case WM_CREATE:
        CreateWindowW(L"Static", L"Enter Password:", WS_VISIBLE | WS_CHILD, 20, 20, 150, 20, hwnd, NULL, NULL, NULL);
        hEdit = CreateWindowW(L"Edit", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD, 20, 50, 200, 25, hwnd, NULL, NULL, NULL);
        hButton = CreateWindowW(L"Button", L"Check Strength", WS_VISIBLE | WS_CHILD, 20, 90, 150, 30, hwnd, (HMENU)1, NULL, NULL);
        hStatus = CreateWindowW(L"Static", L"Status: Waiting...", WS_VISIBLE | WS_CHILD, 20, 130, 200, 20, hwnd, NULL, NULL, NULL);
        break;
    case WM_COMMAND:
        if (LOWORD(wParam) == 1) {
            wchar_t pass[100];
            GetWindowTextW(hEdit, pass, 100);
            SetWindowTextW(hStatus, CheckPassword(pass).c_str());
        }
        break;
    case WM_DESTROY: PostQuitMessage(0); break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"PassClass";
    WNDCLASSW wc = {}; wc.lpfnWndProc = WindowProc; wc.hInstance = hInst; wc.lpszClassName = CLASS_NAME;
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"Cybersecurity Password Checker", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 400, 200, 300, 250, NULL, NULL, hInst, NULL);
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    return 0;
}
