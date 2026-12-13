#pragma once

#include "../core/Board.h"
#include "GridCoords.h"

#include<optional>

namespace gol::app {
	class CellPainter {
	public:
		CellPainter(
			float cellSize,
			float yOffset = 0.0f
		);

		void beginStroke();
		void endStroke();
		void paintAt(
			gol::core::Board& board,
			int pixelX,
			int pixelY,
			bool alive
		);

	private:
		float cellSize_;
		float yOffset_;
		std::optional<CellPos> lastCell_;
	};
}