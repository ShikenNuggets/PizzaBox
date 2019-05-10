#ifndef CONSOLE_H
#define CONSOLE_H

#include <string>

//Forward declaration
typedef void* HANDLE;

namespace PizzaBox{
	class Console{
	public:
		enum class ConsoleColor{
			White,
			Black,
			Blue,
			Green,
			Red,
			Gray,
			Purple,
			Yellow
		};

		static void WriteLine(const std::string& value_, ConsoleColor color_ = ConsoleColor::White);

	private:
		static const HANDLE hConsole;

		static void SetColor(ConsoleColor color_);
	};
}

#endif //!CONSOLE_H