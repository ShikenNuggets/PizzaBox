#include "Random.h"

#include <cstdlib>
#include <chrono>
//#include <vector>

using namespace PizzaBox;

int Random::Range(const int min, const int max){
	//Set the seed for our rand() call based on the current time
	srand(static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));

	unsigned int num = rand() % max + min;
	return num;
}

float Random::Range(const float min, const float max){
	//Set the seed for our rand() call based on the current time
	srand(static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));

	float num = min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
	return num;
}

Color Random::RandomColor() { 
		// All value randomized
	float r, b, g;
	r = Range(0.0f, 1.0f);
	b = Range(0.0f, 1.0f);
	g = Range(0.0f, 1.0f);
	return Color(r, b, g);
		// Random based on already available statics 
	/*std::vector<Color> colors;
	colors.push_back(Color::Black);		colors.push_back(Color::Blue);	colors.push_back(Color::Brown);		colors.push_back(Color::DarkGray);
	colors.push_back(Color::Gray);		colors.push_back(Color::Green); colors.push_back(Color::Orange);	colors.push_back(Color::Purple); 
	colors.push_back(Color::Red);		colors.push_back(Color::White); colors.push_back(Color::Yellow);
	return colors[Range(0,colors.size()-1)];*/
}