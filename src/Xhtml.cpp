#include <windows.h>
#include <string>
#include <map>
#include <wrl.h>
#include "WebView2.h"

using namespace Microsoft::WRL;

struct WebViewInstance {
    HWND hwnd;              // mIRC window handle
    HWND containerHwnd;     // Win32 child window container
    ICoreWebView2Controller* webviewController;
    ICoreWebView2* webviewWindow;
    bool isReady;
    
    WebViewInstance() : hwnd(NULL), containerHwnd(NULL), webviewController(nullptr), webviewWindow(nullptr), isReady(false) {}
    
    ~WebViewInstance() {
        if (webviewWindow) {
            webviewWindow->Release();
            webviewWindow = nullptr;
        }
        if (webviewController) {
            webviewController->Release();
            webviewController = nullptr;
        }
        if (containerHwnd) {
            DestroyWindow(containerHwnd);
            containerHwnd = NULL;
        }
    }
};

std::map<HWND, WebViewInstance*> g_instances;

extern "C" __declspec(dllexport) int __stdcall attach(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall navigate(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall detach(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall resize(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall status(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall geturl(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall goback(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall goforward(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall refresh(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);
extern "C" __declspec(dllexport) int __stdcall stop(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause);

HMODULE g_hModule = NULL;
bool g_keepLoaded = false;
bool g_classRegistered = false;

LRESULT CALLBACK ContainerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void RegisterContainerClass() {
    if (g_classRegistered) return;
    
    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc.lpfnWndProc = ContainerWndProc;
    wc.hInstance = g_hModule;
    wc.lpszClassName = L"XhtmlContainer";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClassExW(&wc);
    g_classRegistered = true;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        g_hModule = hModule;
        DisableThreadLibraryCalls(hModule);
        // Keep DLL loaded by incrementing reference count
        if (!g_keepLoaded) {
            HMODULE hTemp;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                (LPCWSTR)&DllMain, &hTemp);
            g_keepLoaded = true;
        }
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        // Clean up all instances
        for (auto& pair : g_instances) {
            delete pair.second;
        }
        g_instances.clear();
        break;
    }
    return TRUE;
}

extern "C" __declspec(dllexport) int __stdcall attach(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    if (!data || strlen(data) == 0) {
        strcpy_s(data, 900, "ERROR: No HWND provided");
        return 3;
    }

    HWND targetHwnd = (HWND)atoll(data);
    if (!IsWindow(targetHwnd)) {
        strcpy_s(data, 900, "ERROR: Invalid HWND");
        return 3;
    }

    if (g_instances.find(targetHwnd) != g_instances.end()) {
        strcpy_s(data, 900, "ERROR: Already attached");
        return 3;
    }

    RegisterContainerClass();
    
    // Get mIRC window size
    RECT rect;
    GetClientRect(targetHwnd, &rect);
    
    // Create Win32 child window as container for WebView2
    HWND containerHwnd = CreateWindowExW(
        0,
        L"XhtmlContainer",
        L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
        0, 0,
        rect.right - rect.left,
        rect.bottom - rect.top,
        targetHwnd,
        NULL,
        g_hModule,
        NULL
    );
    
    if (!containerHwnd) {
        strcpy_s(data, 900, "ERROR: Failed to create container window");
        return 3;
    }
    
    // Force window to be visible and updated
    ShowWindow(containerHwnd, SW_SHOW);
    UpdateWindow(containerHwnd);
    SetFocus(containerHwnd);

    WebViewInstance* instance = new WebViewInstance();
    instance->hwnd = targetHwnd;
    instance->containerHwnd = containerHwnd;
    g_instances[targetHwnd] = instance;

    HRESULT hr = CreateCoreWebView2EnvironmentWithOptions(nullptr, nullptr, nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [targetHwnd, containerHwnd, instance](HRESULT result, ICoreWebView2Environment* env) -> HRESULT {
                if (FAILED(result)) return result;

                env->CreateCoreWebView2Controller(containerHwnd,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                        [containerHwnd, instance](HRESULT result, ICoreWebView2Controller* controller) -> HRESULT {
                            if (FAILED(result)) return result;

                            instance->webviewController = controller;
                            instance->webviewController->AddRef();
                            
                            controller->get_CoreWebView2(&instance->webviewWindow);
                            if (instance->webviewWindow) {
                                instance->webviewWindow->AddRef();
                            }

                            RECT bounds;
                            GetClientRect(containerHwnd, &bounds);
                            controller->put_Bounds(bounds);
                            
                            // Make sure WebView2 is visible
                            controller->put_IsVisible(TRUE);
                            controller->put_ZoomFactor(1.0);

                            ICoreWebView2Settings* settings;
                            instance->webviewWindow->get_Settings(&settings);
                            settings->put_IsScriptEnabled(TRUE);
                            settings->put_AreDefaultScriptDialogsEnabled(TRUE);
                            settings->put_IsWebMessageEnabled(TRUE);
                            settings->put_AreDefaultContextMenusEnabled(TRUE);
                            settings->put_AreDevToolsEnabled(TRUE);

                            instance->isReady = true;
                            
                            // Force window to be visible and on top
                            ShowWindow(containerHwnd, SW_SHOW);
                            SetWindowPos(containerHwnd, HWND_TOP, 0, 0, 0, 0, 
                                        SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
                            
                            // Force a redraw
                            InvalidateRect(containerHwnd, NULL, TRUE);
                            UpdateWindow(containerHwnd);
                            SetFocus(containerHwnd);

                            return S_OK;
                        }).Get());
                return S_OK;
            }).Get());

    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
        return 3;
    }
    else {
        delete instance;
        g_instances.erase(targetHwnd);
        strcpy_s(data, 900, "ERROR: Failed to create WebView2");
        return 3;
    }
}

extern "C" __declspec(dllexport) int __stdcall navigate(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    if (!data || strlen(data) == 0) {
        strcpy_s(data, 900, "ERROR: No URL provided");
        return 3;
    }

    char url[900];
    strcpy_s(url, sizeof(url), data);

    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow || !instance->isReady) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    int len = MultiByteToWideChar(CP_UTF8, 0, url, -1, NULL, 0);
    wchar_t* wurl = new wchar_t[len];
    MultiByteToWideChar(CP_UTF8, 0, url, -1, wurl, len);

    HRESULT hr = instance->webviewWindow->Navigate(wurl);
    delete[] wurl;

    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
        return 3;
    }
    else {
        strcpy_s(data, 900, "ERROR: Navigation failed");
        return 3;
    }
}

extern "C" __declspec(dllexport) int __stdcall detach(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (data && strlen(data) > 0) {
        targetHwnd = (HWND)atoll(data);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (instance->webviewController) {
        instance->webviewController->Close();
    }

    delete instance;
    g_instances.erase(targetHwnd);

    strcpy_s(data, 900, "OK");
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall resize(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (data && strlen(data) > 0) {
        targetHwnd = (HWND)atoll(data);
    }
    else if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewController) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    // Resize container window to match mIRC window
    RECT bounds;
    GetClientRect(targetHwnd, &bounds);
    SetWindowPos(instance->containerHwnd, NULL, 0, 0, 
                 bounds.right - bounds.left, bounds.bottom - bounds.top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    
    // Resize WebView2 to match container
    GetClientRect(instance->containerHwnd, &bounds);
    HRESULT hr = instance->webviewController->put_Bounds(bounds);
    
    // Force visibility
    instance->webviewController->put_IsVisible(TRUE);
    
    // Force redraw
    InvalidateRect(instance->containerHwnd, NULL, TRUE);
    UpdateWindow(instance->containerHwnd);

    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
    }
    else {
        strcpy_s(data, 900, "ERROR: Resize failed");
    }
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall status(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    char buffer[900];
    sprintf_s(buffer, sizeof(buffer), "Instances: %d", (int)g_instances.size());
    
    if (!g_instances.empty()) {
        for (auto& pair : g_instances) {
            char temp[200];
            sprintf_s(temp, sizeof(temp), " | HWND:%lld Ready:%s", (long long)pair.first, pair.second->isReady ? "YES" : "NO");
            strcat_s(buffer, sizeof(buffer), temp);
        }
    }
    
    strcpy_s(data, 900, buffer);
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall geturl(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    LPWSTR wurl;
    HRESULT hr = instance->webviewWindow->get_Source(&wurl);
    if (SUCCEEDED(hr) && wurl) {
        WideCharToMultiByte(CP_UTF8, 0, wurl, -1, data, 900, NULL, NULL);
        CoTaskMemFree(wurl);
        return 3;
    }
    else {
        strcpy_s(data, 900, "ERROR: Failed to get URL");
        return 3;
    }
}

extern "C" __declspec(dllexport) int __stdcall goback(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    HRESULT hr = instance->webviewWindow->GoBack();
    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
    }
    else {
        strcpy_s(data, 900, "ERROR: Cannot go back");
    }
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall goforward(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    HRESULT hr = instance->webviewWindow->GoForward();
    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
    }
    else {
        strcpy_s(data, 900, "ERROR: Cannot go forward");
    }
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall refresh(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    HRESULT hr = instance->webviewWindow->Reload();
    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
    }
    else {
        strcpy_s(data, 900, "ERROR: Refresh failed");
    }
    return 3;
}

extern "C" __declspec(dllexport) int __stdcall stop(HWND mWnd, HWND aWnd, char* data, char* parms, BOOL show, BOOL nopause) {
    HWND targetHwnd = NULL;
    if (parms && strlen(parms) > 0) {
        targetHwnd = (HWND)atoll(parms);
    }
    else if (!g_instances.empty()) {
        targetHwnd = g_instances.begin()->first;
    }

    if (!targetHwnd || g_instances.find(targetHwnd) == g_instances.end()) {
        strcpy_s(data, 900, "ERROR: No WebView attached");
        return 3;
    }

    WebViewInstance* instance = g_instances[targetHwnd];
    if (!instance->webviewWindow) {
        strcpy_s(data, 900, "ERROR: WebView not initialized");
        return 3;
    }

    HRESULT hr = instance->webviewWindow->Stop();
    if (SUCCEEDED(hr)) {
        strcpy_s(data, 900, "OK");
    }
    else {
        strcpy_s(data, 900, "ERROR: Stop failed");
    }
    return 3;
}
