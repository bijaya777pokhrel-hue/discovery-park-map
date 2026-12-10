// MapData.cpp
// Developer map editing: rooms, connections, and developer-only access.

#include "MapData.h"
#include <algorithm>
#include <cctype>
#include <fstream>

using namespace std;

// ---------- MapData ----------

string MapData::Normalize(const string& input){
	string out;
	for(char c : input){
		if(!isspace((unsigned char)c)){ out += (char)toupper((unsigned char)c); }
	}
	return out;
}

bool MapData::ValidName(const string& name){
	if(name.empty() || name.size() > 20){ return false; }
	for(char c : name){
		if(!isalnum((unsigned char)c) && c != '-' && c != '.' && c != '_'){ return false; }
	}
	return true;
}

bool MapData::Load(const string& roomFile, const string& dataFile){
	names.clear();
	edges.clear();
	ifstream rooms(roomFile);
	if(!rooms){ return false; }
	int number;
	string name;
	while(rooms >> number >> name){
		if(number < 1){ continue; }
		if((int)names.size() < number){ names.resize(number); }
		names[number - 1] = name;
	}
	ifstream data(dataFile);
	if(!data){ return false; }
	int a, b, d;
	while(data >> a >> b >> d){
		edges.push_back({a, b, d});
	}
	return true;
}

bool MapData::Save(const string& roomFile, const string& dataFile) const {
	ofstream rooms(roomFile);
	ofstream data(dataFile);
	if(!rooms || !data){ return false; }
	for(size_t i = 0; i < names.size(); i++){
		rooms << i + 1 << " " << names[i] << "\n";
	}
	for(const Edge& e : edges){
		data << e.a << " " << e.b << " " << e.distance << "\n";
	}
	return true;
}

int MapData::RoomCount() const { return (int)names.size(); }

int MapData::IndexOf(const string& name) const {
	string n = Normalize(name);
	for(size_t i = 0; i < names.size(); i++){
		if(names[i] == n){ return (int)i; }
	}
	return -1;
}

bool MapData::HasRoom(const string& name) const { return IndexOf(name) != -1; }

vector<string> MapData::Rooms() const { return names; }

vector<Connection> MapData::ConnectionsOf(const string& room) const {
	vector<Connection> out;
	int r = IndexOf(room);
	if(r == -1){ return out; }
	for(const Edge& e : edges){
		if(e.a == r){ out.push_back({names[r], names[e.b], e.distance}); }
		else if(e.b == r){ out.push_back({names[r], names[e.a], e.distance}); }
	}
	return out;
}

int MapData::DistanceBetween(const string& a, const string& b) const {
	int x = IndexOf(a), y = IndexOf(b);
	if(x == -1 || y == -1){ return -1; }
	for(const Edge& e : edges){
		if((e.a == x && e.b == y) || (e.a == y && e.b == x)){ return e.distance; }
	}
	return -1;
}

EditResult MapData::AddRoom(const string& name){
	string n = Normalize(name);
	if(!ValidName(n)){ return {false, "Room name must be 1-20 letters, digits, - . or _"}; }
	if(HasRoom(n)){ return {false, n + " already exists"}; }
	names.push_back(n);
	return {true, "Added " + n + " as room " + to_string(names.size())};
}

EditResult MapData::RenameRoom(const string& oldName, const string& newName){
	int r = IndexOf(oldName);
	string n = Normalize(newName);
	if(r == -1){ return {false, Normalize(oldName) + " was not found"}; }
	if(!ValidName(n)){ return {false, "Room name must be 1-20 letters, digits, - . or _"}; }
	if(HasRoom(n)){ return {false, n + " already exists"}; }
	string old = names[r];
	names[r] = n;
	return {true, "Renamed " + old + " to " + n};
}

EditResult MapData::SetConnection(const string& a, const string& b, int distance){
	int x = IndexOf(a), y = IndexOf(b);
	if(x == -1){ return {false, Normalize(a) + " was not found"}; }
	if(y == -1){ return {false, Normalize(b) + " was not found"}; }
	if(x == y){ return {false, "A room can't connect to itself"}; }
	if(distance <= 0){ return {false, "Distance must be more than 0"}; }
	for(Edge& e : edges){
		if((e.a == x && e.b == y) || (e.a == y && e.b == x)){
			e.distance = distance;
			return {true, "Updated " + names[x] + " - " + names[y] + " to " + to_string(distance)};
		}
	}
	edges.push_back({x, y, distance});
	return {true, "Connected " + names[x] + " - " + names[y] + " (" + to_string(distance) + ")"};
}

EditResult MapData::RemoveConnection(const string& a, const string& b){
	int x = IndexOf(a), y = IndexOf(b);
	if(x == -1 || y == -1){ return {false, "Both rooms must exist"}; }
	for(size_t i = 0; i < edges.size(); i++){
		const Edge& e = edges[i];
		if((e.a == x && e.b == y) || (e.a == y && e.b == x)){
			edges.erase(edges.begin() + i);
			return {true, "Removed " + names[x] + " - " + names[y]};
		}
	}
	return {false, "No connection between " + names[x] + " and " + names[y]};
}

// ---------- DevAccess ----------

DevAccess::DevAccess(const string& developerPin)
	: pin(developerPin), developer(false), failed(0) {}

bool DevAccess::Login(const string& tryPin){
	if(!pin.empty() && tryPin == pin){
		developer = true;
		failed = 0;
		return true;
	}
	developer = false;
	failed++;
	return false;
}

void DevAccess::Logout(){ developer = false; }
bool DevAccess::IsDeveloper() const { return developer; }
int DevAccess::FailedTries() const { return failed; }

// ---------- Editor ----------

Editor::Editor(MapData& d, DevAccess& a) : data(d), access(a) {}

EditResult Editor::Denied() const {
	return {false, "Only developers can edit the map. Log in with the developer PIN first."};
}

EditResult Editor::AddRoom(const string& name){
	if(!access.IsDeveloper()){ return Denied(); }
	return data.AddRoom(name);
}

EditResult Editor::RenameRoom(const string& o, const string& n){
	if(!access.IsDeveloper()){ return Denied(); }
	return data.RenameRoom(o, n);
}

EditResult Editor::SetConnection(const string& a, const string& b, int d){
	if(!access.IsDeveloper()){ return Denied(); }
	return data.SetConnection(a, b, d);
}

EditResult Editor::RemoveConnection(const string& a, const string& b){
	if(!access.IsDeveloper()){ return Denied(); }
	return data.RemoveConnection(a, b);
}

EditResult Editor::Save(const string& roomFile, const string& dataFile){
	if(!access.IsDeveloper()){ return Denied(); }
	if(!data.Save(roomFile, dataFile)){ return {false, "Could not write the map files"}; }
	return {true, "Saved"};
}
