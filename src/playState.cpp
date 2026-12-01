#include "playState.h"

using namespace std;

PlayState::PlayState() {
	endTime = 0;

	marcador.puntos = 0;
	marcador.text = game->getTexture(Game::DIGITS);
	marcador.rect = Rectangle({ 130, 10 }, 10, 1);

	random = mt19937_64(random_device()()); // Inicializa el generador de números aleatorios

	apareceGlobo();

	arco = new Bow(Rectangle(Vector2D<float>(50, Game::WINDOW_HEIGHT / 2), // Posición
		game->getTexture(Game::BOW)->getFrameWidth() * Game::ESCALA_ARCOFLECHA, game->getTexture(Game::BOW)->getFrameHeight() * Game::ESCALA_ARCOFLECHA), // Tamaño del arco
		Vector2D<float>(0, 0), // Dirección inicial 
		game->getTexture(Game::BOW)); // Textura del arco

	PlayState::loadLevel(nivel);
}

void
PlayState::apareceGlobo() {
	int globoAncho = game->getTexture(Game::BALLOON)->getFrameWidth() * Game::ESCALA_GLOBOS;
	int globoAlto = game->getTexture(Game::BALLOON)->getFrameHeight() * Game::ESCALA_GLOBOS;

	int globoX = uniform_int_distribution<int>(globoAncho + 40, Game::WINDOW_WIDTH - globoAncho)(random); // Posición aleatoria del globo
	float globoVel = uniform_real_distribution<float>(COTA_INF_VEL, COTA_SUP_VEL)(random); // Velocidad aleatoria del globo

	Rectangle globoBox(Vector2D<float>(globoX, Game::WINDOW_HEIGHT - globoAlto), //Posición
		globoAncho, globoAlto); // Tamaño del globo

	int globoColor = uniform_int_distribution<int>(0, game->getTexture(Game::BALLOON)->getNumRows() - 1)(random); // Color del globo

	listaObjetos.push_back(new Balloon(globoBox, Vector2D<float>(0, -(globoVel + globoVel)), globoColor, game->getTexture(Game::BALLOON)));
}

void
PlayState::apareceMariposas() {
	int mariAncho = game->getTexture(Game::BUTTERFLY)->getFrameWidth() * Game::ESCALA_MARIPOSA;
	int mariAlto = game->getTexture(Game::BUTTERFLY)->getFrameHeight() * Game::ESCALA_MARIPOSA;

	int mariX = uniform_int_distribution<int>(mariAncho, Game::WINDOW_WIDTH - mariAncho)(random); // Posición aleatoria de la mariposa
	int mariY = uniform_int_distribution<int>(mariAlto, Game::WINDOW_HEIGHT - mariAlto)(random); // Posición aleatoria de la mariposa

	Rectangle mariBox(Vector2D<float>(mariX, mariY), //Posición
		mariAncho, mariAlto); // Tamaño de la mariposa

	int mariDir = uniform_int_distribution<int>(0, 1)(random);
	int mariVelX = (mariDir == 0) ? -1 : 1;
	int mariVelY = uniform_int_distribution<int>(0, 1)(random) ? 1 : -1;

	listaObjetos.push_back(new Butterfly(mariBox, Vector2D<float>(mariVelX, mariVelY), mariDir, game->getTexture(Game::BUTTERFLY)));
}

void
PlayState::disparaFlecha() {
	Texture* arrowTexture = game->getTexture(Game::ARROW);
	Rectangle bowCollider = arco->getHitbox();

	int flechaAlto = game->getTexture(Game::ARROW)->getFrameWidth() * Game::ESCALA_ARCOFLECHA;
	int flechaAncho = game->getTexture(Game::ARROW)->getFrameHeight() * Game::ESCALA_ARCOFLECHA;


	Rectangle arrowCollider(Vector2D<float>(arco->getPos().getX(), arco->getPos().getY() + (game->getTexture(Game::BOW)->getFrameHeight() - game->getTexture(Game::ARROW)->getFrameHeight()) * Game::ESCALA_ARCOFLECHA / 2.0 + Game::ARCOFLECHA_OFFSET), // Posición
		flechaAlto, flechaAncho); // Tamaño de la flecha

	listaObjetos.push_back(new Arrow(this, arrowCollider, Vector2D<float>(1, 0), arrowTexture));
	arco->arrowShot();
}

void
PlayState::loadLevel(int levelNumber) {
	// Construye el nombre del archivo en char
	string lectura;
	int maxArrows = 0;
	ifstream archivo(LEVEL_ROOT + std::to_string(levelNumber) + ".txt");

	if (archivo.is_open()) {
		while (!archivo.eof()) {
			archivo >> lectura;
			if (lectura == "arrows") archivo >> maxArrows;
			else if (lectura == "baldelay") archivo >> globoRetardo;
			else if (lectura == "goal") archivo >> objetivo;
			else if (lectura == "bgcolor") archivo >> game->bgColor.rojo >> game->bgColor.verde >> game->bgColor.azul;
			else if (lectura == "balspeed") archivo >> globoVel;
			else if (lectura == "butterflies") archivo >> numMariposas;
			else archivo.ignore();
		}

		if (maxArrows != 0 && globoRetardo != 0) {
			arco->loadArrows(maxArrows);
		}

		else {
			throw FileFormatError(LEVEL_ROOT + std::to_string(levelNumber) + ".txt", "Formato no válido");
		}
	}

	else {
		archivo.close();
		throw FileNotFoundError(LEVEL_ROOT + std::to_string(levelNumber) + ".txt");
	}
}
