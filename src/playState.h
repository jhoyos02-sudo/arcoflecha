#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <iosfwd>
#include <list>
#include <random>
#include <string>

#include <SDL3/SDL.h>

#include "gameState.h"
#include "rectangle.h"
#include "reward.h"
#include "sceneObject.h"

class Bow;

class PlayState : public GameState
{
public:
	static constexpr int BALLOON_POINTS = 1;
	static constexpr int BUTTERFLY_PENALTY = 3;

private:
	friend class SceneObject;

	static constexpr int BOW_X = 50;
	static constexpr int BALLOON_MARGIN = 40;
	static constexpr float BALLOON_SPEED_DEFAULT = 0.7f;
	static constexpr float BALLOON_SPEED_MIN_FACTOR = 0.5f;
	static constexpr float BALLOON_SPEED_MAX_FACTOR = 1.5f;
	static constexpr float ARROW_SPEED = 1.0f;
	static constexpr float END_TIME = 2000;
	static constexpr float SCORE_RIGHT_X = 1030;
	static constexpr float SCORE_Y = 10;
	static constexpr float ARROWS_X = 100;
	static constexpr float ARROWS_Y_OFFSET = 50;
	static constexpr float ARROW_ICON_ANGLE = 90.0;
	static constexpr float REWARD_SIZE = 1.2;

	std::list<SceneObject*> sceneObjects;
	Bow* bow = nullptr;
	std::mt19937_64 random;

	int level;
	int score;

	int startArrows = 0;
	float balloonDelay = 0;
	int goal = 0; 
	float balloonBaseSpeed = BALLOON_SPEED_DEFAULT;
	int numButterflies = 0;
	SDL_Color background{ 0, 170, 85, SDL_ALPHA_OPAQUE };

	float balloonTimer = 0;
	float endTimer = 0;
	bool levelUpRequested = false;

	static std::string levelPath(int levelNumber);
	static bool levelExists(int levelNumber);

	void loadLevel();
	bool readOption(const std::string& key, std::istream& in);
	bool readColor(std::istream& in);

	void createBow();
	void spawnBalloon();
	void spawnButterflies();

	void pause();
	void goToNextLevel();
	void checkOutOfArrows(float delta);

	void renderScore() const;
	void renderArrowCounter() const;

	void removeObject(SceneObject::SceneIterator it);

public:
	PlayState(Game* g, int firstLevel = 1, int initialScore = 0);
	~PlayState() override;

	static PlayState* loadFromFile(Game* game, const std::string& path);
	void saveToFile(const std::string& path) const;

	using GameState::addObject;
	void addObject(SceneObject* object);

	void update(float delta) override;
	void render() const override;
	void handleEvent(const SDL_Event& event) override;

	bool checkCollision(const Rectangle& rect);
	void shootArrow(const Rectangle& bowBox);
	void addScore(int points);
	void spawnReward(const Rectangle& origin);
	void applyReward(Reward::Type type);
};

#endif // PLAY_STATE_H
