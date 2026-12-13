#pragma once

#include "../core/Board.h"

#include<SFML/Graphics.hpp>

#include<cstddef>
#include<string>
#include<utility>
#include<vector>

namespace gol::app {
	enum class PresetKind {
		None,
		Glider,
		Blinker,
		Beacon
	};

	enum class ExpandableMenu {
		None,
		Presets,
		BoardSettings
	};

	struct PanelActionResult {
		bool togglePause = false;
		bool resetBoard = false;
		bool consumedClick = false;

		bool changeBoundary = false;
		gol::core::BoundaryMode newBoundaryMode = gol::core::BoundaryMode::Toroidal;

		bool changeStepInterval = false;
		float newStepInterval = 0.15f;
	};

	class ControlPanel {
	public:
		ControlPanel(
			float topBarHeight,
			float expandedMenuWidth,
			float windowheight
		);

		PanelActionResult handleClick(
			float x,
			float y,
			bool paused,
			gol::core::BoundaryMode currentBoundary,
			float currentStepInterval
		);

		bool tryPlacePreset(
			gol::core::Board& board,
			std::size_t cellX,
			std::size_t cellY
		) const;
		void clearActivePreset();
		void clearOpenMenu();

		void draw(
			sf::RenderWindow& window,
			bool paused,
			gol::core::BoundaryMode currentBoundary,
			float currentStepInterval
		);

		[[nodiscard]] float topBarHeight() const noexcept { return topBarHeight_; }
		[[nodiscard]] float hasActivePreset() const noexcept { return activePreset_ != PresetKind::None; }

	private:
		struct Button {
			sf::FloatRect rect;
			std::string label;
		};

		static bool contains(
			const sf::FloatRect& rect,
			float x,
			float y
		) noexcept;
		static std::vector<std::pair<std::size_t, std::size_t>> presetOffsets(PresetKind preset);

		void drawButton(
			sf::RenderWindow& window,
			const Button& btn,
			sf::Color fill
		) const;
		void drawExpandableMenu(
			sf::RenderWindow& window,
			gol::core::BoundaryMode currentBoundary,
			float currentStepInterval
		);

		sf::Font font_;
		bool fontLoaded_ = false;

		float topBarHeight_;
		float expandedMenuWidth_;
		float expandedMenuHeight_;
		float windowHeight_;

		ExpandableMenu openMenu_ = ExpandableMenu::None;
		PresetKind activePreset_ = PresetKind::None;

		// Main buttons

		Button pauseBtn_;
		Button resetBtn_;
		Button presetsMenuBtn_;
		Button settingsMenuBtn_;

		// Presets menu buttons

		Button gliderBtn_;
		Button blinkerBtn_;
		Button beaconBtn_;
		Button clearPresetBtn_;

		// Settings menu buttons

		Button toroidalBtn_;
		Button closedBtn_;
		Button speedSlowBtn_;
		Button speedNormalBtn_;
		Button speedFastBtn_;
	};
}