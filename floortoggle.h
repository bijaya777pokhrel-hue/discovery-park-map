/*Floor Toggle
* Isabella Pantoja 
* Task: Allow for the user to switch between floors*/
#ifndef FLOORTOGGLE_H
#define FLOORTOGGLE_H
class FloorToggle
{
    private:
        int currentFloor;
    public:
        FloorToggle();
        void moveFloor();
        void setFloor(int floor);
        int getFloor();
};
#endif