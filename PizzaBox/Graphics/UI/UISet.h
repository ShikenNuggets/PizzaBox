#ifndef UI_SET_H
#define UI_SET_H

#include <string>

namespace PizzaBox{
	class UISet{
	public:
		UISet();
		~UISet();

		std::string name;

		bool Initialize();
		void Destroy();
		
		void Render();
	};
}

#endif //!UI_SET_H