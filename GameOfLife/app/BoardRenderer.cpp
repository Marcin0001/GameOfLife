#include "BoardRenderer.h"

namespace gol::app {
	BoardRenderer::BoardRenderer(float cellSize)
		: cellSize_(cellSize),
		cellShape_({ cellSize - 1.0f,cellSize - 1.0f }) {
		cellShape_.setFillColor(sf::Color(120, 220, 140));
	}

	void BoardRenderer::draw(
		sf::RenderWindow& window,
		const gol::core::Board& board,
		bool paused,
		float yOffset
	) {
		window.clear(paused ? sf::Color(28, 24, 34) : sf::Color(20, 22, 26));

		for (std::size_t y = 0; y < board.height(); ++y) {
			for (std::size_t x = 0; x < board.width(); ++x) {
				if (board.isAlive(x, y)) {
					cellShape_.setPosition({
						static_cast<float>(x) * cellSize_,
						yOffset + static_cast<float>(y) * cellSize_
					});
					window.draw(cellShape_);
				}
			}
		}
	}

	void BoardRenderer::resizeCells(
		float windowWidth,
		float windowHeight,
		std::size_t n_cols,
		std::size_t n_rows
	) noexcept {
		if (n_cols <= 0
			|| n_rows <= 0
			|| windowWidth <= 0
			|| windowHeight <= 0)
			return;

		const float cellWidth = windowWidth / static_cast<float>(n_cols);
		const float cellHeight = windowHeight / static_cast<float>(n_rows);
		cellSize_ = std::max(1.0f, std::min(cellWidth, cellHeight));

		const float shapeSize = std::max(1.0f, cellSize_ - 1.0f);
		cellShape_.setSize({ shapeSize, shapeSize });
	}
}