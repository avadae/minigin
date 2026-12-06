#include <SDL3/SDL.h>
#include "InputManager.h"
#include "Renderer.h"

bool dae::InputManager::ProcessInput()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case SDL_EVENT_QUIT:
			return false;
		// Handle other events here (keyboard, mouse, etc.)
		default:
			break;
		}
	}
	return true;
}
