#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(DavdecoEditorUI, EditorUI) {
    struct Fields {
        Ref<CCArray> m_lastPasted;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto menu = CCMenu::create();
        menu->setID("davdeco-menu"_spr);
        menu->setPosition({60.f, winSize.height - 30.f});
        menu->setLayout(
            RowLayout::create()
                ->setGap(6.f)
                ->setAxisAlignment(AxisAlignment::Start)
        );

        auto sprPaste = ButtonSprite::create("Davdeco");
        sprPaste->setScale(0.7f);
        auto btnPaste = CCMenuItemSpriteExtra::create(
            sprPaste, this, menu_selector(DavdecoEditorUI::onDavdeco)
        );

        auto sprClear = ButtonSprite::create("Clear");
        sprClear->setScale(0.7f);
        auto btnClear = CCMenuItemSpriteExtra::create(
            sprClear, this, menu_selector(DavdecoEditorUI::onDavdecoClear)
        );

        menu->addChild(btnPaste);
        menu->addChild(btnClear);
        menu->updateLayout();
        this->addChild(menu, 100);

        return true;
    }

    void onDavdeco(CCObject*) {
        std::string text = clipboard::read();

        std::string clean;
        for (char c : text) {
            if (c == '`' || c == '\n' || c == '\r' || c == ' ' || c == '\t') continue;
            clean.push_back(c);
        }

        if (clean.empty()) {
            FLAlertLayer::create("Davdeco", "El portapapeles está vacío.", "OK")->show();
            return;
        }

        size_t count = 0;
        for (char c : clean) {
            if (c == ';') { count++; continue; }
            bool ok = (c >= '0' && c <= '9') || c == ',' || c == '.' || c == '-';
            if (!ok) {
                FLAlertLayer::create(
                    "Davdeco",
                    "El texto tiene caracteres no válidos. Pega solo la lista de objetos.",
                    "OK"
                )->show();
                return;
            }
        }

        auto maxObjects = static_cast<size_t>(
            Mod::get()->getSettingValue<int64_t>("max-objects")
        );

        if (count == 0 || count > maxObjects) {
            FLAlertLayer::create(
                "Davdeco",
                fmt::format("Cantidad de objetos no válida (de 1 a {}).", maxObjects),
                "OK"
            )->show();
            return;
        }

        auto result = this->pasteObjects(clean, false, false);
        if (!result || result->count() == 0) {
            FLAlertLayer::create("Davdeco", "No se pudo pegar ningún objeto.", "OK")->show();
            return;
        }

        m_fields->m_lastPasted = result;

        Notification::create(
            fmt::format("Davdeco: {} objetos pegados", result->count()),
            NotificationIcon::Success
        )->show();
    }

    void onDavdecoClear(CCObject*) {
        auto last = m_fields->m_lastPasted.data();
        if (!last || last->count() == 0) {
            Notification::create("Davdeco: nada que borrar", NotificationIcon::Warning)->show();
            return;
        }

        auto alive = CCArray::create();
        for (auto obj : CCArrayExt<GameObject*>(last)) {
            if (m_editorLayer->m_objects->containsObject(obj)) {
                alive->addObject(obj);
            }
        }

        if (alive->count() == 0) {
            m_fields->m_lastPasted = nullptr;
            Notification::create("Davdeco: nada que borrar", NotificationIcon::Warning)->show();
            return;
        }

        auto n = alive->count();
        this->selectObjects(alive, false);
        this->onDeleteSelected(nullptr);
        m_fields->m_lastPasted = nullptr;

        Notification::create(
            fmt::format("Davdeco: {} objetos borrados", n),
            NotificationIcon::Success
        )->show();
    }
};
