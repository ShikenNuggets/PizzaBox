#ifndef PROFILER_H
#define PROFILER_H

#include <vector>

namespace Vault{
	class Profiler{
	public:
		explicit Profiler(std::string name_);
		~Profiler();

		bool IsProfiling();

		void StartProfiling();
		double EndProfiling();
	private:
		std::string name;
		long long startTime;
		std::vector<double> times; //In milliseconds
		bool isProfiling;
	};
}

#endif //!PROFILER_H