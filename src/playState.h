#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include <list>
#include <random>
#include <fstream>
#include <string>

#include "gameState.h"
#include "rectangle.h"
#include "sceneObject.h"
#include "bow.h"
#include "balloon.h"
#include "butterfly.h"
#include "arrow.h"
#include "fileFormatError.h"
#include "fileNotFoundError.h"

class PlayState: public GameState {
private:
	std::list<SceneObject*> objetosEscena;
	Bow* arco;
	std::mt19937_64 random;

	void apareceGlobo();
	void apareceMariposas();
	void disparaFlecha();

	struct Marcador {
		int puntos;
		Rectangle rect;
		Texture* text;
	};

	Marcador marcador;
	int globoRetardo;
	int objetivo;
	int numMariposas;
	int globoVel;
	int endTime;
	bool fin;

public:
	static constexpr float COTA_INF_VEL = 0.2f;
	static constexpr float COTA_SUP_VEL = 0.5f;
	static constexpr int SCORE_X = 900;
	static constexpr int SCORE_Y = 900;
	static constexpr float END_TIME = 2000;
	static constexpr const char* const WINDOW_TITLE = "Bow & Arrow 3.0";
	static constexpr const char* IMAGE_ROOT = "../assets/images/";
	static constexpr const char* LEVEL_ROOT = "../assets/levels/";

	PlayState();
	void checkCollision(const Rectangle& rect);
	void loadLevel(int level);
};



#endif // PLAY_STATE_H
