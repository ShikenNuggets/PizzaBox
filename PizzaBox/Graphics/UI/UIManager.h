#ifndef UI_MANAGER_H
#define UI_MANAGER_H

namespace PizzaBox{
	class UIManager{
	public:
		bool Initialize();
		void Destroy();

		void Render();
	};
}

#endif //!UI_MANAGER_H