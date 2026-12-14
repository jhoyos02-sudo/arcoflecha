#include "mainMenuState.h"

#include <exception>

#include <SDL3/SDL.h>

#include "button.h"
#include "fileDialog.h"
#include "game.h"
#include "label.h"
#include "playState.h"

namespace
{
constexpr float FIRST_BUTTON_Y = 300;
constexpr float BUTTON_GAP = 30;
}

MainMenuState::MainMenuState(Game* g)
	: GameState(g)
{
	addObject(new Label(this, g->getTexture(Game::MENU_BACKGROUND),
						Rectangle(Point2D<>(0, 0), Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT)));

	float buttonY = FIRST_BUTTON_Y;
	auto addButton = [this, g, &buttonY](Game::TextureName textureName) {
		Texture* texture = g->getTexture(textureName);
		const float width = texture->getFrameWidth();
		const float height = texture->getFrameHeight();
		Button* button = new Button(this, texture,
			Rectangle(Point2D<>((Game::WINDOW_WIDTH - width) / 2, buttonY), width, height));
		buttonY += height + BUTTON_GAP;
		addObject(button);
		addEventListener(button);
		return button;
	};

	addButton(Game::BUTTON_NEW_GAME)->connect([g]() { g->replaceState(new PlayState(g)); });
	addButton(Game::BUTTON_LOAD_GAME)->connect([this, g]() {
		FileDialog* dialog = new FileDialog(this);
		dialog->addFilter("Partidas de Arco y Flecha", "*.save");
		addObject(dialog);
		dialog->openFile([g](std::string path) {
			try {
				g->replaceState(PlayState::loadFromFile(g, path));
			}
			catch (const std::exception& error) {
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error al cargar", error.what(), g->getWindow());
			}
		});
	});
	addButton(Game::BUTTON_EXIT)->connect([g]() { g->quit(); });
}
