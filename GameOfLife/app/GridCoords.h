#pragma once

#include<optional>

#include<SFML/Graphics.hpp>

namespace gol::app {
	struct CellPos {
		std::size_t x{};
		std::size_t y{};

		friend constexpr bool operator == (const CellPos& left, const CellPos& right) noexcept {
			return left.x == right.x && left.y == right.y;
		}
	};

	[[nodiscard]] std::optional<CellPos> screenCoordsToCell(
		int pixelX,
		int pixelY,
		float cellSize,
		std::size_t boardWidth,
		std::size_t boardHeight
	) noexcept;

	void refreshView(
		sf::RenderWindow& window,
		sf::View& view,
		float windowWidth,
		float windowHeight,
		float cellScale
	);
}