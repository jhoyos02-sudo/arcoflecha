#include "pauseState.h"

#include <exception>

#include <SDL3/SDL.h>

#include "button.h"
#include "fileDialog.h"
#include "game.h"
#include "label.h"
#include "mainMenuState.h"
#include "playState.h"

namespace
{
constexpr float FIRST_BUTTON_Y = 300;
constexpr float BUTTON_GAP = 30;
}

PauseState::PauseState(Game* g, PlayState* currentPlayState)
	: GameState(g), playState(currentPlayState)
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

	addButton(Game::BUTTON_RESUME)->connect([g]() { g->popState(); });
	addButton(Game::BUTTON_SAVE_GAME)->connect([this, g]() {
		FileDialog* dialog = new FileDialog(this);
		dialog->addFilter("Partidas de Arco y Flecha", "*.save");
		addObject(dialog);
		dialog->saveFile([this, g](std::string path) {
			try {
				playState->saveToFile(path);
			}
			catch (const std::exception& error) {
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error al guardar", error.what(), g->getWindow());
			}
		});
	});

	addButton(Game::BUTTON_LOAD_GAME)->connect([this, g]() {
		FileDialog* dialog = new FileDialog(this);
		dialog->addFilter("Partidas de Arco y Flecha", "*.save");
		addObject(dialog);
		dialog->openFile([this, g](std::string path) {
			try {
				PlayState* loaded = PlayState::loadFromFile(g, path);
				g->popState();
				g->replaceState(loaded);
			}
			catch (const std::exception& error) {
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error al cargar", error.what(), g->getWindow());
			}
		});
	});
	addButton(Game::BUTTON_MAIN_MENU)->connect([g]() {
		g->popState();
		g->replaceState(new MainMenuState(g));
	});
}

void
PauseState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE && !event.key.repeat)
		getGame()->popState();
	else
		GameState::handleEvent(event);
}
