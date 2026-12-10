#include <iostream>
#include <limits>
#include "AdjMatrix.h"
#include "miniVector.h"
#include <fstream>
#include <string>
#include <vector>
#include "RoomValidator.h"
#include "PathDisplay.h"

using namespace std;

// Asks for a room until the user types one that is valid and has route data.
// Uses RoomValidator, so typos get a red X and "Did you mean" suggestions.
// Returns -1 if input ends (for example, end of a test file).
int findRoom(const RoomValidator& validator, const string& label, int maxIndex){
	string userRoom;
	while(true){
		cout << "Enter " << label << " Room: ";
		if(!getline(cin, userRoom)){ return -1; }
		RoomCheck check = validator.CheckRoom(userRoom);
		if(!check.valid){
			PathDisplay::ShowError(label + ": " + check.message);
			continue;
		}
		if(check.index > maxIndex){
			PathDisplay::ShowError(check.room + " is a real room, but route data for it has not been added yet.");
			continue;
		}
		return check.index;
	}
}

// Looks up a room name by its number in roomListNumbered.txt.
string roomName(int roomIndex){
	ifstream roomList("roomListNumbered.txt");
	int index;
	string name;
	while(roomList >> index >> name){
		if(index == roomIndex){ return name; }
	}
	return "?";
}


int main(){
	RoomValidator validator;
	if(!validator.LoadRooms("roomListNumbered.txt")){
		PathDisplay::ShowError("Could not open roomListNumbered.txt");
		return 1;
	}

	// Read the hallway connections first, so the graph is as big as the data
	// (rooms added with the MapEditor are routed too). At least 10 rooms.
	vector<int> starts, ends, lengths;
	int SIZE = 10;
	{
		ifstream in("data.txt");
		int pStart, pEnd, pDistance;
		while (in >> pStart >> pEnd >> pDistance){
			starts.push_back(pStart);
			ends.push_back(pEnd);
			lengths.push_back(pDistance);
			if(pStart + 1 > SIZE){ SIZE = pStart + 1; }
			if(pEnd + 1 > SIZE){ SIZE = pEnd + 1; }
		}
	}
	AdjMatrix matrix(SIZE);
	for(size_t e = 0; e < starts.size(); e++){
		matrix.SetDistance(starts[e], ends[e], lengths[e]);
	}

	int distance[SIZE+1];
	int previous[SIZE];
	int explored[SIZE];
	intVector unexplored;

	for(int i = 0; i < SIZE; i++){
		distance[i] = numeric_limits<int>::max();
		previous[i] = -1;
	}
	distance[SIZE] = numeric_limits<int>::max();

	int start = findRoom(validator, "Start", SIZE);
	if(start == -1){ return 1; }

	int end = findRoom(validator, "End", SIZE);
	if(end == -1){ return 1; }

	if(start == end){
		PathDisplay::ShowRoute({roomName(start)}, 0);
		return 0;
	}

	start--;
	previous[start] = start;
	distance[start] = 0;
	int edgeweight, altPathDistance;
	int size = 0;

	while(size < SIZE){
		int nextStart = SIZE-1;
		explored[size] = start;
		unexplored.RemoveInt(start);
		size++;
		int compareVal = numeric_limits<int>::max();
		for(int i = 0; i < SIZE; i++){

			int currDistance = matrix.GetDistance(start, i);
			if(currDistance < numeric_limits<int>::max()){
				edgeweight = currDistance;
				altPathDistance = distance[start] + edgeweight;
				bool isExplored = false;
				for(int j = 0; j < size; j++){
					if(explored[j] == i){
						isExplored = true;
					}
				}

				bool isUnexplored = false;
				if(!isExplored){
					for(int j = 0; j < unexplored.GetSize(); j++){

						if(unexplored[j] == i){
							isUnexplored = true;
						}
					}
				}

				if(!isExplored and !isUnexplored){
					unexplored.AddInt(i);
				}

				if(altPathDistance < distance[i]){
					distance[i] = altPathDistance;
					previous[i] = start;
				}

				for(int j = 0; j < unexplored.GetSize(); j++){
					for(int k = 0; k < size; k++){
						int newDistance = matrix.GetDistance(unexplored[j], explored[k]) + distance[explored[k]];
						if((newDistance < compareVal) and (newDistance > 0)){
							compareVal = newDistance;
							nextStart = unexplored[j];
						}
					}
				}
			}
		}
		start = nextStart;
	}

	int stack[SIZE];
	int stackIndex;

	for(int i = 0; i < SIZE; i++){
		if(i+1 != end) { continue; }

		start = i;

		if( distance[i] == numeric_limits<int>::max() ){
			PathDisplay::ShowError(roomName(end) + " cannot be reached from this start room yet.");
		} else {
			stackIndex = 0;
			stack[stackIndex] = start;
			stackIndex++;
			while(distance[start] != 0){
				start = previous[start];
				stack[stackIndex] = start;
				stackIndex++;
			}

			// Room names in order from start to end, shown as a red route line.
			vector<string> route;
			for(int j = stackIndex-1; j > -1; j--){
				route.push_back(roomName(stack[j]+1));
			}
			PathDisplay::ShowRoute(route, distance[i]);

			// Save the route so the map window (MapView) can draw it as a red line.
			ofstream routeFile("route.txt");
			for(size_t r = 0; r < route.size(); r++){
				routeFile << route[r] << (r + 1 < route.size() ? " " : "\n");
			}
			cout << "Route saved for the map: press R in MapView to show it." << endl;
		}
	}
	return 0;
}
