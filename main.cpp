#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>

using namespace geode::prelude;

// Prototype HUD. This source must be compiled and runtime-tested against the
// exact Android Geode SDK before it is considered installable.
class $modify(FakeHeartRateLayer, PlayLayer) {
    struct Fields {
        CCNode* panel = nullptr;
        CCLabelBMFont* bpm = nullptr;
        float elapsed = 0.f;
        float shown = 70.f;
    };

    bool init(GJGameLevel* level, bool replay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, replay, dontCreateObjects)) return false;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        panel->setID("fake-heart-rate");
        panel->setContentSize({ 170.f, 54.f });
        panel->setAnchorPoint({ 0.f, 1.f });
        panel->setPosition({ 18.f, size.height - 18.f });
        this->addChild(panel, 10000);
        m_fields->panel = panel;

        auto bg = CCLayerColor::create({ 0, 0, 0, 155 }, 166.f, 50.f);
        bg->setPosition({ 0.f, 0.f });
        panel->addChild(bg);

        auto heart = CCLabelBMFont::create("♥", "bigFont.fnt");
        heart->setColor({ 255, 25, 35 });
        heart->setScale(0.85f);
        heart->setPosition({ 36.f, 26.f });
        panel->addChild(heart);

        auto label = CCLabelBMFont::create("70", "bigFont.fnt");
        label->setColor({ 255, 230, 0 });
        label->setScale(0.9f);
        label->setPosition({ 105.f, 26.f });
        panel->addChild(label);
        m_fields->bpm = label;

        // TODO before release: implement touch dragging + saved X/Y settings.
        // TODO before release: replace progress placeholder with verified GD
        // progress API and add configurable min/max BPM settings.
        this->schedule(schedule_selector(FakeHeartRateLayer::updateRate), 0.2f);
        return true;
    }

    void updateRate(float dt) {
        m_fields->elapsed += dt;
        // Placeholder progress until the target SDK's supported progress
        // accessor is verified; this currently animates but does not track %.
        float progress = 0.f;
        float target = 70.f + 110.f * progress
            + 3.f * std::sin(m_fields->elapsed * 2.3f);
        m_fields->shown += (target - m_fields->shown) * 0.2f;
        if (m_fields->bpm) {
            auto value = fmt::format("{:.0f}", m_fields->shown);
            m_fields->bpm->setString(value.c_str());
        }
    }

    void onExit() {
        this->unschedule(schedule_selector(FakeHeartRateLayer::updateRate));
        PlayLayer::onExit();
    }
};
