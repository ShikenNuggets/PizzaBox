#ifndef TRANSITION_HANDLER_H
#define TRANSITION_HANDLER_H

#include "AnimClip.h"
#include "Transition.h"

namespace PizzaBox{
	class TransitionHandler{
	public:
		TransitionHandler(const Transition& transition_, float startTime_) : transition(transition_), startTime(startTime_), currentPosNode(nullptr), currentRotNode(nullptr), currentScaleNode(nullptr){}
		
		inline std::string StartClip() const{ return transition.GetStartClip(); }
		inline std::string EndClip() const{ return transition.GetEndClip(); }
		inline float Duration() const{ return transition.GetDuration(); }
		inline float StartTime() const{ return startTime; }

		PosNode* currentPosNode;
		RotNode* currentRotNode;
		ScaleNode* currentScaleNode;

	private:
		Transition transition;
		float startTime;
	};
}

#endif //!TRANSITION_HANDLER_H