#include "ControlPanel.h"

namespace gol::app {
	ControlPanel::ControlPanel(
		float topBarHeight,
		float expandedMenuWidth,
		float windowHeight
	) : topBarHeight_(topBarHeight),
		expandedMenuWidth_(expandedMenuWidth),
		windowHeight_(windowHeight),
		pauseBtn_{ { { 10.0f, 10.0f },{ 100.0f, 30.0f } }, "Pause" },
		resetBtn_{ { { 130.0f, 10.0f },{ 100.0f, 30.0f } }, "Reset" },
		presetsMenuBtn_{ { { 250.0f, 10.0f },{ 100.0f, 30.0f } }, "Presets" },
		settingsMenuBtn_{ { { 370.0f, 10.0f },{ 100.0f, 30.0f } }, "Settings" },
		gliderBtn_{ { { 20.0f, topBarHeight + 20.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Glider" },
		blinkerBtn_{ { { 20.0f, topBarHeight + 70.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Blinker" },
		beaconBtn_{ { { 20.0f, topBarHeight + 120.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Beacon" },
		clearPresetBtn_{ { { 20.0f, topBarHeight + 170.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "No preset" },
		toroidalBtn_{ { { 20.0f, topBarHeight + 20.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Bounds: Toroidal" },
		closedBtn_{ { { 20.0f, topBarHeight + 70.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Bounds: Closed" },
		speedSlowBtn_{ { { 20.0f, topBarHeight + 120.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Step interval: Slow" },
		speedNormalBtn_{ { { 20.0f, topBarHeight + 170.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Step interval: Normal" },
		speedFastBtn_{ { { 20.0f, topBarHeight + 220.0f },{ expandedMenuWidth - 40.0f, 30.0f } }, "Step interval: Fast" },
		expandedMenuHeight_(0.0f)
	{
		fontLoaded_ = font_.openFromFile("assets/fonts/arial.ttf");
		if (!fontLoaded_) {
			fontLoaded_ = font_.openFromFile("C:/Windows/Fonts/Arial.ttf");
		}
	}

	bool ControlPanel::contains(
		const sf::FloatRect& rect,
		float x,
		float y
	) noexcept {
		return x >= rect.position.x
			&& x <= rect.position.x + rect.size.x
			&& y >= rect.position.y
			&& y <= rect.position.y + rect.size.y;
	}

	std::vector<std::pair<std::size_t, std::size_t>> ControlPanel::presetOffsets(
		PresetKind preset
	) {
		if (preset == PresetKind::Glider) {
			return { { 1,0 },{ 2,1 },{ 0,2 },{ 1,2 },{ 2,2 } };
		}
		else if (preset == PresetKind::Blinker) {
			return { { -1,0 },{ 0,0 },{ 1,0 } };
		}
		else if (preset == PresetKind::Beacon) {
			return{ { 0,0 },{ 1,0 },{ 0,1 },{ 3,2 },{ 2,3 },{ 3,3 } };
		}
		return {};
	}

	PanelActionResult ControlPanel::handleClick(
		float x,
		float y,
		bool paused,
		gol::core::BoundaryMode currentBoundary,
		float currentStepInterval
	) {
		PanelActionResult result;

		if (contains(pauseBtn_.rect, x, y)) {
			result.togglePause = true;
			result.consumedClick = true;
			return result;
		}
		if (contains(resetBtn_.rect, x, y)) {
			result.resetBoard = true;
			result.consumedClick = true;
			return result;
		}
		if (contains(presetsMenuBtn_.rect, x, y)) {
			openMenu_ = openMenu_ == ExpandableMenu::Presets ? ExpandableMenu::None : ExpandableMenu::Presets;
			result.consumedClick = true;
			return result;
		}
		if (contains(settingsMenuBtn_.rect, x, y)) {
			openMenu_ = openMenu_ == ExpandableMenu::BoardSettings ? ExpandableMenu::None : ExpandableMenu::BoardSettings;
			result.consumedClick = true;
			return result;
		}

		if (openMenu_ == ExpandableMenu::Presets) {
			if (contains(gliderBtn_.rect, x, y)) {
				activePreset_ = PresetKind::Glider;
				result.consumedClick = true;
				return result;
			}
			if (contains(blinkerBtn_.rect, x, y)) {
				activePreset_ = PresetKind::Blinker;
				result.consumedClick = true;
				return result;
			}
			if (contains(beaconBtn_.rect, x, y)) {
				activePreset_ = PresetKind::Beacon;
				result.consumedClick = true;
				return result;
			}
			if (contains(clearPresetBtn_.rect, x, y)) {
				activePreset_ = PresetKind::None;
				result.consumedClick = true;
				return result;
			}
			if (x <= expandedMenuWidth_ && y >= topBarHeight_ && y <= topBarHeight_ + expandedMenuHeight_) {
				result.consumedClick = true;
				return result;
			}
		}
		else if (openMenu_ == ExpandableMenu::BoardSettings) {
			if (contains(toroidalBtn_.rect, x, y)) {
				result.changeBoundary = true;
				result.newBoundaryMode = gol::core::BoundaryMode::Toroidal;
				result.consumedClick = true;
				return result;
			}
			if (contains(closedBtn_.rect, x, y)) {
				result.changeBoundary = true;
				result.newBoundaryMode = gol::core::BoundaryMode::Closed;
				result.consumedClick = true;
				return result;
			}
			if (contains(speedSlowBtn_.rect, x, y)) {
				result.changeStepInterval = true;
				result.newStepInterval = 0.35f;
				result.consumedClick = true;
				return result;
			}
			if (contains(speedNormalBtn_.rect, x, y)) {
				result.changeStepInterval = true;
				result.newStepInterval = 0.15f;
				result.consumedClick = true;
				return result;
			}
			if (contains(speedFastBtn_.rect, x, y)) {
				result.changeStepInterval = true;
				result.newStepInterval = 0.05f;
				result.consumedClick = true;
				return result;
			}
			if (x <= expandedMenuWidth_ && y >= topBarHeight_) {
				result.consumedClick = true;
				return result;
			}
		}
		
		if (y < topBarHeight_) {
			result.consumedClick = true;
		}

		clearOpenMenu();

		return result;
	}

	bool ControlPanel::tryPlacePreset(
		gol::core::Board& board,
		std::size_t cellX,
		std::size_t cellY
	) const {
		if (activePreset_ == PresetKind::None) {
			return false;
		}

		for (const auto& [dx, dy] : presetOffsets(activePreset_)) {
			const std::size_t targetX = cellX + dx;
			const std::size_t targetY = cellY + dy;
			if (targetX < board.width() && targetY < board.height()) {
				board.setCell(targetX, targetY, true);
			}
		}
		return true;
	}

	void ControlPanel::clearActivePreset() {
		activePreset_ = PresetKind::None;
	}

	void ControlPanel::drawButton(
		sf::RenderWindow& window,
		const Button& btn,
		sf::Color fill
	) const {
		sf::RectangleShape shape(btn.rect.size);
		shape.setPosition(btn.rect.position);
		shape.setFillColor(fill);
		shape.setOutlineThickness(1.0f);
		shape.setOutlineColor(sf::Color(95, 104, 120));
		window.draw(shape);

		if (fontLoaded_) {
			sf::Text text(font_, btn.label, 14);
			text.setFillColor(sf::Color::White);
			text.setPosition({
				btn.rect.position.x + 8.0f,
				btn.rect.position.y + 6.0f
			});
			window.draw(text);
		}
	}

	void ControlPanel::drawExpandableMenu(
		sf::RenderWindow& window,
		gol::core::BoundaryMode currentBoundary,
		float currentStepInterval
	) {
		if (openMenu_ == ExpandableMenu::None) {
			expandedMenuHeight_ = 0.0f;
			return;
		}

		if (openMenu_ == ExpandableMenu::Presets)
			expandedMenuHeight_ = 30.0f * 4.0f + 20.0f * 5.0f;
		else if (openMenu_ == ExpandableMenu::BoardSettings)
			expandedMenuHeight_ = 30.0f * 5.0f + 20.0f * 6.0f;

		sf::RectangleShape menuBg({ expandedMenuWidth_, expandedMenuHeight_ });
		menuBg.setPosition({ 0.0f, topBarHeight_ });
		menuBg.setFillColor(sf::Color(29, 33, 41));
		menuBg.setOutlineThickness(1.0f);
		menuBg.setOutlineColor(sf::Color(70, 78, 92));
		window.draw(menuBg);

		if (openMenu_ == ExpandableMenu::Presets) {
			drawButton(
				window,
				gliderBtn_,
				activePreset_ == PresetKind::Glider ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				blinkerBtn_,
				activePreset_ == PresetKind::Blinker ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				beaconBtn_,
				activePreset_ == PresetKind::Beacon ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				clearPresetBtn_,
				activePreset_ == PresetKind::None ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
		}
		else if (openMenu_ == ExpandableMenu::BoardSettings) {
			drawButton(
				window,
				toroidalBtn_,
				currentBoundary == gol::core::BoundaryMode::Toroidal ? sf::Color(65, 110, 145) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				closedBtn_,
				currentBoundary == gol::core::BoundaryMode::Closed ? sf::Color(65, 110, 145) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				speedSlowBtn_,
				currentStepInterval > 0.25f ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				speedNormalBtn_,
				(currentStepInterval >= 0.1f && currentStepInterval <= 0.25f) ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
			drawButton(
				window,
				speedFastBtn_,
				currentStepInterval <=0.1f ? sf::Color(65, 125, 95) : sf::Color(50, 56, 68)
			);
		}
	}

	void ControlPanel::clearOpenMenu() {
		if (openMenu_ != ExpandableMenu::None)
			openMenu_ = ExpandableMenu::None;
	}

	void ControlPanel::draw(
		sf::RenderWindow& window,
		bool paused,
		gol::core::BoundaryMode currentBoundary,
		float currentStepInterval
	) {
		const auto windowSize = window.getSize();
		sf::RectangleShape topBar({ static_cast<float>(windowSize.x), topBarHeight_ });
		window.draw(topBar);

		drawButton(
			window,
			pauseBtn_,
			paused ? sf::Color(180, 120, 40) : sf::Color(55, 62, 75)
		);
		drawButton(
			window,
			resetBtn_,
			sf::Color(55, 62, 75)
		);
		drawButton(
			window,
			presetsMenuBtn_,
			(openMenu_ == ExpandableMenu::Presets || activePreset_ != PresetKind::None) ? sf::Color(65, 120, 95) : sf::Color(55, 62, 75)
		);
		drawButton(
			window,
			settingsMenuBtn_,
			openMenu_ == ExpandableMenu::BoardSettings ? sf::Color(65, 120, 95) : sf::Color(55, 62, 75)
		);

		drawExpandableMenu(
			window,
			currentBoundary,
			currentStepInterval
		);
	}
}