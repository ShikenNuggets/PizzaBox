#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <map>

#include "Resource.h"

namespace Vault{
	struct ResourceProfile{
		Resource* resourcePtr;
		unsigned int loadCount;
		bool isPermanent;

		ResourceProfile(Resource* resource_, const bool permanent_) : resourcePtr(resource_), loadCount(0), isPermanent(permanent_){}

		~ResourceProfile(){ 
			if(resourcePtr != nullptr){
				resourcePtr->Unload();
				delete resourcePtr;
				resourcePtr = nullptr;
			}
		}
	};
	
	class ResourceManager{
	public:
		static bool Initialize();
		static void Destroy();

		static void AddResource(const std::string resourceName_, Resource* resource_);
		static void AddPermanentResource(const std::string resourceName_, Resource* resource_);

		template <class T> static T* LoadResource(const std::string resourceName_){
			//Check if the resource is in the map
			auto search = resources.find(resourceName_);

			//This assertion will trigger if this resource name is invalid
			_ASSERT(search != resources.end());

			//This is just so we don't have to reference the iterator to get the ResourceProfile
			ResourceProfile* profile = search->second;

			//Convert the resource to a T*
			T* source = dynamic_cast<T*>(profile->resourcePtr);
			//If the conversion fails then the resource name doesn't match the resource type, and this assertion will trigger
			_ASSERT(source != nullptr);

			if(profile->loadCount == 0){
				//Load the resource if it hasn't already been loaded
				if(profile->resourcePtr->Load() == false){
					Debug::Log("Resource couldn't be loaded!", __FILE__, __LINE__);
					return nullptr;
				}
			}

			profile->loadCount++;
			return source;
		}
		
		static void UnloadResource(const std::string resourceName_);

	private:
		static std::map<const std::string, ResourceProfile*> resources;

		//Delete unwanted compiler generated constructors, assignment operators and destructors
		ResourceManager() = delete;
		ResourceManager(const ResourceManager&) = delete;
		ResourceManager(ResourceManager&&) = delete;
		ResourceManager& operator=(const ResourceManager&) = delete;
		ResourceManager& operator=(ResourceManager&&) = delete;
		~ResourceManager() = delete;
	};

}

#endif //!RESOURCE_MANAGER_H
