#ifndef BALLOON_H
#define BALLOON_H

#include "mobileObject.h"

class Balloon : public mobileObject
{
	static constexpr float ANIMATION_PERIOD = 100; // ms entre frames de la explosión
	static constexpr int EXPLOSION_FRAMES = 6;

	int color;
	bool explotado;
	int frame;
	float animationTimer;

public:
	Balloon(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, int c, Texture* text);

	bool hit(const Rectangle& obj) override;
	void render() const override;
	bool update(float delta) override;
};

#endif // BALLOON_H
