#include "playState.h"

#include <algorithm>
#include <fstream>
#include <sstream>

#include "arrow.h"
#include "balloon.h"
#include "bow.h"
#include "butterfly.h"
#include "endState.h"
#include "fileFormatError.h"
#include "fileNotFoundError.h"
#include "game.h"
#include "gameError.h"
#include "pauseState.h"
#include "reward.h"

using namespace std;

PlayState::PlayState(Game* g, int firstLevel, int initialScore)
	: GameState(g), random(random_device()()), level(firstLevel), score(initialScore)
{
	// El nivel se lee antes de crear objetos: si falla, la excepción sale
	// del constructor sin que haya objetos que destruir
	loadLevel();

	createBow();
	spawnButterflies();
	spawnBalloon();
}

PlayState::~PlayState()
{
	// Los objetos se destruyen aquí (y no en ~GameState) mientras
	// sceneObjects sigue existiendo, pues sus destructores se quitan de ella
	clearObjects();
}

PlayState*
PlayState::loadFromFile(Game* game, const string& path)
{
	ifstream file(path);
	if (!file.is_open())
		throw FileNotFoundError(path);

	string magic;
	string levelKey;
	string scoreKey;
	string arrowsKey;
	int version;
	int savedLevel;
	int savedScore;
	int savedArrows;
	if (!(file >> magic >> version >> levelKey >> savedLevel >> scoreKey >> savedScore
				>> arrowsKey >> savedArrows) || magic != "ARCOFLECHA" || version != 1 ||
		levelKey != "level" || scoreKey != "score" || arrowsKey != "arrows" ||
		savedLevel < 1 || savedScore < 0 || savedArrows < 0)
		throw FileFormatError(path, "1");

	string extra;
	if (file >> extra)
		throw FileFormatError(path, "1");

	PlayState* state = new PlayState(game, savedLevel, savedScore);
	state->bow->setNumArrows(savedArrows);
	return state;
}

void
PlayState::saveToFile(const string& path) const
{
	ofstream file(path);
	if (!file.is_open())
		throw GameError("No se pudo guardar la partida en " + path);

	file << "ARCOFLECHA 1\n"
		 << "level " << level << '\n'
		 << "score " << score << '\n'
		 << "arrows " << bow->getNumArrows() << '\n';
	if (!file)
		throw GameError("No se pudo escribir la partida en " + path);
}

void
PlayState::addObject(SceneObject* object)
{
	GameState::addObject(object);
	sceneObjects.push_back(object);
	object->setListIterator(prev(sceneObjects.end()));
}

void
PlayState::removeObject(SceneObject::SceneIterator it)
{
	sceneObjects.erase(it);
}

//
// Carga de niveles
//

string
PlayState::levelPath(int levelNumber)
{
	return Game::LEVEL_ROOT + to_string(levelNumber) + ".txt";
}

bool
PlayState::levelExists(int levelNumber)
{
	return ifstream(levelPath(levelNumber)).good();
}

bool
PlayState::readColor(istream& in)
{
	int r, g, b;
	if (!(in >> r >> g >> b))
		return false;

	for (int channel : { r, g, b })
		if (channel < 0 || channel > 255)
			return false;

	background = SDL_Color{ static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b),
	                        SDL_ALPHA_OPAQUE };
	return true;
}

// Procesa una opción del nivel. Devuelve false si sus parámetros no son válidos
bool
PlayState::readOption(const string& key, istream& in)
{
	if (key == "arrows") return bool(in >> startArrows) && startArrows >= 0;
	if (key == "baldelay") return bool(in >> balloonDelay) && balloonDelay > 0;
	if (key == "goal") return bool(in >> goal) && goal >= 0;
	if (key == "balspeed") return bool(in >> balloonBaseSpeed) && balloonBaseSpeed > 0;
	if (key == "butterflies") return bool(in >> numButterflies) && numButterflies >= 0;
	if (key == "bgcolor") return readColor(in);

	return true; // Palabra no reconocida: se ignora sin avisar
}

