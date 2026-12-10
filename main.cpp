#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include <vector>
#include <algorithm>
#include "AdjMatrix.h"
#include "RoomValidator.h"
#include "PathDisplay.h"

using namespace std;

// AdjMatrix reports "no hallway between these rooms" as the largest int.
const int NO_PATH = numeric_limits<int>::max();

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

// Reads roomListNumbered.txt once. names[n] is the room with number n
// (numbers start at 1); numbers missing from the file stay "?".
vector<string> loadRoomNames(const string& fileName){
	vector<string> names;
	ifstream roomList(fileName);
	int index;
	string name;
	while(roomList >> index >> name){
		if(index < 0){ continue; }
		if(index >= (int)names.size()){ names.resize(index + 1, "?"); }
		names[index] = name;
	}
	return names;
}

// Looks up a room name by its number in roomListNumbered.txt.
string roomName(const vector<string>& names, int roomIndex){
	if(roomIndex < 0 || roomIndex >= (int)names.size()){ return "?"; }
	return names[roomIndex];
}


int main(){
	RoomValidator validator;
	if(!validator.LoadRooms("roomListNumbered.txt")){
		PathDisplay::ShowError("Could not open roomListNumbered.txt");
		return 1;
	}
	vector<string> names = loadRoomNames("roomListNumbered.txt");

	// Read the hallway connections first, so the graph is as big as the data
	// (rooms added with the MapEditor are routed too). At least 10 rooms.
	// Graph nodes count from 0; room numbers in roomListNumbered.txt count from 1.
	ifstream in("data.txt");
	if(!in){
		PathDisplay::ShowError("Could not open data.txt");
		return 1;
	}
	vector<int> starts, ends, lengths;
	int SIZE = 10;
	int pStart, pEnd, pDistance;
	while(in >> pStart >> pEnd >> pDistance){
		// Dijkstra's algorithm needs non-negative distances and valid nodes.
		if(pStart < 0 || pEnd < 0 || pDistance < 0){
			PathDisplay::ShowError("Skipping bad line in data.txt: "
				+ to_string(pStart) + " " + to_string(pEnd) + " " + to_string(pDistance));
			continue;
		}
		starts.push_back(pStart);
		ends.push_back(pEnd);
		lengths.push_back(pDistance);
		SIZE = max(SIZE, max(pStart, pEnd) + 1);
	}
	in.close();

	AdjMatrix matrix(SIZE);
	for(size_t e = 0; e < starts.size(); e++){
		matrix.SetDistance(starts[e], ends[e], lengths[e]);
	}

	int start = findRoom(validator, "Start", SIZE);
	if(start == -1){ return 1; }

	int end = findRoom(validator, "End", SIZE);
	if(end == -1){ return 1; }

	if(start == end){
		PathDisplay::ShowRoute({roomName(names, start)}, 0);
		return 0;
	}

	int source = start - 1;   // room number -> graph node
	int target = end - 1;

	// Dijkstra's algorithm.
	// distance[v]: shortest known distance from source to v (NO_PATH = not reached yet)
	// previous[v]: the node just before v on that shortest path (-1 = none)
	// explored[v]: true once v's shortest distance is final
	vector<int> distance(SIZE, NO_PATH);
	vector<int> previous(SIZE, -1);
	vector<bool> explored(SIZE, false);
	distance[source] = 0;

	for(int step = 0; step < SIZE; step++){
		// Pick the closest node that is reached but not yet explored.
		int current = -1;
		for(int v = 0; v < SIZE; v++){
			if(!explored[v] && distance[v] != NO_PATH
			   && (current == -1 || distance[v] < distance[current])){
				current = v;
			}
		}
		// FIX: stop when nothing reachable is left, instead of falling back to
		// an unreached node whose distance is NO_PATH (that overflowed before).
		if(current == -1){ break; }
		explored[current] = true;
		if(current == target){ break; }   // shortest path to the end room is final

		// Relax every hallway leaving the current node.
		for(int v = 0; v < SIZE; v++){
			if(explored[v]){ continue; }
			int edge = matrix.GetDistance(current, v);
			// FIX: check for "no hallway" BEFORE adding, so the sum never overflows.
			if(edge == NO_PATH || edge < 0){ continue; }
			if(edge > NO_PATH - distance[current]){ continue; }
			int altPathDistance = distance[current] + edge;
			if(altPathDistance < distance[v]){
				distance[v] = altPathDistance;
				previous[v] = current;
			}
		}
	}

	if(distance[target] == NO_PATH){
		PathDisplay::ShowError(roomName(names, end) + " cannot be reached from this start room yet.");
		return 0;
	}

	// Walk back from the end room using previous[], then flip to start -> end.
	// FIX: stop at the start node itself, so a hallway of distance 0 cannot
	// end the walk early.
	vector<string> route;
	for(int v = target; v != -1; v = previous[v]){
		route.push_back(roomName(names, v + 1));
		if(v == source){ break; }
	}
	reverse(route.begin(), route.end());

	// Room names in order from start to end, shown as a red route line.
	PathDisplay::ShowRoute(route, distance[target]);

	// Save the route so the map window (MapView) can draw it as a red line.
	ofstream routeFile("route.txt");
	if(!routeFile){
		PathDisplay::ShowError("Could not write route.txt, so MapView cannot show this route.");
		return 0;
	}
	for(size_t r = 0; r < route.size(); r++){
		routeFile << route[r] << (r + 1 < route.size() ? " " : "\n");
	}
	cout << "Route saved for the map: press R in MapView to show it." << endl;
	return 0;
}