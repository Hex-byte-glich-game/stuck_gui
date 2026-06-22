// stuck_gui.cpp
#include "stuck_gui.hpp"
#include <algorithm>
#include <sstream>
#include <thread>

namespace stuck_gui {

    Color::Color(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}

    D3DCOLOR Color::ToD3D() const {
        return D3DCOLOR_RGBA((int)(r * 255), (int)(g * 255), (int)(b * 255), (int)(a * 255));
    }

    Rect::Rect(float _x, float _y, float _w, float _h) : x(_x), y(_y), width(_w), height(_h) {}

    bool Rect::Contains(float px, float py) const {
        return px >= x && px <= x + width && py >= y && py <= y + height;
    }

    Button::Button(const std::string& _text, float _x, float _y, float _w, float _h)
        : rect(_x, _y, _w, _h), text(_text),
        normalColor(0.3f, 0.6f, 0.9f, 1.0f),
        hoverColor(0.4f, 0.7f, 1.0f, 1.0f),
        pressedColor(0.2f, 0.4f, 0.7f, 1.0f),
        isHovered(false), isPressed(false) {
    }

    void Button::SetOnClick(std::function<void()> callback) { onClick = callback; }

    void Button::SetColors(Color normal, Color hover, Color pressed) {
        normalColor = normal;
        hoverColor = hover;
        pressedColor = pressed;
    }

    void Button::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        Color color = normalColor;
        if (isPressed) color = pressedColor;
        else if (isHovered) color = hoverColor;

