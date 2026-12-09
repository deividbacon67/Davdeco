#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <cctype>
#include <functional>
#include <vector>

using namespace geode::prelude;

namespace {
    std::string cleanText(std::string const& text) {
        std::string clean;
        for (char c : text) {
            if (c == '`' || c == '\n' || c == '\r' || c == ' ' || c == '\t') continue;
            clean.push_back(c);
        }
        return clean;
    }

    bool isObjectList(std::string const& clean, size_t& count) {
        count = 0;
        if (clean.empty()) return false;
        for (char c : clean) {
            if (c == ';') { count++; continue; }
            bool ok = (c >= '0' && c <= '9') || c == ',' || c == '.' || c == '-';
            if (!ok) return false;
        }
        return count > 0;
    }

    std::string toAscii(std::string s) {
        for (auto& c : s) {
            if (static_cast<unsigned char>(c) >= 128) c = '?';
        }
        return s;
    }

    std::string shorten(std::string s, size_t maxLen = 120) {
        if (s.size() > maxLen) {
            s.resize(maxLen);
            s += "...";
        }
        return s;
    }

    struct ChatMsg {
        bool user;
        std::string text;
    };
}

class DavdecoPopup : public Popup {
protected:
    std::function<std::string(std::string const&)> m_onSend;
    TextInput* m_input = nullptr;
    CCNode* m_chat = nullptr;
    std::vector<ChatMsg> m_messages;

    bool init(std::function<std::string(std::string const&)> onSend) {
        if (!Popup::init(380.f, 260.f)) return false;
        m_onSend = std::move(onSend);

        auto title = CCLabelBMFont::create("Davdeco", "goldFont.fnt");
        title->setScale(0.7f);
        title->setPosition({190.f, 240.f});
        m_mainLayer->addChild(title);

        auto chatBg = CCScale9Sprite::create("square02b_001.png", {0.f, 0.f, 80.f, 80.f});
        chatBg->setContentSize({350.f, 160.f});
        chatBg->setColor(ccc3(15, 20, 40));
        chatBg->setOpacity(170);
        chatBg->setPosition({190.f, 143.f});
        m_mainLayer->addChild(chatBg);

        m_chat = CCNode::create();
        m_chat->setPosition({25.f, 68.f});
        m_mainLayer->addChild(m_chat);

        m_input = TextInput::create(210.f, "Escribe un mensaje...", "chatFont.fnt");
        m_input->setMaxCharCount(0);
        m_input->setPosition({115.f, 38.f});
        m_mainLayer->addChild(m_input);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        auto sprPaste = ButtonSprite::create("Pegar");
        sprPaste->setScale(0.55f);
        auto btnPaste = CCMenuItemSpriteExtra::create(
            sprPaste, this, menu_selector(DavdecoPopup::onPaste)
        );
        btnPaste->setPosition({262.f, 38.f});
        menu->addChild(btnPaste);

        auto sprSend = ButtonSprite::create("Enviar");
        sprSend->setScale(0.55f);
        auto btnSend = CCMenuItemSpriteExtra::create(
            sprSend, this, menu_selector(DavdecoPopup::onSend)
        );
        btnSend->setPosition({330.f, 38.f});
        menu->addChild(btnSend);

        m_messages.push_back({
            false,
            "Hola! Soy Davdeco. Aun no hay IA conectada. Pega una lista de objetos y la coloco. Escribe ayuda."
        });
        this->refresh();

        return true;
    }

    void refresh() {
        m_chat->removeAllChildrenWithCleanup(true);

        float y = 0.f;
        const float maxH = 150.f;

        for (auto it = m_messages.rbegin(); it != m_messages.rend(); ++it) {
            auto label = CCLabelBMFont::create(
                toAscii(it->text).c_str(), "chatFont.fnt", 320.f, kCCTextAlignmentLeft
            );
            label->setScale(0.65f);

            float bw = label->getContentSize().width * 0.65f + 18.f;
            float bh = label->getContentSize().height * 0.65f + 14.f;
            if (y > 0.f && y + bh > maxH) break;

            auto bg = CCScale9Sprite::create("square02b_001.png", {0.f, 0.f, 80.f, 80.f});
            bg->setContentSize({bw, bh});
            bg->setColor(it->user ? ccc3(50, 160, 90) : ccc3(60, 70, 120));

            float cx = it->user ? 330.f - bw / 2.f : bw / 2.f + 5.f;
            bg->setPosition({cx, y + bh / 2.f});
            label->setPosition({cx, y + bh / 2.f});

            m_chat->addChild(bg, 0);
            m_chat->addChild(label, 1);

            y += bh + 6.f;
        }
    }

