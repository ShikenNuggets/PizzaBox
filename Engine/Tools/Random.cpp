#include "Random.h"
#include <cstdlib>
using namespace Vault;

int Random::random(unsigned int min, unsigned int max) {
	unsigned int num;
	num = rand() % max + min;
	return num;
}