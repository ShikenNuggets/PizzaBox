#include "Console.h"

#include <iostream>

#include <Windows.h>

using namespace PizzaBox;

const HANDLE Console::hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void Console::WriteLine(const std::string& value_, ConsoleColor color_){
	SetColor(color_);
	std::cout << value_ << std::endl;
	SetColor(ConsoleColor::White);
}

void Console::SetColor(ConsoleColor color_){
	WORD colorValue = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED;

	switch (color_){
		case ConsoleColor::White:
			colorValue = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED;
			break;
		case ConsoleColor::Black:
			colorValue = 0; //TODO - Check if this actually works
			break;
		case ConsoleColor::Blue:
			colorValue = FOREGROUND_BLUE;
			break;
		case ConsoleColor::Green:
			colorValue = FOREGROUND_GREEN;
			break;
		case ConsoleColor::Red:
			colorValue = FOREGROUND_RED;
			break;
		case ConsoleColor::Gray:
			colorValue = FOREGROUND_BLUE | FOREGROUND_GREEN;
			break;
		case ConsoleColor::Purple:
			colorValue = FOREGROUND_BLUE | FOREGROUND_RED;
			break;
		case ConsoleColor::Yellow:
			colorValue = FOREGROUND_GREEN | FOREGROUND_RED;
			break;
	}

	SetConsoleTextAttribute(hConsole, colorValue);
}