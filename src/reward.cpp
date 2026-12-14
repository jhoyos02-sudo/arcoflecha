#include "reward.h"

#include "game.h"
#include "playState.h"

Reward::Reward(PlayState* state, const Rectangle& area, Type rewardType, Texture* texture)
	: SceneObject(state, area, texture), type(rewardType)
{
}

bool
Reward::hit(const Rectangle& object)
{
	if (collected || !hitbox.hasIntersection(object))
		return false;

	collected = true;
	getState()->applyReward(type);
	return true;
}

void
Reward::render() const
{
	const int row = type == Type::LEVEL_UP ? 0 : 1;
	textura->renderFrame(hitbox.to_sdl(), row, frame, angle);
}

bool
Reward::update(float delta)
{
	if (collected)
		return false;

	hitbox.move(Vector2D<float>(0, SPEED * delta));
	frameTimer += delta;
	angle += delta * 0.18;

	if (frameTimer >= FRAME_PERIOD) {
		frameTimer -= FRAME_PERIOD;
		frame = (frame + 1) % FRAME_COUNT;
	}

	return hitbox.getTopLeftCorner().getY() <= Game::WINDOW_HEIGHT;
}
