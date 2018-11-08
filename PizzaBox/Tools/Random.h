#ifndef RANDOM_H
#define RANDOM_H
namespace PizzaBox {
	class Random {
	public:
		static void SetSeed();
		static int Range(const int min, const int max);
		static float Range(const float min, const float max);
	};
}
#endif //!RANDOM_H