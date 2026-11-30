#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include "rectangle.h"
#include "gameObject.h"

class SceneObject : public GameObject
{
protected:
	Rectangle hitbox;

public:
	SceneObject(Rectangle h, Texture* text, Game* g) :GameObject(g, text), hitbox(h) {}

	void render() const override;
	bool update(float delta) override;
	bool hit(const Rectangle& obj) { return hitbox.hasIntersection(obj); }
};

#endif // SCENE_OBJECT_H
