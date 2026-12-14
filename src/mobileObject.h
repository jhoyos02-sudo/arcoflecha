#ifndef MOBILE_OBJECT_H
#define MOBILE_OBJECT_H

#include "sceneObject.h"
#include "vector2D.h"

/// Objeto de la escena con velocidad (en píxeles por milisegundo)
class mobileObject : public SceneObject
{
protected:
	Vector2D<float> velocidad;

public:
	mobileObject(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, Texture* text)
		: SceneObject(state, h, text), velocidad(vel) {}

	bool update(float delta) override;
};

#endif // MOBILE_OBJECT_H
