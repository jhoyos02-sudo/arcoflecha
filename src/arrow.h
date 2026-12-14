#ifndef ARROW_H
#define ARROW_H

#include "mobileObject.h"

class Arrow : public mobileObject
{
	// Fracción de la flecha (desde la punta) que colisiona
	static constexpr float TIP_FRACTION = 0.2f;

	Rectangle getTip() const;

public:
	Arrow(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, Texture* text);

	bool update(float delta) override;
};

#endif // ARROW_H
