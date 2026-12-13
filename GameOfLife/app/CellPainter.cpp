#include "CellPainter.h"
#include "GridCoords.h"

namespace gol::app {
	CellPainter::CellPainter(
		float cellSize,
		float yOffset
	) : cellSize_(cellSize),
		yOffset_(yOffset) {}

	void CellPainter::beginStroke() {
		lastCell_ = std::nullopt;
	}

	void CellPainter::endStroke() {
		lastCell_ = std::nullopt;
	}

	void CellPainter::paintAt(
		gol::core::Board& board,
		int pixelX,
		int pixelY,
		bool alive
	) {
		if (static_cast<float>(pixelY) < yOffset_) {
			return;
		}

		const int adjustedY = pixelY - static_cast<int>(yOffset_);
		const std::optional<gol::app::CellPos> cell = gol::app::screenCoordsToCell(
			pixelX,
			adjustedY,
			cellSize_,
			board.width(),
			board.height()
		);
		if (!cell.has_value())
			return;
		if (lastCell_.has_value()
			&& lastCell_->x == cell->x
			&& lastCell_->y == cell->y) {
			return;
		}
		lastCell_ = *cell;
		board.setCell(cell->x, cell->y, alive);
	}
}