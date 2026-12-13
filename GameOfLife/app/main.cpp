#include "GridCoords.h"
#include "../core/Board.h"
#include "BoardRenderer.h"
#include "CellPainter.h"
#include "ControlPanel.h"

#include<SFML/Graphics.hpp>
#include<SFML/Window.hpp>

#include<cstddef>
#include<optional>
#include<cmath>

int main() {
	std::size_t boardWidth = 40;
	std::size_t boardHeight = 40;
	float cellSize = 20.0f;
	constexpr float topBarHeight = 50.0f;
	constexpr float expandableMenuWidth = 250.0f;

	unsigned int windowWidth = static_cast<unsigned int>(boardWidth * cellSize);
	unsigned int windowHeight = static_cast<unsigned int>(topBarHeight + boardHeight * cellSize);

	gol::core::BoundaryMode boundaryMode = gol::core::BoundaryMode::Toroidal;
	float stepInterval = 0.15f;

	gol::core::Board board(boardWidth, boardHeight, gol::core::BoundaryMode::Toroidal);

	sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }), "Game of Life");
	window.setFramerateLimit(60);
	sf::View view = window.getView();

	gol::app::BoardRenderer boardRenderer(cellSize);
	gol::app::CellPainter cellPainter(
		cellSize,
		topBarHeight
	);
	gol::app::ControlPanel controlPanel(
		topBarHeight,
		expandableMenuWidth,
		static_cast<float>(windowHeight)
	);

	sf::Clock stepClock;
	bool paused = false;

	auto handleBoardClick = [&](int pixelX, int pixelY, bool alive) {
		if (static_cast<float>(pixelY) < topBarHeight) {
			return;
		}
		const int adjustedY = pixelY - static_cast<int>(topBarHeight);
		const std::optional<gol::app::CellPos> cell = gol::app::screenCoordsToCell(
			pixelX,
			adjustedY,
			cellSize,
			board.width(),
			board.height()
		);
		if (!cell.has_value()) {
			return;
		}
		if (alive && controlPanel.tryPlacePreset(board, cell->x, cell->y)) {
			return;
		}
		cellPainter.paintAt(board, pixelX, pixelY, alive);
	};

	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
			else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
				if (key->code == sf::Keyboard::Key::Space) {
					paused = !paused;
					if (!paused) {
						stepClock.restart();
					}
				}
			}
			else if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
				const float mouseX = static_cast<float>(mouseBtn->position.x);
				const float mouseY = static_cast<float>(mouseBtn->position.y);

				if (mouseBtn->button == sf::Mouse::Button::Left) {
					const gol::app::PanelActionResult action = controlPanel.handleClick(
						mouseX,
						mouseY,
						paused,
						boundaryMode,
						stepInterval
					);
					
					if (action.togglePause) {
						paused = !paused;
						if (!paused) {
							stepClock.restart();
						}
					}
					if (action.resetBoard) {
						board.clear();
						cellPainter.beginStroke();
						stepClock.restart();
					}
					if (action.changeBoundary) {
						boundaryMode = action.newBoundaryMode;
						board.setBoundaryMode(action.newBoundaryMode);
					}
					if (action.changeStepInterval) {
						stepInterval = action.newStepInterval;
						stepClock.restart();
					}
					if (action.consumedClick) {
						continue;
					}

					cellPainter.beginStroke();
					handleBoardClick(
						mouseBtn->position.x,
						mouseBtn->position.y,
						true
					);
				}
				else if (mouseBtn->button == sf::Mouse::Button::Right) {
					controlPanel.clearActivePreset();
					cellPainter.beginStroke();
					handleBoardClick(
						mouseBtn->position.x,
						mouseBtn->position.y,
						false
					);
				}
			}
			else if (const auto* mouseBtnRelease = event->getIf<sf::Event::MouseButtonReleased>()) {
				if (mouseBtnRelease->button == sf::Mouse::Button::Left
					|| mouseBtnRelease->button == sf::Mouse::Button::Right) {
					cellPainter.endStroke();
				}
			}
			else if (const auto* mouseMove = event->getIf<sf::Event::MouseMoved>()) {
				if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
					cellPainter.paintAt(
						board,
						mouseMove->position.x,
						mouseMove->position.y,
						true
					);
				else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
					cellPainter.paintAt(
						board,
						mouseMove->position.x,
						mouseMove->position.y,
						false
					);
			}
			else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
				const float newWindowWidth = static_cast<float>(resized->size.x);
				const float newWindowHeight = static_cast<float>(resized->size.y);
				if (windowWidth <= 1.0f
					|| windowHeight <= topBarHeight)
					continue;

				windowWidth = resized->size.x;
				windowHeight = resized->size.y;

				view.setSize({ newWindowWidth, newWindowHeight });
				view.setCenter({ newWindowWidth * 0.5f,newWindowHeight * 0.5f });
				window.setView(view);

				boardWidth = static_cast<std::size_t>(windowWidth / cellSize);
				boardHeight = static_cast<std::size_t>((windowHeight - topBarHeight) / cellSize);
				board.resize(boardWidth, boardHeight);
				boardRenderer.resizeCells(
					windowWidth,
					windowHeight - topBarHeight,
					boardWidth,
					boardHeight
				);
			}
		}

		if (!paused && stepClock.getElapsedTime().asSeconds() >= stepInterval) {
			board.step();
			stepClock.restart();
		}

		boardRenderer.draw(window, board, paused, topBarHeight);
		controlPanel.draw(window, paused, boundaryMode, stepInterval);
		window.display();
	}

	return 0;
}