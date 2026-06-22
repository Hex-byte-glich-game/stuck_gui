// stuck_gui.hpp
#pragma once
#include "sdx.hpp"

namespace stuck_gui {

    struct Color {
        float r, g, b, a;
        Color(float _r = 1, float _g = 1, float _b = 1, float _a = 1);
        D3DCOLOR ToD3D() const;
    };

    struct Rect {
        float x, y, width, height;
        Rect(float _x = 0, float _y = 0, float _w = 0, float _h = 0);
        bool Contains(float px, float py) const;
    };

    class IWidget {
    public:
        virtual ~IWidget() = default;
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) = 0;
        virtual void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) = 0;
        virtual bool IsVisible() const { return true; }
        virtual void SetVisible(bool visible) {}
    };

    class Button : public IWidget {
    public:
        Button(const std::string& text, float x, float y, float w, float h);
        void SetOnClick(std::function<void()> callback);
        void SetColors(Color normal, Color hover, Color pressed);
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) override;
        virtual void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) override;
    private:
        Rect rect;
        std::string text;
        Color normalColor, hoverColor, pressedColor;
        bool isHovered, isPressed;
        std::function<void()> onClick;
    };

    class Checkbox : public IWidget {
    public:
        Checkbox(const std::string& label, float x, float y);
        void SetOnToggle(std::function<void(bool)> callback);
        bool IsChecked() const { return checked; }
        void SetChecked(bool value);
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) override;
        virtual void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) override;
    private:
        Rect rect;
        std::string label;
        bool checked;
        std::function<void(bool)> onToggle;
    };

    class Slider : public IWidget {
    public:
        Slider(const std::string& label, float x, float y, float w);
        void SetOnChange(std::function<void(float)> callback);
        float GetValue() const { return value; }
        void SetValue(float val);
        void SetRange(float min, float max);
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) override;
        virtual void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) override;
    private:
        Rect rect;
        std::string label;
        float value, minValue, maxValue;
        bool isDragging;
        std::function<void(float)> onChange;
    };

    class Label : public IWidget {
    public:
        Label(const std::string& text, float x, float y);
        void SetText(const std::string& text);
        void SetColor(Color color);
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) override;
        void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) override;
    private:
        std::string text;
        float x, y;
        Color color;
    };

    class ProgressBar : public IWidget {
    public:
        ProgressBar(float x, float y, float w, float h);
        void SetProgress(float value);
        void SetColors(Color background, Color foreground);
        virtual void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font) override;
        void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked) override;
    private:
        Rect rect;
        float progress;
        Color bgColor, fgColor;
    };

    class Window {
    public:
        Window(const std::string& title, float x, float y, float w, float h);
        ~Window();

        Button* AddButton(const std::string& text, float x, float y, float w, float h);
        Checkbox* AddCheckbox(const std::string& label, float x, float y);
        Slider* AddSlider(const std::string& label, float x, float y, float w);
        Label* AddLabel(const std::string& text, float x, float y);
        ProgressBar* AddProgressBar(float x, float y, float w, float h);

        void SetTitle(const std::string& title);
        void SetPosition(float x, float y);
        void SetSize(float w, float h);
        void SetVisible(bool visible);
        bool IsVisible() const { return visible; }

        void SetOnClose(std::function<void()> callback);
        void SetOnFocus(std::function<void()> callback);

        void Render(LPDIRECT3DDEVICE9 device, LPD3DXFONT font);
        void Update(int mouseX, int mouseY, bool leftDown, bool leftClicked);
        void UpdateWidgetPositions();

    private:
        Rect rect;
        std::string title;
        bool visible;
        bool isDragging;
        float dragOffsetX, dragOffsetY;
        bool isFocused;

        std::vector<std::unique_ptr<IWidget>> widgets;
        std::function<void()> onClose;
        std::function<void()> onFocus;

        bool IsTitleBarHit(int x, int y) const;
        bool IsCloseButtonHit(int x, int y) const;
    };

    class Overlay {
    public:
        static Overlay& GetInstance();

        bool Initialize();
        void Shutdown();
        bool IsRunning() const { return running; }

        Window* CreateWindows(const std::string& title, float x, float y, float w, float h);
        void RemoveWindow(Window* window);
        void ClearWindows();

        void Show();
        void Hide();
        void ToggleVisibility();
        bool IsVisible() const { return visible; }

        void Run();
        void Stop();

        void InvalidateWindow();

        void SetTransparent(bool transparent);
        void SetClickThrough(bool clickThrough);
        void SetAlwaysOnTop(bool alwaysOnTop);
        void SetBackgroundColor(Color color);

        void SetOnRender(std::function<void()> callback);
        void SetOnUpdate(std::function<void()> callback);
        void SetOnShutdown(std::function<void()> callback);

    private:
        Overlay() = default;
        ~Overlay() = default;
        Overlay(const Overlay&) = delete;
        Overlay& operator=(const Overlay&) = delete;

        bool initialized = false;
        bool running = false;
        bool visible = true;
        bool transparent = true;
        bool clickThrough = true;
        bool alwaysOnTop = true;
        Color backgroundColor = Color(0, 0, 0, 0);

        HWND hwnd = nullptr;
        HINSTANCE hInstance = nullptr;

        LPDIRECT3D9 d3d = nullptr;
        LPDIRECT3DDEVICE9 device = nullptr;
        LPD3DXFONT font = nullptr;
        D3DPRESENT_PARAMETERS d3dpp = {};

        std::vector<std::unique_ptr<Window>> windows;
        Window* activeWindow = nullptr;

        int mouseX = 0, mouseY = 0;
        bool mouseLeftDown = false;
        bool mouseLeftClicked = false;

        std::function<void()> onRender;
        std::function<void()> onUpdate;
        std::function<void()> onShutdown;

        bool CreateOverlayWindow();
        bool InitDirectX();
        void CleanupDirectX();
        void ProcessMessages();
        void RenderFrame();
        void UpdateFrame();

        static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    };

    void Begin();
    void Shutdown();
    Overlay& GetOverlay();

    void DrawFilledRect(LPDIRECT3DDEVICE9 device, float x, float y, float w, float h, Color color);
    void DrawRect(LPDIRECT3DDEVICE9 device, float x, float y, float w, float h, Color color);
    void DrawText(LPD3DXFONT font, float x, float y, const std::string& text, Color color);

}