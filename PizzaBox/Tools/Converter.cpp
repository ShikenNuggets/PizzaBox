#include "Converter.h"

#include <rttr/registration.h>

#include "Math/Euler.h"
#include "Math/Vector.h"

using namespace PizzaBox;

bool Converter::RegisterConverterFunctions(){
	//Everything we pass to Lua is a pointer, which cannot be implicitly converted to their respective objects
	rttr::type::get<Vector3>().register_converter_func(PointerToValue<Vector3>);
	rttr::type::get<Euler>().register_converter_func(PointerToValue<Euler>);

	return true;
}