        DrawFilledRect(device, rect.x, rect.y, rect.width, rect.height, color);
        DrawRect(device, rect.x, rect.y, rect.width, rect.height, Color(1, 1, 1, 0.3f));
        float textWidth = (float)text.length() * 6;
        float textX = rect.x + (rect.width - textWidth) / 2;
        DrawText(font, textX, rect.y + 7, text, Color(1, 1, 1, 1));
    }

    void Button::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {
        isHovered = rect.Contains(mouseX, mouseY);
        if (isHovered && leftClicked) {
            isPressed = true;
            if (onClick) onClick();
        }
        if (!leftDown) {
            isPressed = false;
        }
    }

    Checkbox::Checkbox(const std::string& _label, float _x, float _y)
        : rect(_x, _y, 15, 15), label(_label), checked(false) {
    }

    void Checkbox::SetOnToggle(std::function<void(bool)> callback) { onToggle = callback; }

    void Checkbox::SetChecked(bool value) {
        checked = value;
        if (onToggle) onToggle(checked);
    }

    void Checkbox::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        DrawRect(device, rect.x, rect.y, rect.width, rect.height, Color(0.5f, 0.5f, 0.5f, 0.8f));
        if (checked) {
            DrawFilledRect(device, rect.x + 2, rect.y + 2,
                rect.width - 4, rect.height - 4,
                Color(0.3f, 0.6f, 0.9f, 1));
        }
        DrawText(font, rect.x + 20, rect.y - 2, label, Color(0.9f, 0.9f, 0.9f, 1));
    }

    void Checkbox::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {
        if (rect.Contains(mouseX, mouseY) && leftClicked) {
            checked = !checked;
            if (onToggle) onToggle(checked);
        }
    }

    Slider::Slider(const std::string& _label, float _x, float _y, float _w)
        : rect(_x, _y, _w, 20), label(_label), value(0.5f),
        minValue(0.0f), maxValue(1.0f), isDragging(false) {
    }

    void Slider::SetOnChange(std::function<void(float)> callback) { onChange = callback; }

    void Slider::SetValue(float val) {
        value = std::clamp(val, minValue, maxValue);
        if (onChange) onChange(value);
    }

    void Slider::SetRange(float min, float max) { minValue = min; maxValue = max; }

    void Slider::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        DrawText(font, rect.x, rect.y - 20,
            label + ": " + std::to_string((int)(value * 100)) + "%",
            Color(0.9f, 0.9f, 0.9f, 1));
        DrawFilledRect(device, rect.x, rect.y + 10, rect.width, 6, Color(0.3f, 0.3f, 0.3f, 0.8f));
        float fillWidth = rect.width * value;
        DrawFilledRect(device, rect.x, rect.y + 10, fillWidth, 6, Color(0.3f, 0.6f, 0.9f, 0.9f));
        float thumbX = rect.x + fillWidth - 8;
        DrawFilledRect(device, thumbX, rect.y + 5, 16, 16, Color(0.5f, 0.7f, 1, 0.9f));
        DrawRect(device, thumbX, rect.y + 5, 16, 16, Color(1, 1, 1, 0.5f));
    }

    void Slider::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {
        float thumbX = rect.x + (rect.width - 16) * value;
        Rect thumbRect = { thumbX, rect.y + 5, 16, 16 };
        if (leftClicked && (thumbRect.Contains(mouseX, mouseY) || rect.Contains(mouseX, mouseY))) {
            isDragging = true;
        }
        if (isDragging && leftDown) {
            float relativeX = mouseX - rect.x;
            value = relativeX / rect.width;
            value = std::clamp(value, 0.0f, 1.0f);
            if (onChange) onChange(value);
        }
        if (!leftDown) isDragging = false;
    }

    Label::Label(const std::string& _text, float _x, float _y)
        : text(_text), x(_x), y(_y), color(1, 1, 1, 1) {
    }

    void Label::SetText(const std::string& _text) { text = _text; }
    void Label::SetColor(Color _color) { color = _color; }

    void Label::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        DrawText(font, x, y, text, color);
    }

    void Label::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {}

    ProgressBar::ProgressBar(float _x, float _y, float _w, float _h)
        : rect(_x, _y, _w, _h), progress(0.0f),
        bgColor(0.2f, 0.2f, 0.2f, 0.8f), fgColor(0.3f, 0.8f, 0.3f, 0.9f) {
    }

    void ProgressBar::SetProgress(float value) { progress = std::clamp(value, 0.0f, 1.0f); }

    void ProgressBar::SetColors(Color background, Color foreground) {
        bgColor = background;
        fgColor = foreground;
    }

    void ProgressBar::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        DrawFilledRect(device, rect.x, rect.y, rect.width, rect.height, bgColor);
        DrawFilledRect(device, rect.x, rect.y, rect.width * progress, rect.height, fgColor);
        DrawRect(device, rect.x, rect.y, rect.width, rect.height, Color(1, 1, 1, 0.3f));
    }

    void ProgressBar::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {}

    Window::Window(const std::string& _title, float x, float y, float w, float h)
        : rect(x, y, w, h), title(_title), visible(true),
        isDragging(false), dragOffsetX(0), dragOffsetY(0), isFocused(false) {
    }

    Window::~Window() = default;

    Button* Window::AddButton(const std::string& text, float x, float y, float w, float h) {
        auto button = std::make_unique<Button>(text, rect.x + x, rect.y + 30 + y, w, h);
        Button* ptr = button.get();
        widgets.push_back(std::move(button));
        return ptr;
    }

    Checkbox* Window::AddCheckbox(const std::string& label, float x, float y) {
        auto checkbox = std::make_unique<Checkbox>(label, rect.x + x, rect.y + 30 + y);
        Checkbox* ptr = checkbox.get();
        widgets.push_back(std::move(checkbox));
        return ptr;
    }

    Slider* Window::AddSlider(const std::string& label, float x, float y, float w) {
        auto slider = std::make_unique<Slider>(label, rect.x + x, rect.y + 30 + y, w);
        Slider* ptr = slider.get();
        widgets.push_back(std::move(slider));
        return ptr;
    }

    Label* Window::AddLabel(const std::string& text, float x, float y) {
        auto label = std::make_unique<Label>(text, rect.x + x, rect.y + 30 + y);
        Label* ptr = label.get();
        widgets.push_back(std::move(label));
        return ptr;
    }

    ProgressBar* Window::AddProgressBar(float x, float y, float w, float h) {
        auto pb = std::make_unique<ProgressBar>(rect.x + x, rect.y + 30 + y, w, h);
        ProgressBar* ptr = pb.get();
        widgets.push_back(std::move(pb));
        return ptr;
    }

    void Window::SetTitle(const std::string& _title) { title = _title; }
    void Window::SetPosition(float x, float y) { rect.x = x; rect.y = y; }
    void Window::SetSize(float w, float h) { rect.width = w; rect.height = h; }
    void Window::SetVisible(bool _visible) { visible = _visible; }

    void Window::SetOnClose(std::function<void()> callback) { onClose = callback; }
    void Window::SetOnFocus(std::function<void()> callback) { onFocus = callback; }

    void Window::Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) {
        if (!visible || !device) return;
        DrawFilledRect(device, rect.x + 5, rect.y + 5, rect.width, rect.height, Color(0, 0, 0, 0.3f));
        DrawFilledRect(device, rect.x, rect.y, rect.width, rect.height, Color(0.12f, 0.12f, 0.15f, 0.9f));
        DrawRect(device, rect.x, rect.y, rect.width, rect.height, Color(0.3f, 0.5f, 0.8f, 0.5f));
        DrawFilledRect(device, rect.x, rect.y, rect.width, 30, Color(0.2f, 0.3f, 0.5f, 0.9f));
        DrawText(font, rect.x + 10, rect.y + 5, title, Color(1, 1, 1, 1));
        float closeX = rect.x + rect.width - 30;
        DrawFilledRect(device, closeX, rect.y + 5, 20, 20, Color(0.8f, 0.2f, 0.2f, 0.7f));
        DrawText(font, closeX + 5, rect.y + 5, "X", Color(1, 1, 1, 1));
        for (auto& widget : widgets) {
            if (widget->IsVisible()) {
                widget->Render(device, font);
            }
        }
    }

    void Window::Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) {
        if (!visible) return;
        if (leftClicked && IsCloseButtonHit(mouseX, mouseY)) {
            visible = false;
            if (onClose) onClose();
            return;
        }
        if (leftClicked && IsTitleBarHit(mouseX, mouseY)) {
            isDragging = true;
            dragOffsetX = mouseX - rect.x;
            dragOffsetY = mouseY - rect.y;
            isFocused = true;
            if (onFocus) onFocus();
        }
        if (isDragging && leftDown) {
            rect.x = mouseX - dragOffsetX;
            rect.y = mouseY - dragOffsetY;
            UpdateWidgetPositions();
            Overlay::GetInstance().InvalidateWindow();
        }
        if (!leftDown) {
            isDragging = false;
        }
        for (auto& widget : widgets) {
            if (widget->IsVisible()) {
                widget->Update(mouseX - rect.x, mouseY - rect.y - 30, leftDown, leftClicked);
            }
        }
    }

    void Window::UpdateWidgetPositions() {}

    bool Window::IsTitleBarHit(int x, int y) const {
        float closeX = rect.x + rect.width - 30;
        return x >= rect.x && x <= closeX && y >= rect.y && y <= rect.y + 30;
    }

    bool Window::IsCloseButtonHit(int x, int y) const {
        float closeX = rect.x + rect.width - 30;
        return x >= closeX && x <= closeX + 20 && y >= rect.y + 5 && y <= rect.y + 25;
    }

    Overlay& Overlay::GetInstance() {
        static Overlay instance;
        return instance;
    }

    bool Overlay::Initialize() {
        if (initialized) return true;
        hInstance = GetModuleHandle(nullptr);
        if (!CreateOverlayWindow()) return false;
        if (!InitDirectX()) {
            DestroyWindow(hwnd);
            return false;
        }
        initialized = true;
        running = true;
        return true;
    }

    void Overlay::Shutdown() {
        running = false;
        CleanupDirectX();
        if (hwnd) {
            DestroyWindow(hwnd);
            hwnd = nullptr;
        }
        initialized = false;
        if (onShutdown) onShutdown();
    }

    Window* Overlay::CreateWindows(const std::string& title, float x, float y, float w, float h) {
        auto window = std::make_unique<Window>(title, x, y, w, h);
        Window* ptr = window.get();
        windows.push_back(std::move(window));
        return ptr;
    }

    void Overlay::RemoveWindow(Window* window) {
        auto it = std::find_if(windows.begin(), windows.end(),
            [window](const std::unique_ptr<Window>& w) { return w.get() == window; });
        if (it != windows.end()) {
            windows.erase(it);
        }
    }

    void Overlay::ClearWindows() { windows.clear(); }

    void Overlay::Show() { visible = true; }
    void Overlay::Hide() { visible = false; }
    void Overlay::ToggleVisibility() { visible = !visible; }

    void Overlay::Run() {
        if (!initialized) {
            if (!Initialize()) {
                std::cerr << "Failed to initialize overlay" << std::endl;
                return;
            }
        }
        std::cout << "Stuck GUI Framework running..." << std::endl;
        std::cout << "Controls: INSERT to toggle, ESC to exit" << std::endl;
        MSG msg = {};
        while (running) {
            ProcessMessages();
            UpdateFrame();
            RenderFrame();
            Sleep(10);
        }
        Shutdown();
    }

    void Overlay::Stop() { running = false; }

    void Overlay::InvalidateWindow() {
        if (hwnd) {
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    }

    void Overlay::SetTransparent(bool _transparent) {
        transparent = _transparent;
        if (hwnd) {
            SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
        }
    }

    void Overlay::SetClickThrough(bool _clickThrough) {
        clickThrough = _clickThrough;
        if (hwnd) {
            LONG style = GetWindowLong(hwnd, GWL_EXSTYLE);
            if (clickThrough) {
                style |= WS_EX_TRANSPARENT;
            }
            else {
                style &= ~WS_EX_TRANSPARENT;
            }
            SetWindowLong(hwnd, GWL_EXSTYLE, style);
        }
    }

    void Overlay::SetAlwaysOnTop(bool _alwaysOnTop) {
        alwaysOnTop = _alwaysOnTop;
        if (hwnd) {
            SetWindowPos(hwnd, alwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
        }
    }

    void Overlay::SetBackgroundColor(Color color) { backgroundColor = color; }

    void Overlay::SetOnRender(std::function<void()> callback) { onRender = callback; }
    void Overlay::SetOnUpdate(std::function<void()> callback) { onUpdate = callback; }
    void Overlay::SetOnShutdown(std::function<void()> callback) { onShutdown = callback; }

    bool Overlay::CreateOverlayWindow() {
        WNDCLASSEX wc = {};
        wc.cbSize = sizeof(WNDCLASSEX);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WndProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
        wc.lpszClassName = L"StuckOverlayClass";
        if (!RegisterClassEx(&wc)) {
            std::cerr << "Failed to register window class" << std::endl;
            return false;
        }
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        DWORD exStyle = WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW;
        hwnd = CreateWindowEx(
            exStyle,
            L"StuckOverlayClass",
            L"Stuck GUI Overlay",
            WS_POPUP,
            0, 0, screenWidth, screenHeight,
            nullptr, nullptr, hInstance, nullptr
        );
        if (!hwnd) {
            std::cerr << "Failed to create overlay window" << std::endl;
            return false;
        }
        SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
        return true;
    }

    bool Overlay::InitDirectX() {
        d3d = Direct3DCreate9(D3D_SDK_VERSION);
        if (!d3d) {
            std::cerr << "Failed to create Direct3D9" << std::endl;
            return false;
        }
        ZeroMemory(&d3dpp, sizeof(d3dpp));
        d3dpp.Windowed = TRUE;
        d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        d3dpp.hDeviceWindow = hwnd;
        d3dpp.BackBufferFormat = D3DFMT_A8R8G8B8;
        d3dpp.BackBufferCount = 1;
        d3dpp.EnableAutoDepthStencil = TRUE;
        d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
        d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        HRESULT hr = d3d->CreateDevice(
            D3DADAPTER_DEFAULT,
            D3DDEVTYPE_HAL,
            hwnd,
            D3DCREATE_HARDWARE_VERTEXPROCESSING,
            &d3dpp,
            &device
        );
        if (FAILED(hr)) {
            std::cerr << "Failed to create Direct3D9 device: 0x" << std::hex << hr << std::endl;
            d3d->Release();
            return false;
        }
        hr = D3DXCreateFont(device, 16, 0, FW_BOLD, 1, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            TEXT("Arial"), &font);
        if (FAILED(hr)) {
            std::cerr << "Failed to create font" << std::endl;
        }
        return true;
    }

    void Overlay::CleanupDirectX() {
        if (font) { font->Release(); font = nullptr; }
        if (device) { device->Release(); device = nullptr; }
        if (d3d) { d3d->Release(); d3d = nullptr; }
    }

    void Overlay::ProcessMessages() {
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT) {
                running = false;
            }
        }
    }

    void Overlay::UpdateFrame() {
        if (onUpdate) onUpdate();
        bool wasClicked = mouseLeftClicked;
        for (auto& window : windows) {
            window->Update(mouseX, mouseY, mouseLeftDown, wasClicked);
        }
        mouseLeftClicked = false;
    }

    void Overlay::RenderFrame() {
        if (!visible || !device) return;
        device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
            backgroundColor.ToD3D(), 1.0f, 0);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        if (SUCCEEDED(device->BeginScene())) {
            for (auto& window : windows) {
                window->Render(device, font);
            }
            if (onRender) onRender();
            device->EndScene();
        }
        device->Present(nullptr, nullptr, nullptr, nullptr);
    }

    LRESULT CALLBACK Overlay::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        Overlay& overlay = GetInstance();
        return overlay.HandleMessage(hWnd, msg, wParam, lParam);
    }

    LRESULT Overlay::HandleMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
        case WM_DESTROY:
            running = false;
            PostQuitMessage(0);
            return 0;
        case WM_LBUTTONDOWN:
            mouseLeftDown = true;
            mouseLeftClicked = true;
            mouseX = LOWORD(lParam);
            mouseY = HIWORD(lParam);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONUP:
            mouseLeftDown = false;
            return 0;
        case WM_MOUSEMOVE:
            mouseX = LOWORD(lParam);
            mouseY = HIWORD(lParam);
            if (mouseLeftDown) {
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_INSERT) {
                ToggleVisibility();
            }
            else if (wParam == VK_ESCAPE) {
                running = false;
            }
            return 0;
        default:
            return DefWindowProc(hWnd, msg, wParam, lParam);
        }
    }

    void Begin() {
        Overlay::GetInstance().Run();
    }

    void Shutdown() {
        Overlay::GetInstance().Shutdown();
    }

    Overlay& GetOverlay() {
        return Overlay::GetInstance();
    }

    void DrawFilledRect(LPDIRECT3DDEVICE9 device, float x, float y, float w, float h, Color color) {
        if (!device) return;
        struct Vertex { float x, y, z, rhw; D3DCOLOR color; };
        Vertex vertices[] = {
            { x, y, 0.0f, 1.0f, color.ToD3D() },
            { x + w, y, 0.0f, 1.0f, color.ToD3D() },
            { x, y + h, 0.0f, 1.0f, color.ToD3D() },
            { x + w, y + h, 0.0f, 1.0f, color.ToD3D() }
        };
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetTexture(0, nullptr);
        device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(Vertex));
    }

    void DrawRect(LPDIRECT3DDEVICE9 device, float x, float y, float w, float h, Color color) {
        if (!device) return;
        struct Vertex { float x, y, z, rhw; D3DCOLOR color; };
        Vertex vertices[] = {
            { x, y, 0.0f, 1.0f, color.ToD3D() },
            { x + w, y, 0.0f, 1.0f, color.ToD3D() },
            { x + w, y + h, 0.0f, 1.0f, color.ToD3D() },
            { x, y + h, 0.0f, 1.0f, color.ToD3D() },
            { x, y, 0.0f, 1.0f, color.ToD3D() }
        };
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetTexture(0, nullptr);
        device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        device->DrawPrimitiveUP(D3DPT_LINESTRIP, 4, vertices, sizeof(Vertex));
    }

    void DrawText(LPD3DXFONT font, float x, float y, const std::string& text, Color color) {
        if (!font) return;
        RECT rect = { (LONG)x, (LONG)y, (LONG)(x + 800), (LONG)(y + 100) };
        font->DrawText(nullptr, std::wstring(text.begin(), text.end()).c_str(),
            -1, &rect, DT_LEFT | DT_NOCLIP, color.ToD3D());
    }

}