#include "bow.h"
#include "arrow.h"
#include "vector2D.h"
#include "game.h"

using namespace std;

Bow::Bow(const Rectangle& hit, const Vector2D<float>& vel, Texture* text)
	: SceneObject(hit, text, nullptr), armado(false), disparaFlecha(false), numFlechas(0), direccion(vel) {}

void
Bow::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_EVENT_KEY_DOWN) {
		//Manejo de inputs
		switch (event.key.key) {
		case SDLK_UP:
			direccion = Vector2D<float>(0, -1);
			break;

		case SDLK_DOWN:
			direccion = Vector2D<float>(0, 1);
			break;

		case SDLK_LEFT:
			if (numFlechas > 0) armado = true;
			break;

		case SDLK_RIGHT:
			if (armado) {
				armado = false;
				disparaFlecha = true;
			}
			break;

		default: direccion = Vector2D<float>(0, 0);
		}
	}
	else direccion = Vector2D<float>(0, 0);
}

void
Bow::render() const {
	textura->renderFrame(hitbox.to_sdl(), 0, !armado);
}

bool
Bow::update(float delta){
	float sigPosY = hitbox.moved(direccion * delta).getTopLeftCorner().getY();
	
	// Comprueba que bow no se salga de los limites
	if (sigPosY >= 0 && sigPosY + hitbox.getHeight() <= Game::WINDOW_HEIGHT) {
		hitbox.move(direccion * delta);
	}

	return true;
}

void 
Bow::arrowShot() {
	disparaFlecha = false;
	numFlechas--;
}

Vector2D<float>
Bow::getPos() const {
	return hitbox.getTopLeftCorner();
}
