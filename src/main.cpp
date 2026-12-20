#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <imgui-cocos.hpp>
#include <chrono>

using namespace geode::prelude;

namespace {
    bool g_menuVisible = false;
    bool g_imguiReady = false;
    int g_tab = 0;
    int g_clicks = 0;
    int g_cps = 0;
    auto g_cpsWindow = std::chrono::steady_clock::now();

    bool savedBool(char const* key, bool fallback = false) {
        return Mod::get()->getSavedValue<bool>(key, fallback);
    }
    void saveBool(char const* key, bool value) {
        Mod::get()->setSavedValue(key, value);
    }

    void applyTheme() {
        auto& style = ImGui::GetStyle();
        style.WindowRounding = 12.f;
        style.ChildRounding = 9.f;
        style.FrameRounding = 7.f;
        style.PopupRounding = 8.f;
        style.ScrollbarRounding = 8.f;
        style.GrabRounding = 7.f;
        style.WindowBorderSize = 1.f;
        style.FrameBorderSize = 0.f;
        style.WindowPadding = ImVec2(16.f, 14.f);
        style.FramePadding = ImVec2(10.f, 8.f);
        style.ItemSpacing = ImVec2(9.f, 8.f);
        auto* c = style.Colors;
        c[ImGuiCol_WindowBg] = ImVec4(0.055f, 0.055f, 0.065f, 0.97f);
        c[ImGuiCol_ChildBg] = ImVec4(0.085f, 0.082f, 0.095f, 0.96f);
        c[ImGuiCol_PopupBg] = ImVec4(0.07f, 0.07f, 0.08f, 0.98f);
        c[ImGuiCol_Border] = ImVec4(0.32f, 0.27f, 0.20f, 0.65f);
        c[ImGuiCol_FrameBg] = ImVec4(0.14f, 0.13f, 0.14f, 1.f);
        c[ImGuiCol_FrameBgHovered] = ImVec4(0.23f, 0.19f, 0.16f, 1.f);
        c[ImGuiCol_FrameBgActive] = ImVec4(0.30f, 0.23f, 0.16f, 1.f);
        c[ImGuiCol_TitleBg] = ImVec4(0.07f, 0.06f, 0.07f, 1.f);
        c[ImGuiCol_TitleBgActive] = ImVec4(0.11f, 0.09f, 0.09f, 1.f);
        c[ImGuiCol_Button] = ImVec4(0.25f, 0.18f, 0.13f, 1.f);
        c[ImGuiCol_ButtonHovered] = ImVec4(0.39f, 0.27f, 0.17f, 1.f);
        c[ImGuiCol_ButtonActive] = ImVec4(0.48f, 0.32f, 0.18f, 1.f);
        c[ImGuiCol_Header] = ImVec4(0.25f, 0.18f, 0.13f, 0.85f);
        c[ImGuiCol_HeaderHovered] = ImVec4(0.39f, 0.27f, 0.17f, 0.9f);
        c[ImGuiCol_HeaderActive] = ImVec4(0.48f, 0.32f, 0.18f, 1.f);
        c[ImGuiCol_CheckMark] = ImVec4(0.95f, 0.68f, 0.35f, 1.f);
        c[ImGuiCol_SliderGrab] = ImVec4(0.88f, 0.58f, 0.29f, 1.f);
        c[ImGuiCol_SliderGrabActive] = ImVec4(1.f, 0.72f, 0.40f, 1.f);
        c[ImGuiCol_Tab] = ImVec4(0.14f, 0.12f, 0.12f, 1.f);
        c[ImGuiCol_TabHovered] = ImVec4(0.34f, 0.23f, 0.16f, 1.f);
        c[ImGuiCol_TabActive] = ImVec4(0.26f, 0.18f, 0.13f, 1.f);
    }

    void drawToggle(char const* label, char const* key, bool defaultValue = false) {
        bool value = savedBool(key, defaultValue);
        if (ImGui::Checkbox(label, &value)) saveBool(key, value);
    }

