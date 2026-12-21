#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_panelOpen = false;
    int g_activeTab = 0;
    CCNode* g_panel = nullptr;

    bool setting(char const* key, bool fallback = false) {
        return Mod::get()->getSavedValue<bool>(key, fallback);
    }
    void setSetting(char const* key, bool value) {
        Mod::get()->setSavedValue(key, value);
    }

    class FinGuiPanel final : public CCLayer {
    public:
        static FinGuiPanel* create() {
            auto ret = new FinGuiPanel();
            if (ret && ret->init()) { ret->autorelease(); return ret; }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }

        bool init() {
            if (!CCLayer::init()) return false;
            setTouchEnabled(true);
            auto win = CCDirector::sharedDirector()->getWinSize();

            auto shade = CCLayerColor::create({0, 0, 0, 185});
            shade->setContentSize(win);
            shade->setPosition({0, 0});
            addChild(shade, 0);

            auto panel = CCLayerColor::create({18, 17, 25, 250});
            panel->setContentSize({win.width * .88f, win.height * .82f});
            panel->setPosition({(win.width-panel->getContentSize().width)/2,
                                (win.height-panel->getContentSize().height)/2});
            addChild(panel, 1);

            auto size = panel->getContentSize();
            auto top = CCLayerColor::create({105, 58, 155, 255}, size.width, 5.f);
            top->setAnchorPoint({0, 1});
            top->setPosition({0, size.height});
            panel->addChild(top, 2);

            auto title = CCLabelBMFont::create("F  FIN-GUI", "bigFont.fnt");
            title->setAnchorPoint({0, .5f});
            title->setScale(.62f);
            title->setPosition({20.f, size.height-31.f});
            panel->addChild(title, 3);

            auto subtitle = CCLabelBMFont::create("GEOMETRY DASH 2.2091  /  iOS", "goldFont.fnt");
            subtitle->setAnchorPoint({0, .5f});
            subtitle->setScale(.32f);
            subtitle->setPosition({20.f, size.height-58.f});
            panel->addChild(subtitle, 3);

            auto closeLabel = CCLabelBMFont::create("X", "bigFont.fnt");
            closeLabel->setScale(.55f);
            auto close = CCMenuItemSpriteExtra::create(closeLabel, this, menu_selector(FinGuiPanel::onClose));
            auto closeMenu = CCMenu::createWithItem(close);
            closeMenu->setPosition({size.width-25.f, size.height-27.f});
            panel->addChild(closeMenu, 5);

            auto divider = CCLayerColor::create({90, 78, 105, 255}, size.width-28.f, 1.f);
            divider->setPosition({14.f, size.height-76.f});
            panel->addChild(divider, 2);

            const char* tabs[] = {"HOME", "PLAYER", "CBF", "TPS", "VISUALS", "ICONS", "PRACTICE", "OVERLAYS"};
            auto nav = CCMenu::create();
            nav->setPosition({0,0});
            panel->addChild(nav, 4);
            float navY = size.height-112.f;
            for (int i=0;i<8;i++) {
                auto label = CCLabelBMFont::create(tabs[i], "bigFont.fnt");
                label->setScale(.38f);
                auto item = CCMenuItemSpriteExtra::create(label, this, menu_selector(FinGuiPanel::onTab));
                item->setTag(i);
                item->setPosition({62.f + (i%4)*105.f, navY - (i/4)*37.f});
                nav->addChild(item);
            }
            refreshContent(panel);
            return true;
        }

        void onClose(CCObject*) {
            g_panelOpen = false;
            g_panel = nullptr;
            removeFromParentAndCleanup(true);
        }
        void onTab(CCObject* sender) {
            auto item = static_cast<CCNode*>(sender);
            g_activeTab = item->getTag();
            auto parent = getChildren()->objectAtIndex(1);
            auto panel = static_cast<CCNode*>(parent);
            refreshContent(panel);
        }
        void onToggle(CCObject* sender) {
            auto item = static_cast<CCNode*>(sender);
            auto tag = item->getTag();
            if (tag == 2) {
                // The upstream CBF engine reads this Geode setting live.
                Mod::get()->setSettingValue("soft-toggle", !Mod::get()->getSettingValue<bool>("soft-toggle"));
            } else if (tag == 3) {
                Mod::get()->setSettingValue("click-on-steps", !Mod::get()->getSettingValue<bool>("click-on-steps"));
            } else if (tag == 4) {
                Mod::get()->setSettingValue("safe-mode", !Mod::get()->getSettingValue<bool>("safe-mode"));
            } else if (tag == 5) {
                // Physics bypass in the upstream implementation is Windows-only.
                Notification::create("Physics Bypass is not implemented for iOS", NotificationIcon::Warning)->show();
            }
            auto scene = CCDirector::sharedDirector()->getRunningScene();
            if (scene) {
                auto old = scene->getChildByTag(98231);
                if (old) old->removeFromParentAndCleanup(true);
                auto replacement = FinGuiPanel::create();
                if (replacement) { replacement->setTag(98231); scene->addChild(replacement, 9999); g_panel = replacement; }
            }
        }

        void refreshContent(CCNode* panel) {
            auto children = panel->getChildren();
            for (unsigned int i=0;i<children->count();++i) {
                auto node = static_cast<CCNode*>(children->objectAtIndex(i));
                if (node->getTag()==771) node->removeFromParentAndCleanup(true);
            }
            auto win = panel->getContentSize();
            auto content = CCNode::create();
            content->setTag(771);
            panel->addChild(content, 4);
            const char* headings[]={"WELCOME TO FIN-GUI","PLAYER TOOLS","CLICK BETWEEN FRAMES","TPS / PHYSICS","VISUAL TOOLS","ICON CUSTOMIZATION","PRACTICE TOOLS","LIVE OVERLAYS"};
            auto heading=CCLabelBMFont::create(headings[g_activeTab],"bigFont.fnt");
            heading->setAnchorPoint({0,.5f}); heading->setScale(.52f);
            heading->setPosition({22.f,win.height-184.f}); content->addChild(heading);

            const char* descriptions[]={
                "Native Cocos2d touch interface. Select a module above.",
                "Player modules are being connected to gameplay hooks.",
                "CBF input scheduling is not active in this UI-only stage.",
                "TPS controls require a separate physics-step implementation.",
                "Visual modules are being connected to live game objects.",
                "Icon modules are being connected to player settings.",
                "Practice helpers are being connected to PlayLayer.",
                "Overlay settings"
            };
            auto desc=CCLabelBMFont::create(descriptions[g_activeTab],"chatFont.fnt");
            desc->setAnchorPoint({0,1}); desc->setWidth(win.width-48.f); desc->setScale(.42f);
            desc->setPosition({22.f,win.height-211.f}); content->addChild(desc);

            if (g_activeTab==2 || g_activeTab==3 || g_activeTab==7) {
                const char* labels[]={"FPS overlay","CPS overlay","CBF enabled","Click on Steps (vanilla 240 TPS)","CBF Safe Mode","Physics Bypass (iOS unsupported)"};
                const int count = g_activeTab==2 ? 3 : (g_activeTab==3 ? 1 : 2);
                auto menu=CCMenu::create(); menu->setPosition({0,0}); content->addChild(menu);
                for (int i=0;i<count;i++) {
                    int idx = g_activeTab==2 ? i+2 : (g_activeTab==3 ? 5 : i);
                    std::string labelText = labels[idx];
                    if (idx==2) labelText += Mod::get()->getSettingValue<bool>("soft-toggle") ? " [OFF]" : " [ON]";
                    if (idx==3) labelText += Mod::get()->getSettingValue<bool>("click-on-steps") ? " [ON]" : " [OFF]";
                    if (idx==4) labelText += Mod::get()->getSettingValue<bool>("safe-mode") ? " [ON]" : " [OFF]";
                    auto text=CCLabelBMFont::create(labelText.c_str(),"bigFont.fnt"); text->setScale(.38f);
                    auto item=CCMenuItemSpriteExtra::create(text,this,menu_selector(FinGuiPanel::onToggle));
                    item->setTag(idx); item->setPosition({win.width*.43f,win.height-270.f-i*42.f});
                    menu->addChild(item);
                }
                auto note=CCLabelBMFont::create("CBF input scheduling is active on iOS. Physics Bypass is Windows-only in the upstream engine and does not run on iOS.","chatFont.fnt");
                note->setAnchorPoint({0,1}); note->setWidth(win.width-48.f); note->setScale(.34f);
                note->setPosition({22.f,win.height-430.f}); content->addChild(note);
            }
        }
    };
}

class $modify(FinGuiMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto label = CCLabelBMFont::create("F", "bigFont.fnt");
        label->setScale(.65f);
        auto item = CCMenuItemSpriteExtra::create(label, this, menu_selector(FinGuiMenuLayer::onFinGui));
        item->setPosition({size.width - 34.f, 34.f});
        auto menu = CCMenu::createWithItem(item);
        menu->setPosition({0.f,0.f});
        addChild(menu, 1000);
        return true;
    }

    void onFinGui(CCObject*) {
        if (g_panelOpen) return;
        auto scene=CCDirector::sharedDirector()->getRunningScene();
        if (!scene) return;
        auto panel=FinGuiPanel::create();
        if (!panel) return;
        panel->setTag(98231);
        scene->addChild(panel, 9999);
        g_panel=panel;
        g_panelOpen=true;
    }
};
