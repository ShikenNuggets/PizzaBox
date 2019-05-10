#ifndef RESOURCE_PARSER_H
#define RESOURCE_PARSER_H

#include <map>
#include <string>

namespace PizzaBox{
	class Shader; //Forward declaration
	class Resource;

	struct ParsedResources{
		std::map<std::string, Resource*> resources;
		std::map<std::string, Resource*> permanentResources;
	};

	class ResourceParser{
	public:
		static ParsedResources ParseEngineResources();
		static ParsedResources ParseGameResources();

	private:
		static class Shader* ParseShader(const std::string& entry_); 
		 
		//Delete unwanted compiler generated constructors, destructors and assignment operators
		ResourceParser() = delete;
		ResourceParser(const ResourceParser&) = delete;
		ResourceParser(ResourceParser&&) = delete;
		ResourceParser& operator=(const ResourceParser&) = delete;
		ResourceParser& operator=(ResourceParser&&) = delete;
		~ResourceParser() = delete; 
	};
}

#endif //!RESOURCE_PARSER_H