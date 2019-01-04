#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <vector>

#include "UISet.h"

namespace PizzaBox{
	class UIManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void Update();
		static void Render();

		static void AddSet(UISet* set_);
		static void EnableSet(std::string setName_);
		static void DisableSet(std::string setName_);
		static void ToggleSet(std::string setName_);
		static bool IsSetActive(std::string setName_);
		static UIElement* GetElementFromSet(std::string setName_, std::string elementName_);

		[[deprecated("Not implemented yet")]] static void MoveSetForward(std::string setName_);
		[[deprecated("Not implemented yet")]] static void MoveSetBack(std::string setName_);
		[[deprecated("Not implemented yet")]] static void MoveSetToFront(std::string setName_);
		[[deprecated("Not implemented yet")]] static void MoveSetToBack(std::string setName_);
		
	private:
		static std::vector<UISet*> sets;
		static std::vector<UISet*> activeSets;
	};
}

#endif //!UI_MANAGER_H