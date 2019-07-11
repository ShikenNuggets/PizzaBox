#ifndef API_PARENT_H
#define API_PARENT_H

namespace PizzaBox{
	class APIParent {
	public:
		virtual bool Initalize() = 0;
		virtual bool ShutDown() = 0;

	protected:

	};
}

#endif //!API_PARENT_H