    void drawPanel() {
        if (!g_menuVisible) return;

        auto* viewport = ImGui::GetMainViewport();
        const ImVec2 display = viewport->WorkSize;
        const float width = display.x * 0.88f;
        const float height = display.y * 0.84f;
        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + (display.x-width)*0.5f,
                                      viewport->WorkPos.y + (display.y-height)*0.5f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0.985f);
        ImGui::Begin("##fin_gui_root", &g_menuVisible,
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

        const ImVec2 p = ImGui::GetWindowPos();
        const float w = ImGui::GetWindowWidth();
        ImDrawList* draw = ImGui::GetWindowDrawList();
        draw->AddRectFilledMultiColor(
            p, ImVec2(p.x+w, p.y+5.f),
            IM_COL32(115,45,190,255), IM_COL32(220,125,55,255),
            IM_COL32(220,125,55,255), IM_COL32(115,45,190,255));

        ImGui::SetCursorPos(ImVec2(20.f, 17.f));
        ImGui::TextColored(ImVec4(0.95f,0.70f,0.39f,1.f), "F");
        ImGui::SameLine();
        ImGui::Text("FIN-GUI");
        ImGui::SameLine();
        ImGui::TextDisabled("  /  GEOMETRY DASH 2.2091  /  iOS");
        ImGui::SameLine(ImGui::GetWindowWidth()-54.f);
        if (ImGui::Button("X", ImVec2(30.f, 28.f))) g_menuVisible = false;
        ImGui::SetCursorPosY(58.f);
        ImGui::Separator();

        const char* names[] = {"Overview", "Player", "Input & TPS", "Visuals", "Icons",
                               "Overlays", "Practice", "Quality of Life", "Appearance"};
        const char* descriptions[] = {
            "Your Geometry Dash control center",
            "Player behavior and collision tools",
            "Frame timing and input scheduling",
            "Level and player visual controls",
            "Icon appearance and effects",
            "Live performance and run information",
            "Practice-mode utilities",
            "Convenience and interface options",
            "Personalize the Fin-gui experience"
        };

        const float bodyHeight = ImGui::GetContentRegionAvail().y;
        ImGui::BeginChild("##fin_sidebar", ImVec2(156.f, bodyHeight), true);
        for (int i=0; i<IM_ARRAYSIZE(names); ++i) {
            if (ImGui::Selectable(names[i], g_tab==i, 0, ImVec2(0.f, 38.f))) g_tab=i;
        }
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextDisabled("FIN-GUI");
        ImGui::TextDisabled("iOS  /  arm64");
        ImGui::EndChild();

        ImGui::SameLine();
        ImGui::BeginChild("##fin_content", ImVec2(0.f, bodyHeight), false);
        ImGui::Text("%s", names[g_tab]);
        ImGui::TextDisabled("%s", descriptions[g_tab]);
        ImGui::Separator();
        ImGui::Spacing();

        if (g_tab == 0) {
            ImGui::Text("Welcome back.");
            ImGui::TextWrapped("Fin-gui is being rebuilt around real, tested systems. This build only exposes controls that currently work; unfinished gameplay modules will not be presented as functional cheats.");
            ImGui::Spacing();
            ImGui::BeginChild("##status_card", ImVec2(0.f, 105.f), true);
            ImGui::TextColored(ImVec4(0.95f,0.70f,0.39f,1.f), "CURRENT BUILD");
            ImGui::BulletText("Touch-friendly interface");
            ImGui::BulletText("Saved preferences and accent customization");
            ImGui::BulletText("Live FPS display");
            ImGui::EndChild();
            ImGui::Spacing();
            ImGui::Text("MODULE ROADMAP");
            ImGui::BulletText("Input scheduling / built-in Click Between Frames");
            ImGui::BulletText("Player and practice systems");
            ImGui::BulletText("Visual, icon and run-stat modules");
        } else if (g_tab == 5) {
            ImGui::Text("LIVE OVERLAYS");
            drawToggle("Show FPS counter", "overlay-fps", true);
            ImGui::TextDisabled("FPS reads the active ImGui frame rate. Gameplay CPS and run statistics are not advertised until connected to the game's input and level state.");
        } else if (g_tab == 8) {
            ImGui::Text("ACCENT PRESET");
            static int palette = 0;
            const char* palettes[] = {"Gothic gold", "Violet", "Crimson", "Emerald", "Ice", "Monochrome"};
            if (ImGui::Combo("Color theme", &palette, palettes, IM_ARRAYSIZE(palettes))) {
                Mod::get()->setSavedValue("ui-palette", (int64_t)palette);
            }
            ImVec4 accents[] = {
                {0.95f,0.68f,0.35f,1.f}, {0.68f,0.35f,0.95f,1.f},
                {0.92f,0.24f,0.28f,1.f}, {0.25f,0.82f,0.48f,1.f},
                {0.30f,0.72f,0.95f,1.f}, {0.82f,0.82f,0.82f,1.f}
            };
            auto accent = accents[palette];
            auto& colors = ImGui::GetStyle().Colors;
            colors[ImGuiCol_CheckMark] = accent;
            colors[ImGuiCol_SliderGrab] = accent;
            colors[ImGuiCol_ButtonHovered] = ImVec4(accent.x,accent.y,accent.z,0.55f);
            ImGui::Spacing();
            ImGui::Text("CUSTOM ACCENT");
            static float custom[4] = {0.95f,0.68f,0.35f,1.f};
            if (ImGui::ColorEdit4("Accent color", custom)) {
                auto col=ImVec4(custom[0],custom[1],custom[2],custom[3]);
                colors[ImGuiCol_CheckMark]=col;
                colors[ImGuiCol_SliderGrab]=col;
                colors[ImGuiCol_ButtonHovered]=ImVec4(col.x,col.y,col.z,0.55f);
            }
            ImGui::Spacing();
            drawToggle("Show FPS overlay", "overlay-fps", true);
            drawToggle("Compact spacing", "ui-compact");
        } else {
            ImGui::BeginChild("##module_notice", ImVec2(0.f, 112.f), true);
            ImGui::TextColored(ImVec4(0.95f,0.70f,0.39f,1.f), "MODULE IN DEVELOPMENT");
            ImGui::TextWrapped("This section is reserved for implemented features. Controls will appear here only when their underlying Geometry Dash hooks are in place and tested on iOS.");
            ImGui::EndChild();
            ImGui::TextDisabled("No inactive placeholder switches are shown.");
        }

        ImGui::EndChild();
        ImGui::End();
        if (!g_menuVisible) {
            ImGuiCocos::get().setInputMode(ImGuiCocos::InputMode::Default);
            ImGuiCocos::get().setVisible(false);
        }
    }

