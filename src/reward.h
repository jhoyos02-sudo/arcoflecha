#ifndef REWARD_H
#define REWARD_H

#include "sceneObject.h"

/** Recompensa que desciende y se activa al ser alcanzada por una flecha. */
class Reward : public SceneObject
{
public:
	enum class Type
	{
		LEVEL_UP,
		EXTRA_ARROWS
	};

private:
	static constexpr float SPEED = 0.12f;
	static constexpr float FRAME_PERIOD = 120.0f;
	static constexpr int FRAME_COUNT = 4;

	Type type;
	float frameTimer = 0;
	int frame = 0;
	double angle = 0;
	bool collected = false;

public:
	Reward(PlayState* state, const Rectangle& area, Type rewardType, Texture* texture);

	bool hit(const Rectangle& object) override;
	void render() const override;
	bool update(float delta) override;
};

#endif // REWARD_H
