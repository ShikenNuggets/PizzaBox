#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include <vector>
#include <string>
#include <map>

namespace PizzaBox{
	class FileSystem{
	public:
		enum class WriteType{
			append,
			clear,
			overwrite
		};

		static bool Initialize();
		static void Destroy();

		static std::vector<std::string> ReadFile(std::string file_);
		static void WriteToFile(std::string file_, std::string content_, WriteType type_ = WriteType::append);

		static std::map<std::string, std::string> ReadRecords(std::string file_);
		static void WriteRecords(std::string file_, std::map<std::string, std::string> records_, WriteType type_ = WriteType::clear);
	};
}

#endif FILE_SYSTEM_H