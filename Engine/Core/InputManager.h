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
		InputManager() = delete;
		InputManager(const InputManager&) = delete;
		InputManager(InputManager&&) = delete;
		InputManager& operator=(const InputManager&) = delete;
		InputManager& operator=(InputManager&&) = delete;
		~InputManager() = delete;
	};
}

#endif //!INPUT_MANAGER_H