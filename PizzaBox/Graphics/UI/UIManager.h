#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <vector>

#include "UISet.h"
#include "ButtonUI.h"

namespace PizzaBox{
	class UIManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void Render();

		static void AddSet(UISet* set_);
		static void EnableSet(std::string setName_);
		static void DisableSet(std::string setName_);
		static void ToggleSet(std::string setName_);

		static void MoveSetForward(std::string setName_);
		static void MoveSetBack(std::string setName_);
		static void MoveSetToFront(std::string setName_);
		static void MoveSetToBack(std::string setName_);
		static void Update();
	private:
		static std::vector<UISet*> sets;
		static std::vector<UISet*> activeSets;
		static std::vector<ButtonUI*> buttons;
	};
}

#endif //!UI_MANAGER_H