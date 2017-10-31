#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <map>
#include "Resource.h"

namespace Vault{
	struct Profile {
		Resource* source;
		unsigned int count;
		bool isPerm;

		Profile(Resource* re, bool perm) : source(re), count(0), isPerm(perm) { }
		~Profile(){ 
			if (source != nullptr) {
				//delete source;
				source = nullptr;
			}
		}
	};
	
	class ResourceManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void AddResource(std::string resourceName, Resource* egg);
		static void AddPermanentResource(std::string resourceName, Resource* egg);
		static void UnloadResource(std::string resourceName);

		template <class T> static T* LoadResource(std::string resourceName) {
			T* source = nullptr;
			auto look = resources.find(resourceName);
			//check if its not in the map
			if (look == resources.end()) {
				//Debug::LogWarning(resourceName + " not in memory");
				return nullptr;
			}
			source = dynamic_cast<T*>(look->second.source);
			// if it works return it
			if (source != nullptr) {
				if (look->second.count == 0) {
					look->second.source->Load();
				}
				look->second.count++;
				return source;
			}
			return nullptr;
		}
		
	private:
		static std::map<std::string, Profile> resources;

		ResourceManager() = delete;
		ResourceManager(const ResourceManager&) = delete;
		ResourceManager(ResourceManager&&) = delete;
		ResourceManager& operator=(const ResourceManager&) = delete;
		ResourceManager& operator=(ResourceManager&&) = delete;
		~ResourceManager() = delete;
	};

}

#endif //!RESOURCE_MANAGER_H
