#ifndef MINIGIN_INPUTMANAGER_H
#define MINIGIN_INPUTMANAGER_H
#include "Singleton.h"

namespace dae
{
	class InputManager final : public Singleton<InputManager>
	{
	public:
		bool ProcessInput();
	private :
		friend class Singleton<InputManager>;
		InputManager() = default;
	};

}
#endif // MINIGIN_INPUTMANAGER_H
