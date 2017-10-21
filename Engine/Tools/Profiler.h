#ifndef PROFILER_H
#define PROFILER_H

#include <vector>

namespace Vault{
	class Profiler{
	public:
		Profiler(std::string name_);
		~Profiler();

		bool IsProfiling();

		void StartProfiling();
		float EndProfiling();
	private:
		std::string name;
		long long startTime;
		std::vector<float> times; //In nanoseconds
		bool isProfiling;
	};
}

#endif //!PROFILER_H