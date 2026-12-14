#ifndef BUTTERFLY_H
#define BUTTERFLY_H

#include <random>

#include "mobileObject.h"

class Butterfly : public mobileObject
{
	static constexpr float SPEED_FACTOR = 0.2f;

	std::mt19937_64 random;
	int direccion;
	bool muerto;
	int frame;

	void finGiro();

public:
	Butterfly(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, int dir, Texture* text);

	bool hit(const Rectangle& obj) override;
	void render() const override;
	bool update(float delta) override;
};

#endif // BUTTERFLY_H
