// test_mapcontrols.cpp
// Tests for the map view controls: ZoomMap, MousePanning, FloorToggle, ViewPhoto.
// (Production Plan: "Test zoom/pan/floor toggle")
//
// These classes don't need SFML, so this runs anywhere:
//   make MapControlsTest && ./MapControlsTest

#include "zoommap.h"
#include "mousepanning.h"
#include "floortoggle.h"
#include "viewphoto.h"
#include <cmath>
#include <iostream>

using namespace std;

int passed = 0;
int failed = 0;

void Check(bool condition, const string& name){
	if(condition){ passed++; cout << "PASS  " << name << endl; }
	else         { failed++; cout << "FAIL  " << name << endl; }
}

bool Near(float a, float b){ return fabs(a - b) < 0.0001f; }

int main(){
	// ---- Zoom ----
	ZoomMap zoom;
	Check(Near(zoom.getZoom(), 0.3f), "zoom starts at 0.3");
	zoom.zoomIn();
	Check(Near(zoom.getZoom(), 0.33f), "zoom in multiplies by 1.1");
	zoom.zoomOut();
	Check(Near(zoom.getZoom(), 0.3f), "zoom out undoes zoom in");
	for(int i = 0; i < 100; i++){ zoom.zoomIn(); }
	Check(Near(zoom.getZoom(), 2.0f), "zoom in stops at max 2.0");
	for(int i = 0; i < 100; i++){ zoom.zoomOut(); }
	Check(Near(zoom.getZoom(), 0.15f), "zoom out stops at min 0.15");
	zoom.setZoom(5.0f);
	Check(Near(zoom.getZoom(), 2.0f), "setZoom above max is clamped");
	zoom.setZoom(-1.0f);
	Check(Near(zoom.getZoom(), 0.15f), "setZoom below min is clamped");

	// ---- Panning ----
	MousePanning pan;
	Check(pan.getOffX() == 0 && pan.getOffY() == 0, "pan starts at 0,0");
	pan.drag(50, 50);
	Check(pan.getOffX() == 0 && pan.getOffY() == 0, "moving without clicking does not pan");
	pan.startDrag(100, 100);
	pan.drag(130, 80);
	Check(pan.getOffX() == 30 && pan.getOffY() == -20, "drag moves map by mouse distance");
	pan.drag(140, 90);
	Check(pan.getOffX() == 40 && pan.getOffY() == -10, "drag keeps adding up");
	pan.stopDrag();
	pan.drag(500, 500);
	Check(pan.getOffX() == 40 && pan.getOffY() == -10, "after release, mouse moves don't pan");
	pan.setOffset(-7, 12);
	Check(pan.getOffX() == -7 && pan.getOffY() == 12, "setOffset places the map");

	// ---- Floor toggle ----
	FloorToggle floors;
	Check(floors.getFloor() == 1, "starts on floor 1");
	floors.moveFloor();
	Check(floors.getFloor() == 2, "F key switches to floor 2");
	floors.moveFloor();
	Check(floors.getFloor() == 1, "F key switches back to floor 1");
	floors.setFloor(2);
	Check(floors.getFloor() == 2, "setFloor(2) works");
	floors.setFloor(3);
	Check(floors.getFloor() == 2, "floor 3 is ignored (only 2 floors)");
	floors.setFloor(0);
	Check(floors.getFloor() == 2, "floor 0 is ignored");

	// ---- Photo view and dismiss ----
	ViewPhoto viewer;
	Check(!viewer.isPhotoOpen(), "no photo open at start");
	viewer.displayPhoto("");
	Check(!viewer.isPhotoOpen(), "empty photo name does not open");
	viewer.displayPhoto("photos/floor1/A/C100_A-wing-hallway.jpg");
	Check(viewer.isPhotoOpen() && viewer.getPhoto() == "photos/floor1/A/C100_A-wing-hallway.jpg", "clicking a point opens its photo");
	viewer.closePhoto();
	Check(!viewer.isPhotoOpen() && viewer.getPhoto().empty(), "Esc or click closes the photo");

	cout << endl << passed << " passed, " << failed << " failed" << endl;
	return failed == 0 ? 0 : 1;
}
