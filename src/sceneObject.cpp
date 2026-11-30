#include "sceneObject.h"

void SceneObject::render() const { textura->render(hitbox.to_sdl()); }

bool SceneObject::update(float) { return true; }
