#include"Board.h"

#include<algorithm>

namespace gol::core {
	Board::Board(
		std::size_t width,
		std::size_t height,
		BoundaryMode boundary
	) : width_(width),
		height_(height),
		boundary_(boundary),
		current_(width* height, 0),
		next_(width* height, 0) {}

	void Board::clear() {
		std::fill(current_.begin(), current_.end(), 0);
		std::fill(next_.begin(), next_.end(), 0);
		generation_ = 0;
	}

	void Board::setCell(
		std::size_t x,
		std::size_t y,
		bool alive
	) {
		if (x >= width_ || y >= height_)
			return;
		current_[index(x, y)] = alive ? 1 : 0;
	}

	void Board::setBoundaryMode(BoundaryMode newBoundaryMode) {
		boundary_ = newBoundaryMode;
	}

	bool Board::isAlive(
		std::size_t x,
		std::size_t y
	) const {
		if (x >= width_ || y >= height_)
			return false;
		return current_[index(x, y)] != 0;
	}

	int Board::countNeighbors(
		std::size_t x,
		std::size_t y
	) const noexcept {
		int count = 0;
		const int boardWidth = static_cast<int>(width_);
		const int boardHeight = static_cast<int>(height_);
		const int targetX = static_cast<int>(x);
		const int targetY = static_cast<int>(y);

		for (int dy = -1; dy <= 1; dy++) {
			for (int dx = -1; dx <= 1; dx++) {
				if (dx == 0 && dy == 0) 
					continue;

				int neighborX = targetX + dx;
				int neighborY = targetY + dy;

				if (boundary_ == BoundaryMode::Toroidal) {
					neighborX = (neighborX % boardWidth + boardWidth) % boardWidth;
					neighborY = (neighborY % boardHeight + boardHeight) % boardHeight;
				}
				else
					if (neighborX < 0
						|| neighborX >= boardWidth
						|| neighborY < 0
						|| neighborY >= boardHeight)
						continue;

				count += current_[index(static_cast<std::size_t>(neighborX), static_cast<std::size_t>(neighborY))];
			}
		}

		return count;
	}

	void Board::step() {
		for (std::size_t y = 0; y < height_; ++y) {
			for (std::size_t x = 0; x < width_; ++x) {
				const std::size_t idx = index(x, y);
				const bool alive = current_[idx] != 0;
				const int neighbors = countNeighbors(x, y);

				if (alive)
					next_[idx] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
				else
					next_[idx] = (neighbors == 3) ? 1 : 0;
			}
		}

		std::swap(current_, next_);
		++generation_;
	}

	std::size_t Board::liveCount() const noexcept {
		std::size_t total = 0;
		for (std::uint8_t cell : current_) {
			total += cell;
		}
		return total;
	}

	void Board::resize(
		std::size_t boardWidth,
		std::size_t boardHeight
	) {
		if (boardWidth <= 0
			|| boardHeight <= 0)
			return;

		std::vector<std::uint8_t> resizedCurrent(boardWidth * boardHeight, 0);
		const std::size_t copyWidth = std::min(width_, boardWidth);
		const std::size_t copyHeight = std::min(height_, boardHeight);

		for (std::size_t y = 0; y < copyHeight; ++y)
			for (std::size_t x = 0; x < copyWidth; x++)
				resizedCurrent[y * boardWidth + x] = current_[y * width_ + x];

		current_ = std::move(resizedCurrent);
		next_.assign(boardWidth * boardHeight, 0);
		width_ = boardWidth;
		height_ = boardHeight;
	}
}