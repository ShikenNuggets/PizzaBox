#ifndef FONT_ENGINE_H
#define FONT_ENGINE_H

#include <map>

#include "FontCharacter.h"

//Forward declaration
typedef struct FT_LibraryRec_* FT_Library;

namespace PizzaBox{
	class FontEngine{
	public:
		static void Initialize();
		static void Destroy();

		static std::map<char, FontCharacter> LoadFont(const std::string& fontPath_);

		//Delete unwanted compiler generated constructors and assignment operators
		FontEngine(const FontEngine&) = delete;
		FontEngine(FontEngine&&) = delete;
		FontEngine& operator=(const FontEngine&) = delete;
		FontEngine& operator=(FontEngine&&) = delete;

	private:
		FontEngine();
		~FontEngine();

		static FontEngine* instance;

		FT_Library ftLib;
	};
}

#endif //!FONT_ENGINE_H