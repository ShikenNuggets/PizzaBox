#ifndef RANDOM_H
#define RANDOM_H
namespace Vault {
	class Random {
	public:
		static int random(const int min, const int max);
		static float random(const float min, const float max);
	};
}
#endif //!RANDOM_H