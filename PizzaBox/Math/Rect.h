#ifndef RECT_H
#define RECT_H

namespace PizzaBox{
	struct Rect{
		float x;
		float y;
		float w;
		float h;
		
		Rect() : x(0.0f), y(0.0f), w(0.0f), h(0.0f) {};
		Rect(float x_, float y_, float w_, float h_) : x(x_), y(y_), w(w_), h(h_) {};
	};
}

#endif //!RECT_H