#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(FCPlayLayer, PlayLayer) {
	struct Fields {
		int frame = 0;
		CCLabelBMFont* label = nullptr;
	};

	bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
		if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

		auto mod = Mod::get();
		if (!mod->getSettingValue<bool>("enabled")) return true;

		auto label = CCLabelBMFont::create("Frame: 0", "bigFont.fnt");
		label->setAnchorPoint({0.f, 1.f});
		label->setScale(static_cast<float>(mod->getSettingValue<double>("scale")));
		label->setOpacity(static_cast<GLubyte>(mod->getSettingValue<int64_t>("opacity")));
		label->setPosition({5.f, CCDirector::get()->getWinSize().height - 5.f});
		label->setZOrder(100);
		m_uiLayer->addChild(label);

		m_fields->label = label;
		return true;
	}

	void updateLabel() {
		if (!m_fields->label) return;
		m_fields->label->setString(fmt::format("Frame: {}", m_fields->frame).c_str());
	}

	void postUpdate(float dt) {
		PlayLayer::postUpdate(dt);
		if (m_player1->m_isDead || m_hasCompletedLevel) return;
		m_fields->frame++;
		this->updateLabel();
	}

	void resetLevel() {
		PlayLayer::resetLevel();
		m_fields->frame = 0;
		this->updateLabel();
	}
};