void
PlayState::loadLevel()
{
	const string path = levelPath(level);
	ifstream file(path);
	if (!file.is_open())
		throw FileNotFoundError(path);

	string line;
	int lineNumber = 0;

	while (getline(file, line)) {
		++lineNumber;
		istringstream in(line);
		string key;

		if (!(in >> key) || key[0] == '#')
			continue; // Línea vacía o comentario

		if (!readOption(key, in))
			throw FileFormatError(path, to_string(lineNumber));
	}

	// arrows y baldelay son obligatorios
	if (startArrows <= 0 || balloonDelay <= 0)
		throw FileFormatError(path, to_string(lineNumber));
}

//
// Creación de objetos
//

void
PlayState::createBow()
{
	Texture* texture = getGame()->getTexture(Game::BOW);
	const Rectangle area(Point2D<>(BOW_X, Game::WINDOW_HEIGHT / 2),
	                     texture->getFrameWidth() * Game::ESCALA_ARCOFLECHA,
	                     texture->getFrameHeight() * Game::ESCALA_ARCOFLECHA);

	bow = new Bow(this, area, texture, startArrows);
	addObject(bow);
	addEventListener(bow);
}

void
PlayState::spawnBalloon()
{
	Texture* texture = getGame()->getTexture(Game::BALLOON);
	const float width = texture->getFrameWidth() * Game::ESCALA_GLOBOS;
	const float height = texture->getFrameHeight() * Game::ESCALA_GLOBOS;

	const int x = uniform_int_distribution<int>(int(width) + BALLOON_MARGIN, Game::WINDOW_WIDTH - int(width))(random);
	const float speed = balloonBaseSpeed *
		uniform_real_distribution<float>(BALLOON_SPEED_MIN_FACTOR, BALLOON_SPEED_MAX_FACTOR)(random);
	const int color = uniform_int_distribution<int>(0, texture->getNumRows() - 1)(random);

	// Aparece justo bajo el borde inferior
	const Rectangle area(Point2D<>(static_cast<float>(x), static_cast<float>(Game::WINDOW_HEIGHT)), width, height);
	addObject(new Balloon(this, area, Vector2D<float>(0, -speed), color, texture));
}

void
PlayState::spawnButterflies()
{
	Texture* texture = getGame()->getTexture(Game::BUTTERFLY);
	const int width = int(texture->getFrameWidth() * Game::ESCALA_MARIPOSA);
	const int height = int(texture->getFrameHeight() * Game::ESCALA_MARIPOSA);

	for (int i = 0; i < numButterflies; ++i) {
		const int x = uniform_int_distribution<int>(width, Game::WINDOW_WIDTH - width)(random);
		const int y = uniform_int_distribution<int>(height, Game::WINDOW_HEIGHT - height)(random);

		const int dir = uniform_int_distribution<int>(0, 1)(random);
		const float velX = (dir == 0) ? -1.0f : 1.0f;
		const float velY = uniform_int_distribution<int>(0, 1)(random) ? 1.0f : -1.0f;

		const Rectangle area(Point2D<>(static_cast<float>(x), static_cast<float>(y)),
		                     static_cast<float>(width), static_cast<float>(height));
		addObject(new Butterfly(this, area, Vector2D<float>(velX, velY), dir, texture));
	}
}

void
PlayState::shootArrow(const Rectangle& bowBox)
{
	Texture* arrowTexture = getGame()->getTexture(Game::ARROW);
	Texture* bowTexture = getGame()->getTexture(Game::BOW);

	const float width = arrowTexture->getFrameWidth() * Game::ESCALA_ARCOFLECHA;
	const float height = arrowTexture->getFrameHeight() * Game::ESCALA_ARCOFLECHA;
	// Centra la flecha verticalmente en el arco
	const float centeredY = (bowTexture->getFrameHeight() - arrowTexture->getFrameHeight())
	                        * Game::ESCALA_ARCOFLECHA / 2.0f;

	const Point2D<> bowPos = bowBox.getTopLeftCorner();
	const Rectangle area(Point2D<>(bowPos.getX(), bowPos.getY() + centeredY + Game::ARCOFLECHA_OFFSET),
	                     width, height);

	addObject(new Arrow(this, area, Vector2D<float>(ARROW_SPEED, 0), arrowTexture));
}

