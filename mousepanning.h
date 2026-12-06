//mousepanning.h
//Author Isabella Pantoja
// Task: Implement click and drag panning

#ifndef MOUSEPANNING_H
#define MOUSEPANNING_H
class MousePanning{
    private:
        bool isDrag;
        int mX;
        int mY;
        int offX;
        int offY;
    public:
        MousePanning();
        void startDrag(int x, int y);
        void drag(int x, int y);
        void stopDrag();
        int getOffX();
        int getOffY();
        void setOffset(int x, int y);
};
#endif