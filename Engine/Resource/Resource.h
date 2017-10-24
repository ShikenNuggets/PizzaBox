#ifndef RESOURCE_H
#define RESOURCE_H

namespace Vault {
	typedef enum
	{
		RESOURCE_NULL = 0,
		RESOURCE_GRAPHIC = 1,
		RESOURCE_MOVIE = 2,
		RESOURCE_AUDIO = 3,
		RESOURCE_TEXT = 4,
	}RESOURCE_TYPE;


	class Resource {
	public:
		Resource() :type(RESOURCE_NULL) {}
		~Resource() {}
		virtual void Load() = 0;
		virtual void Unload() = 0;

		void SetFilename(std::string filename_) { filename = filename_; }
		std::string GetFilename() const { return filename; }

		void SetResourceType(RESOURCE_TYPE type_) { type = type_; }
		RESOURCE_TYPE GetResourceType() const { return type; }


	protected:
		std::string filename;
		RESOURCE_TYPE type;
	private:
	};
}

#endif //!RESOURCE_H
