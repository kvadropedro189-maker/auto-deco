#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

struct DecoStyle {
    std::string name;
    int baseObjID;
    int glowObjID;
    int detailObjID;
    int highlightObjID;
    float glowScale;
    float detailScale;
};

static const std::vector<DecoStyle> STYLES = {
    {"1. Neon Glow",        211, 1888, 1764, 503, 1.35f, 0.70f},
    {"2. Modern Clean",     211, 1888, 1765, 504, 1.10f, 0.85f},
    {"3. Cyber Tech",       211, 1887, 1766, 505, 1.25f, 0.80f},
    {"4. Sunset Synth",     211, 1888, 1767, 503, 1.45f, 0.75f},
    {"5. Hell / Lava",      211, 1886, 1768, 504, 1.50f, 0.85f},
    {"6. Ice Crystal",      211, 1888, 1769, 505, 1.30f, 0.65f},
    {"7. Forest / Nature",  211, 1887, 1770, 503, 1.20f, 0.80f},
    {"8. Factory Metal",    211, 1886, 1771, 504, 1.15f, 0.90f},
    {"9. Cosmic Galaxy",    211, 1888, 1772, 505, 1.60f, 0.60f},
    {"10. Retro 8-Bit",     211, 1887, 1764, 503, 1.05f, 0.95f}
};

class DecoPopup : public geode::Popup<> {
protected:
    EditorUI* m_editorUI = nullptr;

    bool setup() override {
        this->setTitle("Auto Deco: 10 Styles");

        auto winSize = m_mainLayer->getContentSize();
        auto menu = CCMenu::create();
        menu->setPosition({winSize.width / 2.f, winSize.height / 2.f - 10.f});
        m_mainLayer->addChild(menu);

        for (size_t i = 0; i < STYLES.size(); ++i) {
            auto spr = ButtonSprite::create(
                STYLES[i].name.c_str(), 150, true, "goldFont.fnt", "GJ_button_01.png", 26.f, 0.55f
            );
            auto btn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(DecoPopup::onSelectStyle)
            );
            btn->setTag(static_cast<int>(i));

            float col = (i % 2 == 0) ? -90.f : 90.f;
            float row = 65.f - (i / 2) * 34.f;
            btn->setPosition({col, row});
            menu->addChild(btn);
        }
        return true;
    }

    void onSelectStyle(CCObject* sender) {
        int idx = sender->getTag();
        if (idx < 0 || idx >= static_cast<int>(STYLES.size()) || !m_editorUI) return;

        auto selected = m_editorUI->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto Deco", "Select at least 1 block first!", "OK")->show();
            return;
        }

        const auto& style = STYLES[idx];
        auto editorLayer = LevelEditorLayer::get();
        auto newObjects = CCArray::create();

        for (auto* obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();
            float rot = obj->getRotation();

            auto spawnPart = [&](int id, float scale, int zOrder, int zLayer) {
                auto created = editorLayer->createObject(id, pos, true);
                if (created) {
                    created->setScale(scale);
                    created->setRotation(rot);
                    created->m_zOrder = zOrder;
                    created->m_zLayer = static_cast<ZLayer>(zLayer);
                    newObjects->addObject(created);
                }
            };

            spawnPart(style.detailObjID, style.detailScale, 5, 1);
            spawnPart(style.highlightObjID, 0.85f, 8, 1);
            spawnPart(style.glowObjID, style.glowScale, -5, -1);
        }

        m_editorUI->deselectAll();
        m_editorUI->selectObjects(newObjects, true);
        m_editorUI->updateButtons();

        Notification::create("Applied: " + style.name, NotificationIcon::Success)->show();
        this->onClose(nullptr);
    }

public:
    static DecoPopup* create(EditorUI* ui) {
        auto ret = new DecoPopup();
        ret->m_editorUI = ui;
        if (ret->initAnchored(380.f, 250.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto btnSpr = ButtonSprite::create("Deco", 40, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.5f);
        auto btn = CCMenuItemSpriteExtra::create(
            btnSpr, this, menu_selector(MyEditorUI::onOpenDeco)
        );
        btn->setID("auto-deco-btn"_spr);

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenDeco(CCObject*) {
        DecoPopup::create(this)->show();
    }
};
