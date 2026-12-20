#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <imgui-cocos-with-addons/include.hpp>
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

        auto viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + 20.f, viewport->WorkPos.y + 20.f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x - 40.f, viewport->WorkSize.y - 40.f), ImGuiCond_FirstUseEver);
        ImGui::Begin("FIN-GUI  /  CONTROL CENTER", &g_menuVisible,
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);

        ImGui::TextColored(ImVec4(0.95f, 0.70f, 0.39f, 1.f), "F");
        ImGui::SameLine();
        ImGui::TextDisabled("GEOMETRY DASH 2.209  •  iOS");
        ImGui::Separator();

        const char* tabs[] = {"Dashboard", "Player", "TPS", "Visuals", "Icons", "Overlays", "Settings"};
        for (int i = 0; i < IM_ARRAYSIZE(tabs); ++i) {
            if (i) ImGui::SameLine();
            if (ImGui::Selectable(tabs[i], g_tab == i, 0, ImVec2(0, 34))) g_tab = i;
        }
        ImGui::Separator();

        if (g_tab == 0) {
            ImGui::Text("Welcome to Fin-gui");
            ImGui::TextWrapped("A touch-first control center. Features will be enabled here as each gameplay system is implemented and tested.");
            ImGui::Spacing();
            ImGui::Text("Build status");
            ImGui::BulletText("ImGui interface: active");
            ImGui::BulletText("Persistent preferences: active");
            ImGui::BulletText("FPS / CPS overlay counters: active");
            ImGui::BulletText("Gameplay modules: staged for implementation");
        } else if (g_tab == 1) {
            ImGui::Text("PLAYER TOOLS");
            drawToggle("No Clip", "player-noclip");
            drawToggle("Safe Mode No Clip", "player-noclip-safe");
            drawToggle("Auto Collect Coins", "player-auto-coins");
            drawToggle("Instant Complete", "player-insta-complete");
            drawToggle("Practice Assist", "player-practice-assist");
            ImGui::TextDisabled("Gameplay switches are UI preferences until their hooks are implemented.");
        } else if (g_tab == 2) {
            ImGui::Text("TIMING & TPS");
            drawToggle("TPS Bypass", "tps-bypass");
            drawToggle("Click Between Frames", "click-between-frames");
            drawToggle("Frame-step input queue", "frame-step-queue");
            int tps = (int)Mod::get()->getSavedValue<int64_t>("target-tps", 240);
            if (ImGui::SliderInt("Target TPS", &tps, 60, 1000)) Mod::get()->setSavedValue("target-tps", (int64_t)tps);
            ImGui::TextDisabled("Input scheduling and TPS hooks are not active in this foundation build.");
        } else if (g_tab == 3) {
            ImGui::Text("VISUALS");
            drawToggle("Player trail", "visual-player-trail");
            drawToggle("Hitbox display", "visual-hitboxes");
            drawToggle("Trajectory preview", "visual-trajectory");
            drawToggle("Death effect", "visual-death-effect");
            drawToggle("Hide particles", "visual-hide-particles");
        } else if (g_tab == 4) {
            ImGui::Text("ICON TOOLS");
            drawToggle("Icon glow", "icon-glow");
            drawToggle("Icon trail", "icon-trail");
            drawToggle("Pulse effect", "icon-pulse");
            drawToggle("Rainbow icon", "icon-rainbow");
            drawToggle("Custom icon colors", "icon-custom-colors");
        } else if (g_tab == 5) {
            ImGui::Text("OVERLAYS");
            drawToggle("Show FPS", "overlay-fps", true);
            drawToggle("Show CPS", "overlay-cps", true);
            drawToggle("Show best run", "overlay-best-run");
            drawToggle("Show progress", "overlay-progress");
            drawToggle("Show attempts", "overlay-attempts");
            drawToggle("Show session timer", "overlay-session-time");
            ImGui::TextDisabled("FPS and CPS are live. Other overlay data sources are planned.");
        } else if (g_tab == 6) {
            ImGui::Text("APPEARANCE");
            static int palette = 0;
            const char* palettes[] = {"Gothic gold", "Crimson", "Emerald", "Ice", "Monochrome"};
            if (ImGui::Combo("Accent preset", &palette, palettes, IM_ARRAYSIZE(palettes))) {
                ImVec4 accent[] = {
                    {0.95f,0.68f,0.35f,1.f}, {0.92f,0.24f,0.28f,1.f},
                    {0.25f,0.82f,0.48f,1.f}, {0.30f,0.72f,0.95f,1.f},
                    {0.82f,0.82f,0.82f,1.f}
                };
                auto& colors = ImGui::GetStyle().Colors;
                colors[ImGuiCol_CheckMark] = accent[palette];
                colors[ImGuiCol_SliderGrab] = accent[palette];
                colors[ImGuiCol_HeaderHovered] = ImVec4(accent[palette].x, accent[palette].y, accent[palette].z, 0.45f);
            }
            static float custom[4] = {0.95f, 0.68f, 0.35f, 1.f};
            if (ImGui::ColorEdit4("Custom accent", custom)) {
                auto col = ImVec4(custom[0], custom[1], custom[2], custom[3]);
                ImGui::GetStyle().Colors[ImGuiCol_CheckMark] = col;
                ImGui::GetStyle().Colors[ImGuiCol_SliderGrab] = col;
            }
            drawToggle("Compact layout", "ui-compact");
            drawToggle("Show menu watermark", "ui-watermark", true);
            ImGui::TextDisabled("Gradient accent editor is queued for the next UI pass.");
        }

        ImGui::End();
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
