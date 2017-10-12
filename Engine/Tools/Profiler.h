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
		unsigned int EndProfiling();
	private:
		std::string name;
		unsigned int startTime;
		std::vector<unsigned int> times;
		bool isProfiling;
	};
}

#endif //!PROFILER_H