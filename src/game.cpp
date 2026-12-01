#include "game.h"

void
Game::render() const
{
	SDL_SetRenderDrawColor(renderer,
		static_cast<Uint8>(bgColor.rojo),
		static_cast<Uint8>(bgColor.verde),
		static_cast<Uint8>(bgColor.azul),
		SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	for (int i = 0; i < globos.size(); i++)
		globos[i]->render();

	for (int i = 0; i < flechas.size(); i++)
		flechas[i]->render();

	for (int i = 0; i < mariposas.size(); i++)
		mariposas[i]->render();

	arco->render();

	int cifra, num, i = 0;
	num = marcador.puntos;
	while (num != 0) {
		cifra = num % 10;
		num /= 10;
		marcador.text->renderFrame(Rectangle(marcador.rect.getTopLeftCorner() + Point2D<>(WINDOW_WIDTH - 300 - (marcador.text->getFrameWidth() * i), 0),
			marcador.text->getFrameWidth(),
			marcador.text->getFrameHeight()).to_sdl(), 0, cifra);
		i++;
	}
	for (int j = 0; j < arco->getNumFlechas(); j++) {
		SDL_Point centroFlecha;
		centroFlecha.x = texturaFlecha->getFrameWidth() / 2;
		centroFlecha.y = texturaFlecha->getFrameWidth() / 2;
		texturaFlecha->render(Rectangle(Point2D<>(100 + j * texturaFlecha->getFrameHeight(), texturaFlecha->getFrameHeight() + 50),
			texturaFlecha->getFrameWidth(), texturaFlecha->getFrameHeight()).to_sdl(), 90.0);
	}

	SDL_RenderPresent(renderer);
}
