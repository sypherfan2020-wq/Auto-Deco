
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

enum class DecorStyle {
    Glow,
    Tech,
    Circles,
    Mechanical
};

class $modify(AutoDecoratorEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor))
            return false;

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);

        auto sprite = ButtonSprite::create("AUTO");
        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AutoDecoratorEditorUI::onAuto)
        );

        auto size = CCDirector::sharedDirector()->getWinSize();
        button->setPosition(ccp(size.width - 55, 65));

        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onAuto(CCObject*) {
        createQuickPopup(
            "AutoDecorator",
            "Choose your decoration style!",
            "Glow",
            "Tech",
            [this](auto, bool tech) {
                chooseMore(tech ? DecorStyle::Tech : DecorStyle::Glow);
            }
        );
    }

    void chooseMore(DecorStyle style) {
        createQuickPopup(
            "AutoDecorator",
            "Choose another style or continue!",
            "Circles",
            "Mechanical",
            [this, style](auto, bool mechanical) {
                chooseDensity(
                    mechanical ? DecorStyle::Mechanical :
                    DecorStyle::Circles
                );
            }
        );
    }

    void chooseDensity(DecorStyle style) {
        createQuickPopup(
            "Decoration Amount",
            "How much decoration?",
            "Low",
            "High",
            [this, style](auto, bool high) {
                generate(style, high ? 3 : 1);
            }
        );
    }

    void generate(DecorStyle style, int density) {
        int spacing = density == 1 ? 260 : 110;
        int limit = density == 1 ? 12 : 30;

        int glow[] = {50, 51, 53, 54};
        int tech[] = {85, 86, 87, 134};
        int circles[] = {50, 51, 52, 60};
        int mechanical[] = {76, 77, 78, 80};

        for (int i = 0; i < limit; i++) {
            int id = 50;

            switch (style) {
                case DecorStyle::Glow:
                    id = glow[i % 4];
                    break;
                case DecorStyle::Tech:
                    id = tech[i % 4];
                    break;
                case DecorStyle::Circles:
                    id = circles[i % 4];
                    break;
                case DecorStyle::Mechanical:
                    id = mechanical[i % 4];
                    break;
            }

            float x = 200 + i * spacing;
            float y = (i % 2 == 0) ? 250 : 120;

            auto object = this->createObject(id, ccp(x, y));

            if (object)
                object->setScale(0.9f);
        }

        FLAlertLayer::create(
            "AutoDecorator",
            "Decoration generation finished! Check your level and save if you like it.",
            "OK"
        )->show();
    }
};
