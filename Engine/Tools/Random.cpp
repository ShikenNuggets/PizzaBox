#include "Random.h"
#include <cstdlib>
using namespace Vault;

int Random::random(const int min, const int max) {
	unsigned int num;
	num = rand() % max + min;
	return num;
}
float Random::random(const float min, const float max) {
	float num = min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
	return num;
}