    void drawOverlays() {
        auto& io = ImGui::GetIO();
        if (io.MouseClicked[0]) ++g_clicks;
        auto now = std::chrono::steady_clock::now();
        if (now - g_cpsWindow >= std::chrono::seconds(1)) {
            g_cps = g_clicks;
            g_clicks = 0;
            g_cpsWindow = now;
        }

        if (savedBool("overlay-fps", true) || savedBool("overlay-cps", true)) {
            ImGui::SetNextWindowBgAlpha(0.45f);
            ImGui::SetNextWindowPos(ImVec2(12.f, 12.f), ImGuiCond_Always);
            ImGui::Begin("##fin_gui_stats", nullptr,
                ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
                ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings);
            if (savedBool("overlay-fps", true)) ImGui::Text("FPS  %.0f", io.Framerate);
            if (savedBool("overlay-cps", true)) ImGui::Text("CPS  %d", g_cps);
            ImGui::End();
        }
    }

    void openFinGui() {
        g_menuVisible = true;
        ImGuiCocos::get().setInputMode(ImGuiCocos::InputMode::Blocking);
        ImGuiCocos::get().setVisible(true);
    }
}

class $modify(FinGuiMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        auto label = CCLabelBMFont::create("F", "bigFont.fnt");
        label->setScale(0.65f);
        auto item = CCMenuItemSpriteExtra::create(label, this, menu_selector(FinGuiMenuLayer::onFinGui));
        item->setPosition({size.width - 34.f, 34.f});
        menu->addChild(item);
        this->addChild(menu, 1000);
        return true;
    }

    void onFinGui(CCObject*) {
        openFinGui();
    }
};

$on_mod(Loaded) {
    if (g_imguiReady) return;
    ImGuiCocos::get().setup(
        [] {
            auto& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_IsTouchScreen;
            io.ConfigWindowsMoveFromTitleBarOnly = true;
            io.FontGlobalScale = 1.0f;
            applyTheme();
            ImGuiCocos::get().setVisible(false);
            g_imguiReady = true;
        }
    ).draw([] {
        applyTheme();
        drawOverlays();
        drawPanel();
    });
    log::info("Fin-gui ImGui interface initialized.");
}
