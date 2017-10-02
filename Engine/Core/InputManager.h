#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <SDL.h>

namespace Vault{
	class InputManager{
	public:
		static bool Initialize();
		static void Destroy();
		static void PollInput();
	private:
		InputManager();
		~InputManager();
		static InputManager* instance;
	};
}

#endif //!INPUT_MANAGER_H