//mousepanning.cpp
//Author: Isabella Pantoja
//Task: implement click and drag panning
#include "mousepanning.h"
//set variables at initial values
MousePanning::MousePanning() {
    isDrag = false;
    mX = 0;
    mY = 0;
    offX = 0;
    offY = 0;
}
//when mouse is clicked it starts the drag initialization and records where mouse is on screen
void MousePanning::startDrag(int x, int y){
    isDrag = true;
    mX = x;
    mY = y;
}
//the drag call is to calculate where the x and y coordinates are 
void MousePanning::drag(int x, int y) {
    if (isDrag) {
        offX += x - mX;
        offY += y - mY;
        mX = x;
        mY = y;
    }
}
//stops recording mouse when not clicked
void MousePanning::stopDrag() {
    isDrag = false;
}
//records the calculated x coordinate from the drag function
int MousePanning::getOffX() {
    return offX;
}
//records the calculated y  coordinate from the drag function
int MousePanning::getOffY() {
    return offY;
}
void MousePanning::setOffset(int x, int y)
{
    offX = x;
    offY = y;
}