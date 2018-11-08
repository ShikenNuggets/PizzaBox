#include "Random.h"

#include <cstdlib>
#include <chrono>

using namespace PizzaBox;

void Random::SetSeed(){
	srand(static_cast<unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
}

int Random::Range(const int min, const int max){
	unsigned int num;
	num = rand() % max + min;
	return num;
}

float Random::Range(const float min, const float max){
	float num = min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
	return num;
}