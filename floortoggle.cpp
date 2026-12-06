/*Floor Toggle logic
* Isabella Pantoja
Task: Implement floor toggle logic to switch between floors*/
#include "floortoggle.h"

//Set the initial location on floor 1
FloorToggle::FloorToggle()
{
    currentFloor = 1;
}
//allow to switch betweeen the two floors
void FloorToggle::moveFloor()
{
    if (currentFloor == 1)
    {
        currentFloor = 2;
    } 
    else 
    {
        currentFloor = 1;
    }
}
// set the floor limit to the 2 floors
void FloorToggle::setFloor(int floor)
{
    if (floor == 1 || floor == 2)
    {
        currentFloor = floor;
    }
}
//returns the current floor
int FloorToggle::getFloor()
{
    return currentFloor;
}