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
		game->getTexture(BOW)->getFrameWidth() * Game::ESCALA_ARCOFLECHA, game->getTexture(BOW)->getFrameHeight() * Game::ESCALA_ARCOFLECHA), // Tamaño del arco
		Vector2D<float>(0, 0), // Dirección inicial 
		game->getTexture(BOW)); // Textura del arco
}

void
PlayState::apareceGlobo() {
	int globoAncho = game->getTexture(BALLOON)->getFrameWidth() * Game::ESCALA_GLOBOS;
	int globoAlto = game->getTexture(BALLOON)->getFrameHeight() * Game::ESCALA_GLOBOS;

	int globoX = uniform_int_distribution<int>(globoAncho + 40, Game::WINDOW_WIDTH - globoAncho)(random); // Posición aleatoria del globo
	float globoVel = uniform_real_distribution<float>(COTA_INF_VEL, COTA_SUP_VEL)(random); // Velocidad aleatoria del globo

	Rectangle globoBox(Vector2D<float>(globoX, Game::WINDOW_HEIGHT - globoAlto), //Posición
		globoAncho, globoAlto); // Tamaño del globo

	int globoColor = uniform_int_distribution<int>(0, game->getTexture(BALLOON)->getNumRows() - 1)(random); // Color del globo

	listaObjetos.push_back(new Balloon(globoBox, Vector2D<float>(0, -(globoVel + globoVel)), globoColor, game->getTexture(BALLOON)));
}

void
PlayState::apareceMariposas() {
	int mariAncho = game->getTexture(BUTTERFLY)->getFrameWidth() * Game::ESCALA_MARIPOSA;
	int mariAlto = game->getTexture(BUTTERFLY)->getFrameHeight() * Game::ESCALA_MARIPOSA;

	int mariX = uniform_int_distribution<int>(mariAncho, Game::WINDOW_WIDTH - mariAncho)(random); // Posición aleatoria de la mariposa
	int mariY = uniform_int_distribution<int>(mariAlto, Game::WINDOW_HEIGHT - mariAlto)(random); // Posición aleatoria de la mariposa

	Rectangle mariBox(Vector2D<float>(mariX, mariY), //Posición
		mariAncho, mariAlto); // Tamaño de la mariposa

	int mariDir = uniform_int_distribution<int>(0, 1)(random);
	int mariVelX = (mariDir == 0) ? -1 : 1;
	int mariVelY = uniform_int_distribution<int>(0, 1)(random) ? 1 : -1;

	listaObjetos.push_back(new Butterfly(mariBox, Vector2D<float>(mariVelX, mariVelY), mariDir, game->getTexture(BUTTERFLY)));
}

void
PlayState::disparaFlecha() {
	Texture* arrowTexture = game->getTexture(ARROW);
	Rectangle bowCollider = arco->getHitbox();

	int flechaAlto = game->getTexture(ARROW)->getFrameWidth() * Game::ESCALA_ARCOFLECHA;
	int flechaAncho = game->getTexture(ARROW)->getFrameHeight() * Game::ESCALA_ARCOFLECHA;


	Rectangle arrowCollider(Vector2D<float>(arco->getPos().getX(), arco->getPos().getY() + (game->getTexture(BOW)->getFrameHeight() - game->getTexture(Game::ARROW)->getFrameHeight()) * ESCALA_ARCOFLECHA / 2.0 + ARCOFLECHA_OFFSET), // Posición
		flechaAlto, flechaAncho); // Tamaño de la flecha

	listaObjetos.push_back(new Arrow(this, arrowCollider, Vector2D<float>(1, 0), arrowTexture));
	arco->arrowShot();
}
