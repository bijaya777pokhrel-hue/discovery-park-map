// test_mapeditor.cpp
// Tests for the developer map editor (Production Plan: "Test developer CRUD + permissions").
// Works on copies of the data files in /tmp, so the real map is never changed.
//
//   make MapEditorTest && ./MapEditorTest

#include "MapData.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

int passed = 0;
int failed = 0;

void Check(bool condition, const string& name){
	if(condition){ passed++; cout << "PASS  " << name << endl; }
	else         { failed++; cout << "FAIL  " << name << endl; }
}

int main(){
	const string rooms = "/tmp/dp_test_rooms.txt";
	const string data = "/tmp/dp_test_data.txt";
	{
		ofstream r(rooms);
		r << "1 A100\n2 A101\n3 A101A\n";
		ofstream d(data);
		d << "0 1 2\n1 2 3\n";
	}

	MapData map;
	Check(map.Load(rooms, data), "loads room and connection files");
	Check(map.RoomCount() == 3, "reads 3 rooms");
	Check(map.DistanceBetween("A100", "A101") == 2, "reads A100 - A101 distance 2");
	Check(map.DistanceBetween("a101", " a100 ") == 2, "connections work both ways, any case");
	Check(map.DistanceBetween("A100", "A101A") == -1, "no connection gives -1");

	// ---- Permissions ----
	DevAccess access("3444");
	Editor editor(map, access);
	Check(!access.IsDeveloper(), "starts as a viewer");
	Check(!editor.AddRoom("B200").ok, "viewer can't add a room");
	Check(!editor.SetConnection("A100", "A101A", 9).ok, "viewer can't add a connection");
	Check(!editor.RenameRoom("A100", "Z1").ok, "viewer can't rename a room");
	Check(!editor.RemoveConnection("A100", "A101").ok, "viewer can't remove a connection");
	Check(!editor.Save(rooms, data).ok, "viewer can't save");
	Check(map.RoomCount() == 3 && map.DistanceBetween("A100", "A101") == 2, "refused edits changed nothing");
	Check(!access.Login("1234"), "wrong PIN is refused");
	Check(access.FailedTries() == 1, "wrong PIN is counted");
	Check(!DevAccess("").Login(""), "empty PIN never logs in");
	Check(access.Login("3444") && access.IsDeveloper(), "right PIN logs in as developer");

	// ---- Create ----
	EditResult r = editor.AddRoom(" b200 ");
	Check(r.ok && map.HasRoom("B200") && map.RoomCount() == 4, "developer adds room B200 (cleaned up)");
	Check(!editor.AddRoom("A100").ok, "can't add a room that exists");
	Check(!editor.AddRoom("bad name!").ok, "can't add a bad room name");
	Check(editor.SetConnection("A101A", "B200", 7).ok, "connect A101A - B200");
	Check(map.DistanceBetween("B200", "A101A") == 7, "new connection has distance 7");

	// ---- Update ----
	Check(editor.SetConnection("A101", "A100", 5).ok && map.DistanceBetween("A100", "A101") == 5, "change A100 - A101 to 5");
	Check(!editor.SetConnection("A100", "A100", 1).ok, "room can't connect to itself");
	Check(!editor.SetConnection("A100", "A101", 0).ok, "distance 0 is refused");
	Check(!editor.SetConnection("A100", "NOPE", 3).ok, "unknown room is refused");
	Check(editor.RenameRoom("B200", "B201").ok && map.HasRoom("B201") && !map.HasRoom("B200"), "rename B200 to B201");
	Check(map.DistanceBetween("B201", "A101A") == 7, "renamed room keeps its connections");

	// ---- Delete ----
	Check(editor.RemoveConnection("A101", "A101A").ok, "remove A101 - A101A");
	Check(map.DistanceBetween("A101", "A101A") == -1, "removed connection is gone");
	Check(!editor.RemoveConnection("A101", "A101A").ok, "can't remove it twice");

	// ---- Save and reload ----
	Check(editor.Save(rooms, data).ok, "developer saves");
	MapData again;
	again.Load(rooms, data);
	Check(again.RoomCount() == 4 && again.HasRoom("B201"), "saved rooms reload");
	Check(again.DistanceBetween("A100", "A101") == 5 && again.DistanceBetween("A101A", "B201") == 7, "saved connections reload");

	access.Logout();
	Check(!editor.AddRoom("C300").ok, "after logout, edits are refused again");

	remove(rooms.c_str());
	remove(data.c_str());
	cout << endl << passed << " passed, " << failed << " failed" << endl;
	return failed == 0 ? 0 : 1;
}
