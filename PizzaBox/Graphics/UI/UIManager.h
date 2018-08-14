#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <vector>

#include "UISet.h"

namespace PizzaBox{
	class UIManager{
	public:
		bool Initialize();
		void Destroy();

		void Render();

		void AddSet(UISet* set_);
		void EnableSet(std::string setName_);
		void DisableSet(std::string setName_);

	private:
		std::vector<UISet*> sets;
		std::vector<UISet*> activeSets;
	};
}

#endif //!UI_MANAGER_H