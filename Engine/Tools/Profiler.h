#ifndef PROFILER_H
#define PROFILER_H

#include <vector>

namespace Vault {
	class Profiler {
	public:
		Profiler();
		~Profiler();
		void StartProfiling();
		unsigned int EndProfiling();
		bool IsProfiling();
	private:
		unsigned int startTime;
		std::vector<unsigned int> times;
		bool isProfiling;

	};
}
#endif //!PROFILER_H
