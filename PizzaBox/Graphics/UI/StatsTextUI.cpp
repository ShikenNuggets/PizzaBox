#include "StatsTextUI.h"

#include <sstream>
#include <iomanip>

#include "../../Tools/EngineStats.h"

using namespace PizzaBox;

StatsTextUI::StatsTextUI(std::string name_, const Rect& rect_, std::string fontName_, Color color_) : TextUI(name_, rect_, "FPS: 0.00", fontName_, color_, nullptr){
}

StatsTextUI::~StatsTextUI(){
}

void StatsTextUI::Render(){
	std::stringstream fpsStream;
	fpsStream << std::fixed << std::setprecision(2) << EngineStats::GetFloat("Average FPS");

	std::stringstream aftStream;
	aftStream << std::fixed << std::setprecision(2) << EngineStats::GetFloat("Average Frame Time");

	SetText("FPS: " + fpsStream.str() + " (" + aftStream.str() + " ms)");
	TextUI::Render();
}