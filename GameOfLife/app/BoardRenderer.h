#pragma once

#include"../core/Board.h"

#include<SFML/Graphics.hpp>

#include<cstddef>

namespace gol::app {
	class BoardRenderer {
	public:
		explicit BoardRenderer(float cellSize);
		
		void draw(
			sf::RenderWindow& window,
			const gol::core::Board& board,
			bool paused,
			float yOffset = 0.0f
		);
		void resizeCells(
			float windowWidth,
			float windowHeight,
			std::size_t n_cols,
			std::size_t n_rows
		) noexcept;

	private:
		float cellSize_;
		sf::RectangleShape cellShape_;
	};
}