    void onPaste(CCObject*) {
        m_input->setString(clipboard::read());
    }

    void onSend(CCObject*) {
        std::string text = std::string(m_input->getString());
        if (text.empty()) return;
        m_input->setString("");

        size_t count = 0;
        std::string shown = isObjectList(cleanText(text), count)
            ? fmt::format("Lista de {} objetos", count)
            : shorten(text);
        m_messages.push_back({true, shown});

        std::string reply = m_onSend ? m_onSend(text) : std::string("...");
        m_messages.push_back({false, reply});

        this->refresh();
    }

public:
    static DavdecoPopup* create(std::function<std::string(std::string const&)> onSend) {
        auto ret = new DavdecoPopup();
        if (ret->init(std::move(onSend))) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(DavdecoEditorUI, EditorUI) {
    struct Fields {
        Ref<CCArray> m_lastPasted;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto menu = CCMenu::create();
        menu->setID("davdeco-menu"_spr);
        menu->setPosition({0.f, 0.f});

        auto sprPaste = ButtonSprite::create("Davdeco");
        sprPaste->setScale(0.6f);
        auto btnPaste = CCMenuItemSpriteExtra::create(
            sprPaste, this, menu_selector(DavdecoEditorUI::onDavdeco)
        );
        btnPaste->setPosition({winSize.width * 0.30f, winSize.height - 55.f});

        auto sprClear = ButtonSprite::create("Clear");
        sprClear->setScale(0.6f);
        auto btnClear = CCMenuItemSpriteExtra::create(
            sprClear, this, menu_selector(DavdecoEditorUI::onDavdecoClear)
        );
        btnClear->setPosition({winSize.width * 0.30f + 80.f, winSize.height - 55.f});

        menu->addChild(btnPaste);
        menu->addChild(btnClear);
        this->addChild(menu, 100);

        return true;
    }

    std::string doPaste(std::string const& clean, size_t count) {
        auto maxObjects = static_cast<size_t>(
            Mod::get()->getSettingValue<int64_t>("max-objects")
        );
        if (count > maxObjects) {
            return fmt::format("Son demasiados objetos. El maximo es {}.", maxObjects);
        }

        auto result = this->pasteObjects(clean, false, false);
        if (!result || result->count() == 0) {
            return "No pude pegar ningun objeto.";
        }

        auto copy = CCArray::create();
        copy->addObjectsFromArray(result);
        m_fields->m_lastPasted = copy;

        return fmt::format("Listo! Pegue {} objetos.", result->count());
    }

    std::string doClear(bool& ok) {
        ok = false;

        auto last = m_fields->m_lastPasted.data();
        if (!last || last->count() == 0) {
            return "No hay un pegado reciente para borrar.";
        }

        auto alive = CCArray::create();
        for (auto obj : CCArrayExt<GameObject*>(last)) {
            if (obj->getParent() || m_editorLayer->m_objects->containsObject(obj)) {
                alive->addObject(obj);
            }
        }

        if (alive->count() == 0) {
            m_fields->m_lastPasted = nullptr;
            return "Esos objetos ya no existen.";
        }

        auto n = alive->count();
        this->selectObjects(alive, false);
        this->onDeleteSelected(nullptr);
        m_fields->m_lastPasted = nullptr;

        ok = true;
        return fmt::format("Listo! Borre {} objetos.", n);
    }

    std::string handleMessage(std::string const& raw) {
        std::string clean = cleanText(raw);

        std::string lower = clean;
        std::transform(lower.begin(), lower.end(), lower.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        if (lower == "clear" || lower == "borrar") {
            bool ok = false;
            return this->doClear(ok);
        }

        if (lower == "ayuda" || lower == "help") {
            return "Pega una lista de objetos y pulsa Enviar. Escribe clear para borrar el ultimo pegado.";
        }

        size_t count = 0;
        if (!isObjectList(clean, count)) {
            return "Aun no hay IA conectada. Pega una lista de objetos (ej: 1,1,2,105,3,105;) o escribe ayuda.";
        }

        return this->doPaste(clean, count);
    }

    void onDavdeco(CCObject*) {
        auto popup = DavdecoPopup::create([this](std::string const& text) {
            return this->handleMessage(text);
        });
        if (popup) popup->show();
    }

    void onDavdecoClear(CCObject*) {
        bool ok = false;
        auto msg = this->doClear(ok);
        Notification::create(
            msg, ok ? NotificationIcon::Success : NotificationIcon::Warning
        )->show();
    }
};
