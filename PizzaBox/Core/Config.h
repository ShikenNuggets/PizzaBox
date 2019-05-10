#ifndef CONFIG_H
#define CONFIG_H

#include <map>
#include <string>
#include <vector>

namespace PizzaBox{
	struct ConfigSection{
		std::map<std::string, int> ints;
		std::map<std::string, bool> bools;
		std::map<std::string, float> floats;
		std::map<std::string, std::string> strings;
	};

	struct ConfigFile{
		ConfigFile(const std::string& fileName_) : fileName(fileName_){}

		std::string fileName;
		std::map<std::string, ConfigSection> sections;
	};

	class Config{
	public:
		static void Initialize();
		static void Destroy();

		static int GetInt(const std::string& config_);
		static bool GetBool(const std::string& config_);
		static float GetFloat(const std::string& config_);
		static std::string GetString(const std::string& config_);
		static void SetInt(const std::string& config_, int value_);
		static void SetBool(const std::string& config_, bool value_);
		static void SetFloat(const std::string& config_, float value_);
		static void SetString(const std::string& config_, const std::string& value_);

		static bool SettingExists(const std::string& config_);

		//Delete unwanted compiler-generated constructors and assignment operators
		Config(const Config&) = delete;
		Config(Config&&) = delete;
		Config& operator=(const Config&) = delete;
		Config& operator=(Config&&) = delete;

	private:
		Config();

		static Config* instance;

		std::vector<ConfigFile> files;

		void SetDefaults();
		void ReadINI(std::string file_);
		void WriteINI(std::string file_);

		void CreateConfigFile(const std::string& file_);
		void CreateConfigSection(const std::string& file_, const std::string& section);
		void AddConfig(const std::string& file_, const std::string& section_, const std::string& key_, int value_);
		void AddConfig(const std::string& file_, const std::string& section_, const std::string& key_, bool value_);
		void AddConfig(const std::string& file_, const std::string& section_, const std::string& key_, float value_);
		void AddConfig(const std::string& file_, const std::string& section_, const std::string& key_, const std::string& value_);
	};
}

#endif //!CONFIG_H