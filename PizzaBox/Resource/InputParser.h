#ifndef INPUT_PARSER_H
#define INPUT_PARSER_H

#include <string>

namespace PizzaBox{
	class InputParser{
	public: 
		static bool ParseInputBinds(std::string defaultBindFile_, std::string customBindFile_);
	private: 
		static bool ParseButtonInput(std::string entry, std::string name);
		static bool ParseAxisInput(std::string entry, std::string name);

		//Delete unwanted compiler generated constructors, destructors and assignment operators
		InputParser() = delete;
		InputParser(const InputParser&) = delete;
		InputParser(InputParser&&) = delete;
		InputParser& operator=(const InputParser&) = delete;
		InputParser& operator=(InputParser&&) = delete;
		~InputParser() = delete;
	}; 
} 

#endif //!INPUT_PARSER_H