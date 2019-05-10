#ifndef REGISTER_H
#define REGISTER_H

#include <algorithm>
#include <vector>

namespace PizzaBox{
	template <class T>
	class Register{
	public:
		Register() : components(){}

		const std::vector<T*>& Get() const{
			return components;
		}

		void RegisterComponent(T* component_){
			_ASSERT(component_ != nullptr); //Must be a valid T*
			_ASSERT(IsRegistered(component_) == false); //Must not already be registered
			components.push_back(component_);
		}

		void UnregisterComponent(T* component_){
			_ASSERT(component_ != nullptr); //Must be a valid T*
			_ASSERT(IsRegistered(component_) == true); //Must be registered
			components.erase(std::remove(components.begin(), components.end(), component_), components.end());
		}

		bool IsRegistered(T* component_) const{
			_ASSERT(component_ != nullptr); //Must be a valid T*
			return std::find(components.begin(), components.end(), component_) != components.end();
		}

	private:
		std::vector<T*> components;
	};
}

#endif //!REGISTER_H