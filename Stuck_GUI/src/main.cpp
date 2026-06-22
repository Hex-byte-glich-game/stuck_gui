#include "stuck_gui.hpp"

int main() {
    auto& overlay = stuck_gui::GetOverlay();
    auto* win = overlay.CreateWindows("My App", 100, 100, 400, 280);

    auto* btn = win->AddButton("Click Me", 50, 50, 100, 35);
    btn->SetOnClick([]() {
        MessageBox(nullptr, L"Button Clicked!", L"Info", MB_OK);
        });

    auto* chk = win->AddCheckbox("Enable Feature", 50, 105);
    chk->SetOnToggle([](bool checked) {
        MessageBox(nullptr, checked ? L"Enabled" : L"Disabled", L"Toggle", MB_OK);
        });

    auto* slider = win->AddSlider("Volume", 50, 145, 300);
    slider->SetOnChange([](float value) {});

    win->AddLabel("Drag the title bar to move", 50, 195);

    overlay.Run();
    return 0;
}