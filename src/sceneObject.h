#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include <list>

#include "gameObject.h"
#include "rectangle.h"
#include "texture.h"

class PlayState;

/**
 * Objeto presente en la escena que puede chocar con la flecha.
 * Siempre pertenece a un PlayState, que lo mantiene en una lista
 * aparte (la de colisiones). El objeto se quita de ella al destruirse.
 */
class SceneObject : public GameObject
{
public:
	using SceneIterator = std::list<SceneObject*>::iterator;

private:
	friend class PlayState;

	// Posición de este objeto en la lista de la escena de PlayState
	SceneIterator sceneIterator;
	bool inScene = false;

	void setListIterator(SceneIterator it);

protected:
	Rectangle hitbox;
	Texture* textura;

	// Estado al que pertenece, ya con su subtipo
	PlayState* getState() const;

public:
	SceneObject(PlayState* state, const Rectangle& h, Texture* text);
	~SceneObject() override;

	void render() const override;
	bool update(float delta) override;

	// Comprueba la colisión con un rectángulo. Por defecto el objeto
	// no es un obstáculo (devuelve false).
	virtual bool hit(const Rectangle& obj);
};

#endif // SCENE_OBJECT_H
