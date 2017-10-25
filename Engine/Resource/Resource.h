#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>

namespace Vault{
	class Resource{
	public:
		Resource(){}
		virtual ~Resource(){}

		virtual void Load() = 0;
		virtual void Unload() = 0;
	protected:
		std::string fileName;
	};
}

#endif //!RESOURCE_H