#pragma once

#include<cstdint>
#include<vector>

namespace gol::core {
	enum class BoundaryMode {
		Closed,
		Toroidal
	};

	class Board {
	public:
		Board(
			std::size_t width,
			std::size_t height,
			BoundaryMode boundary = BoundaryMode::Toroidal
		);

		void clear();
		void setCell(
			std::size_t x,
			std::size_t y,
			bool alive
		);
		bool isAlive(
			std::size_t x,
			std::size_t y
		) const;
		void step();
		void setBoundaryMode(BoundaryMode newBoundaryMode);
		void resize(
			std::size_t boardWidth,
			std::size_t boardHeight
		);

		[[nodiscard]] std::size_t width() const noexcept { return width_; }
		[[nodiscard]] std::size_t height() const noexcept { return height_; }
		[[nodiscard]] std::size_t generation() const noexcept { return generation_; }
		[[nodiscard]] std::size_t liveCount() const noexcept;

	private:
		std::size_t width_;
		std::size_t height_;
		BoundaryMode boundary_;
		std::size_t generation_ = 0;
		std::vector<std::uint8_t> current_;
		std::vector<std::uint8_t> next_;

		std::size_t index(
			std::size_t x,
			std::size_t y
		) const noexcept {
			return y * width_ + x;
		}

		int countNeighbors(
			std::size_t x,
			std::size_t y
		) const noexcept;
	};
}