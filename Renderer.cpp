#include "Renderer.h"
#include "natives.h"
namespace Renderer {
void Rect(float x,float y,float w,float h,int r,int g,int b,int a) {
    GRAPHICS::DRAW_RECT(x,y,w,h,r,g,b,a,false);
}
}
