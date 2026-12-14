#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "menuState.h"

/// Menú principal: nueva partida, cargar partida y salir
class MainMenuState : public MenuState
{
public:
	explicit MainMenuState(Game* g);
};

#endif // MAIN_MENU_STATE_H
