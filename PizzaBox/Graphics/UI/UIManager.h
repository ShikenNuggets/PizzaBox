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
		static void DisableAllSets();
		static void ToggleSet(std::string setName_);
		static bool IsSetActive(std::string setName_);

		template <class T>
		static T* GetElementFromSet(std::string setName_, std::string elementName_){
			for(const auto& set : activeSets){
				if(set->name == setName_){
					for(const auto& element : set->elements){
						T* e = dynamic_cast<T*>(element);
						if(e != nullptr && e->name == elementName_){
							return e;
						}
					}
				}
			}

			return nullptr;
		}

		static void MoveSetUp(std::string setName_);
		static void MoveSetDown(std::string setName_);
		static void MoveSetToTop(std::string setName_);
		static void MoveSetToBottom(std::string setName_);
		
	private:
		static std::vector<UISet*> sets;
		static std::vector<UISet*> activeSets;
	};
}

#endif //!UI_MANAGER_H