#ifndef BUTTON_H
#define BUTTON_H

#include <functional>
#include <vector>

#include <SDL3/SDL.h>

#include "eventHandler.h"
#include "label.h"

/**
 * Botón que reacciona al ratón: se resalta al pasar por encima y ejecuta
 * sus callbacks al hacer clic izquierdo sobre él.
 */
class Button : public Label, public EventHandler
{
public:
	using Callback = std::function<void()>;

private:
	static constexpr SDL_Color NORMAL_COLOR{ 200, 200, 200, SDL_ALPHA_OPAQUE };
	static constexpr SDL_Color HOVER_COLOR{ 255, 255, 255, SDL_ALPHA_OPAQUE };

	std::vector<Callback> callbacks;
	bool hovered = false;

	void emit();

public:
	Button(GameState* state, Texture* tex, const Rectangle& zone);

	// Registra una función a ejecutar al pulsar el botón
	void connect(Callback callback);

	void render() const override;
	void handleEvent(const SDL_Event& event) override;
};

#endif // BUTTON_H
