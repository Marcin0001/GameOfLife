#include "GridCoords.h"

namespace gol::app {

	std::optional<CellPos> screenCoordsToCell(
		int pixelX,
		int pixelY,
		float cellSize,
		std::size_t boardWidth,
		std::size_t boardHeight
	) noexcept {
		if (pixelX < 0
			|| pixelY < 0
			|| cellSize <= 0.0f
			)
			return std::nullopt;

		const std::size_t boardX = static_cast<std::size_t>(static_cast<float>(pixelX) / cellSize);
		const std::size_t boardY = static_cast<std::size_t>(static_cast<float>(pixelY) / cellSize);
		if (boardX >= boardWidth || boardY >= boardHeight)
			return std::nullopt;
		return CellPos{boardX, boardY};
	}

	void refreshView(
		sf::RenderWindow& window,
		sf::View& view,
		float windowWidth,
		float windowHeight,
		float cellScale
	) {
		if (windowWidth <= 0
			|| windowHeight <= 0
			|| cellScale <= 0)
			return;
		
		view.setSize({ windowWidth, windowHeight });
		view.setCenter({ windowWidth * 0.5f, windowHeight * 0.5f });
		window.setView(view);
	}
}