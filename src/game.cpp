#include "game.h"

#include <string>

#include "fileNotFoundError.h"
#include "mainMenuState.h"
#include "sdlError.h"

using namespace std;

namespace
{
// Especificación de las texturas a cargar y su rejilla de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

// Debe seguir el orden de Game::TextureName
constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{ "bow.png", 1, 2 },
	{ "arrow.png" },
	{ "arrow2.png" },
	TextureSpec{ "balloons.png", 7, 6 },
	TextureSpec{ "digits.png", 1, 10 },
	TextureSpec{ "butterfly.png", 4, 10 },
	TextureSpec{ "rewards.png", 10, 8 },
	{ "menu_background.png" },
	{ "nivel.png" },
	{ "puntuacion.png" },
	{ "nuevaPartida.png" },
	{ "cargarPartida.png" },
	{ "guardarPartida.png" },
	{ "continuar.png" },
	{ "volverAlMenu.png" },
	{ "salir.png" }
};
}

Game::Game()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
		SDLError error;
		SDL_Quit();
		throw error;
	}

	// Permite usar capas translúcidas
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	try {
		loadTextures();
	}
	catch (...) {
		releaseSDL();
		throw;
	}

	pushState(new MainMenuState(this));
}

Game::~Game()
{
	// Los estados se destruyen antes que las texturas y la ventana
	while (!empty())
		popState();

	releaseTextures();
	releaseSDL();
}

void
Game::loadTextures()
{
	textures.fill(nullptr);
	const string root = IMAGE_ROOT;

	try {
		for (size_t i = 0; i < textures.size(); ++i) {
			const TextureSpec& spec = textureList[i];
			textures[i] = new Texture(renderer, (root + spec.name).c_str(), spec.nrows, spec.ncols);
		}
	}
	catch (const string& message) {
		releaseTextures();
		throw FileNotFoundError(message);
	}
}

void
Game::releaseTextures()
{
	for (Texture*& texture : textures) {
		delete texture;
		texture = nullptr;
	}
}

void
Game::releaseSDL()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	renderer = nullptr;
	window = nullptr;
	SDL_Quit();
}

void
Game::fillBackground(SDL_Color color) const
{
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);
}

void
Game::render() const
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	GameStateMachine::render();

	SDL_RenderPresent(renderer);
}

void
Game::update()
{
	GameStateMachine::update(FRAME_PERIOD);
}

void
Game::handleEvents()
{
	SDL_Event event;

	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;
		else
			GameStateMachine::handleEvent(event);
	}
}

void
Game::run()
{
	while (!exit && !empty()) {
		const Uint64 start = SDL_GetTicks();

		handleEvents();
		update();
		render();

		const Uint64 elapsed = SDL_GetTicks() - start;
		if (elapsed < FRAME_PERIOD)
			SDL_Delay(Uint32(FRAME_PERIOD - elapsed));
	}
}
