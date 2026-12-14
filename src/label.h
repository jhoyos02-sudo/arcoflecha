#ifndef LABEL_H
#define LABEL_H

#include "gameObject.h"
#include "rectangle.h"
#include "texture.h"

/**
 * Imagen estática (rótulo, fondo...) en una zona de la ventana.
 */
class Label : public GameObject
{
	Texture* texture;
	Rectangle area;

protected:
	Texture* getTexture() const { return texture; }
	const Rectangle& getArea() const { return area; }

public:
	Label(GameState* state, Texture* tex, const Rectangle& zone);

	void render() const override;
	bool update(float) override { return true; }
};

#endif // LABEL_H
