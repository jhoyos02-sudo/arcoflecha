#ifndef BOW_H
#define BOW_H

#include <SDL3/SDL.h>

#include "eventHandler.h"
#include "sceneObject.h"
#include "vector2D.h"
class Bow : public SceneObject, public EventHandler
{
	static constexpr float SPEED = 1.0f; // px/ms

	Vector2D<float> direction;
	bool armed;
	int numArrows;

	void keyPressed(SDL_Keycode key);
	void keyReleased(SDL_Keycode key);
	void shoot();

public:
	Bow(PlayState* state, const Rectangle& h, Texture* text, int arrows);

	void handleEvent(const SDL_Event& event) override;
	void render() const override;
	bool update(float delta) override;
	void stop();

	int getNumArrows() const { return numArrows; }
	void setNumArrows(int amount) { numArrows = amount; }
	void addArrows(int amount) { numArrows += amount; }
};

#endif // BOW_H
