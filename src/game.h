#ifndef GAME_H
#define GAME_H

#include <array>

#include <SDL3/SDL.h>

#include "gameStateMachine.h"
#include "texture.h"

/**
 * Aplicación SDL: ventana, renderizador, texturas y bucle principal.
 * Los estados del juego se manejan a través de la pila heredada
 * (de forma privada) de GameStateMachine.
 */
class Game : private GameStateMachine
{
public:
	enum TextureName
	{
		BOW = 0,
		ARROW,
		NUM_ARROWS,
		BALLOON,
		DIGITS,
		BUTTERFLY,
		REWARDS,
		MENU_BACKGROUND,
		LEVEL_LABEL,
		SCORE_LABEL,
		BUTTON_NEW_GAME,
		BUTTON_LOAD_GAME,
		BUTTON_SAVE_GAME,
		BUTTON_RESUME,
		BUTTON_MAIN_MENU,
		BUTTON_EXIT,
		NUM_TEXTURES
	};

	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 1200;
	static constexpr int WINDOW_HEIGHT = 900;

	static constexpr float ESCALA_ARCOFLECHA = 0.3f;
	static constexpr float ARCOFLECHA_OFFSET = 5; // Offset para centrar la flecha en el arco
	static constexpr float ESCALA_GLOBOS = 0.4f;
	static constexpr float ESCALA_MARIPOSA = 0.7f;

	static constexpr const char* WINDOW_TITLE = "Bow & Arrow 3.0";
	static constexpr const char* IMAGE_ROOT = "../assets/images/";
	static constexpr const char* LEVEL_ROOT = "../assets/levels/";

private:
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	std::array<Texture*, NUM_TEXTURES> textures;
	bool exit = false;

	void loadTextures();
	void releaseTextures();
	void releaseSDL();

	void handleEvents();
	void update();
	void render() const override;

public:
	Game();
	~Game();

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	// Manejo de la pila de estados
	using GameStateMachine::pushState;
	using GameStateMachine::replaceState;
	using GameStateMachine::popState;

	Texture* getTexture(TextureName name) const;
	SDL_Window* getWindow() const;

	// Rellena toda la pantalla con un color (para los fondos de los estados)
	void fillBackground(SDL_Color color) const;

	// Pide terminar la aplicación
	void quit();
	// Bucle principal
	void run();
};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}

inline SDL_Window*
Game::getWindow() const
{
	return window;
}

inline void
Game::quit()
{
	exit = true;
}

#endif // GAME_H
