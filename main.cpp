#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace {
    // Full-screen overlay that temporarily consumes touch input while visible.
    // This prevents taps reaching the menu underneath; it does not alter button
    // objects or game settings.
    class HorrorOverlay : public CCLayerColor {
    public:
        bool init() {
            if (!CCLayerColor::initWithColor({0, 0, 0, 255})) return false;
            setTouchEnabled(true);
            setTouchMode(kCCTouchesOneByOne);
            return true;
        }

        void registerWithTouchDispatcher() override {
            CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(
                this, kCCMenuHandlerPriority - 1, true
            );
        }

        bool ccTouchBegan(CCTouch*, CCEvent*) override { return true; }
        void ccTouchMoved(CCTouch*, CCEvent*) override {}
        void ccTouchEnded(CCTouch*, CCEvent*) override {}

        CREATE_FUNC(HorrorOverlay);
    };

    // Runs once per game process. It is only an in-memory flag; nothing is written
    // to Geometry Dash saves, settings, or files.
    bool s_introPlayed = false;

    void addFlash(CCNode* parent, char const* imageName, float delay, float visibleFor) {
        auto imagePath = (Mod::get()->getResourcesDir() / "images" / imageName).string();
        auto sprite = CCSprite::create(imagePath.c_str());
        if (!sprite) {
            log::warn("Could not load horror image: {}", imageName);
            return;
        }

        auto size = CCDirector::sharedDirector()->getWinSize();
        sprite->setPosition({size.width / 2.f, size.height / 2.f});
        sprite->setScaleX(size.width / sprite->getContentSize().width);
        sprite->setScaleY(size.height / sprite->getContentSize().height);
        sprite->setOpacity(0);
        sprite->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
        parent->addChild(sprite, 2);

        sprite->runAction(CCSequence::create(
            CCDelayTime::create(delay),
            CCFadeIn::create(0.08f),
            CCDelayTime::create(visibleFor),
            CCFadeOut::create(0.12f),
            nullptr
        ));
    }

    void startHorrorIntro(MenuLayer* menu) {
        if (s_introPlayed || !menu) return;
        s_introPlayed = true;

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto overlay = HorrorOverlay::create();
        if (!overlay) return;
        overlay->setContentSize(size);
        overlay->setPosition({0, 0});
        menu->addChild(overlay, 10000);

        // The provided audio is played as a one-shot effect, so the game's
        // background music is not replaced or permanently changed.
        auto audioPath = (Mod::get()->getResourcesDir() / "audio" / "make-them-suffer.mp3").string();
        FMODAudioEngine::sharedEngine()->playEffect(audioPath.c_str(), 1.f, 0.f, 1.f);

        addFlash(overlay, "scare-1.png", 0.55f, 0.34f);
        addFlash(overlay, "scare-2.png", 1.75f, 0.22f);
        addFlash(overlay, "scare-3.png", 2.65f, 0.48f);
        addFlash(overlay, "scare-1.png", 4.25f, 0.16f);
        addFlash(overlay, "scare-2.png", 5.1f, 0.28f);

        // The overlay removes itself automatically. No game files or settings
        // are altered, and the original menu remains underneath it.
        overlay->runAction(CCSequence::create(
            CCDelayTime::create(7.4f),
            CCFadeOut::create(0.45f),
            nullptr
        ));
    }
}

class $modify(NMednautoMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        startHorrorIntro(this);
        return true;
    }
};
