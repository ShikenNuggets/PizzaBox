#ifndef KEY_FRAME_H
#define KEY_FRAME_H

namespace PizzaBox{
	template <class T>
	struct KeyFrame{
		KeyFrame(float time_, const T& value_) : time(time_), value(value_){
		}

		float time;
		T value;
	};
}

#endif //!KEY_FRAME_H