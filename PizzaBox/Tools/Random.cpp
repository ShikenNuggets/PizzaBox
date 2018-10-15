#include "Random.h"

#include <cstdlib>
#include <chrono>

using namespace PizzaBox;

int Random::Range(const int min, const int max){
	//Set the seed for our rand() call based on the current time
	srand(static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));

	unsigned int num;
	num = rand() % max + min;
	return num;
}

float Random::Range(const float min, const float max){
	//Set the seed for our rand() call based on the current time
	srand(static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));

	float num = min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
	return num;
}