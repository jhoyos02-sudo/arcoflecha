#ifndef MENU_STATE_H
#define MENU_STATE_H

#include "button.h"
#include "game.h"
#include "gameState.h"

/**
 * Base de los estados de menú: fondo a pantalla completa y botones
 * apilados verticalmente y centrados.
 */
class MenuState : public GameState
{
	static constexpr float FIRST_BUTTON_Y = 300;
	static constexpr float BUTTON_GAP = 30;

	float nextButtonY = FIRST_BUTTON_Y;

protected:
	explicit MenuState(Game* g) : GameState(g) {}

	void addBackground(Game::TextureName texture);
	void addImage(Game::TextureName texture, float x, float y);
	// Añade un botón bajo el último y lo registra como oyente de eventos
	Button* addButton(Game::TextureName texture);
};

#endif // MENU_STATE_H
