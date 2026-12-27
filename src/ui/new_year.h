#pragma once
#include "canvas.h"

namespace pm::newyear {
void burst(Canvas&,float x,float y,float radius,float phase,Color ink,int spokes=16,float turn=0);
void header(Canvas&,Rect gap,float entrance,bool dark);
void hover(Canvas&,Rect icon,Color ink,float age,float retreat,float room);
void loading(Canvas&,Rect,Color ink,double time,size_t order,bool reduced);
#if YADA_FULL
void sky(Canvas&,Rect,float pull,float elapsed,float fade);
#endif
}
