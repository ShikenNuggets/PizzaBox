#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <map>

namespace PizzaBox{
	template <class T>
	struct ConfigSetting{
		ConfigSetting(T value_) : value(value_){}

		T value;
	};

	class Config{
	public:
		static bool Initialize();
		static void Destroy();

		static int GetInt(std::string config_);
		static bool GetBool(std::string config_);
		static float GetFloat(std::string config_);
		static void SetInt(std::string config_, int value_);
		static void SetBool(std::string config_, bool value_);
		static void SetFloat(std::string config_, float value_);

	private:
		static std::map<std::string, ConfigSetting<int>> ints;
		static std::map<std::string, ConfigSetting<bool>> bools;
		static std::map<std::string, ConfigSetting<float>> floats;

		static void SetDefaults();
		static void ReadINI();
		static void WriteINI();

		static void AddConfig(std::string key_, int value_);
		static void AddConfig(std::string key_, bool value_);
		static void AddConfig(std::string key_, float value_);
	};
}

#endif //!CONFIG_H