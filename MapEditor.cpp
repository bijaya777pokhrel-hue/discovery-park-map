// MapEditor.cpp
// Developer map editor (SRS FR4). Anyone can look up rooms and connections;
// only a developer who enters the PIN in dev_pin.txt can change them.
//
// Build:  make MapEditor
// Setup:  put a PIN in dev_pin.txt (this file is not uploaded to GitHub), e.g.
//         echo 3444 > dev_pin.txt
// Run:    ./MapEditor

#include "MapData.h"
#include "PathDisplay.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

const string ROOMS = "roomListNumbered.txt";
const string DATA = "data.txt";
const int MAX_TRIES = 3;

string Ask(const string& prompt){
	cout << prompt;
	string line;
	if(!getline(cin, line)){ return "\x04"; }
	return line;
}

void Show(const EditResult& r){
	if(r.ok){ cout << r.message << endl; }
	else    { PathDisplay::ShowError(r.message); }
}

void ShowConnections(const MapData& map, const string& room){
	if(!map.HasRoom(room)){
		PathDisplay::ShowError(MapData::Normalize(room) + " was not found");
		return;
	}
	vector<Connection> list = map.ConnectionsOf(room);
	cout << MapData::Normalize(room) << " has " << list.size() << " connection(s)" << endl;
	for(const Connection& c : list){
		cout << "  --> " << c.to << "  distance " << c.distance << endl;
	}
}

int main(){
	MapData map;
	if(!map.Load(ROOMS, DATA)){
		PathDisplay::ShowError("Could not open " + ROOMS + " or " + DATA);
		return 1;
	}

	string pin;
	ifstream pinFile("dev_pin.txt");
	getline(pinFile, pin);
	DevAccess access(pin);
	Editor editor(map, access);
	bool changed = false;

	cout << "Discovery Park Map Editor (" << map.RoomCount() << " rooms)" << endl;

	while(true){
		cout << endl << (access.IsDeveloper() ? "[developer]" : "[viewer]") << endl;
		cout << "1 Show a room's connections" << endl;
		cout << "2 Log in as developer" << endl;
		cout << "3 Add a room" << endl;
		cout << "4 Rename a room" << endl;
		cout << "5 Add or change a connection" << endl;
		cout << "6 Remove a connection" << endl;
		cout << "7 Save" << endl;
		cout << "0 Quit" << endl;
		string choice = Ask("Choose: ");
		if(choice == "\x04" || choice == "0"){
			if(changed){ cout << "Note: unsaved changes were not written." << endl; }
			break;
		}

		if(choice == "1"){
			ShowConnections(map, Ask("Room: "));
		} else if(choice == "2"){
			if(pin.empty()){
				PathDisplay::ShowError("No developer PIN set up. Create dev_pin.txt first.");
			} else if(access.FailedTries() >= MAX_TRIES){
				PathDisplay::ShowError("Too many wrong PINs. Restart the editor to try again.");
			} else if(access.Login(Ask("Developer PIN: "))){
				cout << "Logged in as developer." << endl;
			} else {
				PathDisplay::ShowError("Wrong PIN.");
			}
		} else if(choice == "3"){
			EditResult r = editor.AddRoom(Ask("New room name: "));
			Show(r); changed = changed || r.ok;
		} else if(choice == "4"){
			string oldName = Ask("Room to rename: ");
			EditResult r = editor.RenameRoom(oldName, Ask("New name: "));
			Show(r); changed = changed || r.ok;
		} else if(choice == "5"){
			string a = Ask("From room: ");
			string b = Ask("To room: ");
			int d = 0;
			try { d = stoi(Ask("Distance: ")); } catch(...) { d = 0; }
			EditResult r = editor.SetConnection(a, b, d);
			Show(r); changed = changed || r.ok;
		} else if(choice == "6"){
			string a = Ask("From room: ");
			EditResult r = editor.RemoveConnection(a, Ask("To room: "));
			Show(r); changed = changed || r.ok;
		} else if(choice == "7"){
			EditResult r = editor.Save(ROOMS, DATA);
			Show(r);
			if(r.ok){ changed = false; }
		} else {
			PathDisplay::ShowError("Choose a number from the menu.");
		}
	}
	return 0;
}
