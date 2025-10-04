#include <windows.h>
#include <tchar.h>

#define IDC_EDIT1 101
#define IDC_EDIT2 102
#define IDC_EDIT3 103
#define IDC_BUTTON_VERIFY 104
#define IDC_RESULT_LABEL 105

HINSTANCE hInst;
LPCWSTR szWindowClass = L"TrianguloApp";
LPCWSTR szTitle = L"Verifica se forma um triangulo";

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPWSTR lpCmdLine, int nCmdShow)
{
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = szWindowClass;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClass(&wc);

    HWND hWnd = CreateWindow(szWindowClass, szTitle,
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        CreateWindow(L"Static", L"Lado A:", WS_CHILD | WS_VISIBLE,
            30, 30, 50, 20, hWnd, nullptr, hInst, nullptr);
        CreateWindow(L"Edit", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            90, 30, 100, 25, hWnd, (HMENU)IDC_EDIT1, hInst, nullptr);

        CreateWindow(L"Static", L"Lado B:", WS_CHILD | WS_VISIBLE,
            30, 70, 50, 20, hWnd, nullptr, hInst, nullptr);
        CreateWindow(L"Edit", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            90, 70, 100, 25, hWnd, (HMENU)IDC_EDIT2, hInst, nullptr);

        CreateWindow(L"Static", L"Lado C:", WS_CHILD | WS_VISIBLE,
            30, 110, 50, 20, hWnd, nullptr, hInst, nullptr);
        CreateWindow(L"Edit", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            90, 110, 100, 25, hWnd, (HMENU)IDC_EDIT3, hInst, nullptr);

        CreateWindow(L"Button", L"Verificar", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            90, 150, 100, 30, hWnd, (HMENU)IDC_BUTTON_VERIFY, hInst, nullptr);

        CreateWindow(L"Static", L"", WS_CHILD | WS_VISIBLE,
            30, 200, 300, 25, hWnd, (HMENU)IDC_RESULT_LABEL, hInst, nullptr);
    }
    break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BUTTON_VERIFY)
        {
            wchar_t buffer[10];
            int a, b, c;

            GetWindowText(GetDlgItem(hWnd, IDC_EDIT1), buffer, 10);
            a = _wtoi(buffer);

            GetWindowText(GetDlgItem(hWnd, IDC_EDIT2), buffer, 10);
            b = _wtoi(buffer);

            GetWindowText(GetDlgItem(hWnd, IDC_EDIT3), buffer, 10);
            c = _wtoi(buffer);

            const wchar_t* result;
            if (a <= 0 || b <= 0 || c <= 0)
                result = L"Os lados devem ser maiores que zero.";
            else if (a + b > c && a + c > b && b + c > a)
                result = L"Forma um triangulo!";
            else
                result = L"Nao forma um triangulo.";

            SetWindowText(GetDlgItem(hWnd, IDC_RESULT_LABEL), result);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
