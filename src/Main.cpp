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