//
// Bucle del estado
//

void
PlayState::update(float delta)
{
	GameState::update(delta);

	balloonTimer += delta;
	if (balloonTimer >= balloonDelay) {
		balloonTimer -= balloonDelay;
		spawnBalloon();
	}

	// Estas transiciones pueden reemplazar este estado: nada después
	if (levelUpRequested || (goal > 0 && score >= goal)) {
		levelUpRequested = false;
		goToNextLevel();
	}
	else
		checkOutOfArrows(delta);
}

void
PlayState::goToNextLevel()
{
	Game* g = getGame();

	if (levelExists(level + 1))
		g->replaceState(new PlayState(g, level + 1, score));
	else
		g->replaceState(new EndState(g, level, score)); // Victoria: no quedan niveles
}

void
PlayState::checkOutOfArrows(float delta)
{
	if (bow->getNumArrows() > 0)
		return;

	// Sin flechas: margen para que la última acabe su recorrido
	endTimer += delta;
	if (endTimer >= END_TIME)
		getGame()->replaceState(new EndState(getGame(), level, score));
}

void
PlayState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE && !event.key.repeat)
		pause();
	else
		GameState::handleEvent(event);
}

void
PlayState::pause()
{
	bow->stop(); // las teclas se soltarán con la pausa activa
	getGame()->pushState(new PauseState(getGame(), this));
}

bool
PlayState::checkCollision(const Rectangle& rect)
{
	for (SceneObject* object : sceneObjects)
		if (object->hit(rect))
			return true;

	return false;
}

void
PlayState::addScore(int points)
{
	score = max(0, score + points);
}

void
PlayState::spawnReward(const Rectangle& origin)
{
	if (uniform_int_distribution<int>(0, 99)(random) >= 20)
		return;

	Texture* texture = getGame()->getTexture(Game::REWARDS);
	const float width = texture->getFrameWidth() * 0.5f;
	const float height = texture->getFrameHeight() * 0.5f;
	const Point2D<> center = origin.getTopLeftCorner() +
							 Vector2D<float>(origin.getWidth() / 2, origin.getHeight() / 2);
	const Rectangle area(Point2D<>(center.getX() - width / 2, center.getY() - height / 2), width, height);
	const Reward::Type type = uniform_int_distribution<int>(0, 1)(random) == 0
							  ? Reward::Type::LEVEL_UP : Reward::Type::EXTRA_ARROWS;
	addObject(new Reward(this, area, type, texture));
}

void
PlayState::applyReward(Reward::Type type)
{
	if (type == Reward::Type::LEVEL_UP)
		levelUpRequested = true;
	else
		bow->addArrows(3);
}

//
// Renderizado
//

void
PlayState::render() const
{
	getGame()->fillBackground(background);

	GameState::render();

	renderScore();
	renderArrowCounter();
}

void
PlayState::renderScore() const
{
	Texture* digits = getGame()->getTexture(Game::DIGITS);
	const float width = digits->getFrameWidth();
	const float height = digits->getFrameHeight();

	int remaining = score;
	float x = SCORE_RIGHT_X;

	do {
		const Rectangle area(Point2D<>(x, SCORE_Y), width, height);
		digits->renderFrame(area.to_sdl(), 0, remaining % 10);
		remaining /= 10;
		x -= width;
	} while (remaining > 0);
}

void
PlayState::renderArrowCounter() const
{
	Texture* icon = getGame()->getTexture(Game::NUM_ARROWS);
	const float width = icon->getFrameWidth();
	const float height = icon->getFrameHeight();

	for (int i = 0; i < bow->getNumArrows(); ++i) {
		const Rectangle area(Point2D<>(ARROWS_X + i * height, height + ARROWS_Y_OFFSET), width, height);
		icon->render(area.to_sdl(), ARROW_ICON_ANGLE);
	}
}
