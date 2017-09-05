#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <SDL.h>

namespace Vault{
	class InputManager{
	public:
		InputManager();
		~InputManager();

		bool Initialize();
		void Destroy();

		bool PollInput();
	};
}

#endif //!INPUT_MANAGER_H