#ifndef GAME
#define GAME

#include <array>

#include "gameStateMachine.h"
#include <SDL3_image/SDL_image.h>

class Game: public GameStateMachine{
public:
	enum TextureName
	{
		BOW = 0,
		ARROW,
		NUM_ARROWS,
		BALLOON,
		DIGITS,
		BUTTERFLY,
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

private:
	std::array<Texture*, NUM_TEXTURES> textures;
	SDL_Window* window;
	SDL_Renderer* renderer;

	void render() const override;

	struct BgColor {
		int rojo;
		int verde;
		int azul;
	};

	Texture* texturaFlecha;
	

public:
	BgColor bgColor;

	Game();
	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	// Ejecuta el bucle principal del juego
	void run();
};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}


#endif // GAME
