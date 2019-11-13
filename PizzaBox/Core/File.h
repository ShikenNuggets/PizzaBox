#ifndef FILE_H
#define FILE_H

#include <future>
#include <map>
#include <string>
#include <vector>

namespace PizzaBox{
	class File{
	public:
		explicit File(const std::string& path_);

		std::vector<std::string> GetContents();
		std::map<std::string, std::map<std::string, std::string>> GetAsRecords();
		std::string ToString();

	private:
		std::string path;
		std::vector<std::string> contents;
		std::future<std::vector<std::string>> future;
	};
}

#endif //!FILE_H