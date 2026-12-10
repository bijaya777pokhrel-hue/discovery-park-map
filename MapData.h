// MapData.h
// Developer map editing (SRS FR4): add and change rooms and hallway
// connections as Discovery Park's layout changes.
// Production Plan: "Admin CRUD for rooms/intersections",
// "Developer role/permission checks", "Restrict edit access to developers".
//
// Rooms live in roomListNumbered.txt ("<number> <name>", numbers start at 1).
// Connections live in data.txt ("<from> <to> <distance>", room number - 1),
// the same files ShortestPath reads, so edits change the routes right away.
//
// Every change goes through an Editor, which only allows it after a
// developer has logged in with the developer PIN.

#ifndef MAPDATA_H
#define MAPDATA_H

#include <string>
#include <vector>

struct Connection {
	std::string from;
	std::string to;
	int distance;
};

// Result of an edit: ok, or a message saying why it was refused.
struct EditResult {
	bool ok;
	std::string message;
};

// The map's rooms and connections (read and write the data files).
class MapData {
	public:
		bool Load(const std::string& roomFile, const std::string& dataFile);
		bool Save(const std::string& roomFile, const std::string& dataFile) const;

		int RoomCount() const;
		bool HasRoom(const std::string& name) const;
		std::vector<std::string> Rooms() const;
		std::vector<Connection> ConnectionsOf(const std::string& room) const;
		int DistanceBetween(const std::string& a, const std::string& b) const; // -1 if none

		// Changes (no permission check here: use Editor).
		EditResult AddRoom(const std::string& name);
		EditResult RenameRoom(const std::string& oldName, const std::string& newName);
		EditResult SetConnection(const std::string& a, const std::string& b, int distance);
		EditResult RemoveConnection(const std::string& a, const std::string& b);

		static std::string Normalize(const std::string& input);

	private:
		std::vector<std::string> names;   // names[i] is room number i + 1
		struct Edge { int a; int b; int distance; };
		std::vector<Edge> edges;

		int IndexOf(const std::string& name) const;  // 0-based, -1 if missing
		static bool ValidName(const std::string& name);
};

// Who is using the editor. Viewers can look; only developers can change things.
class DevAccess {
	public:
		DevAccess(const std::string& developerPin);
		bool Login(const std::string& pin);   // true if the PIN is right
		void Logout();
		bool IsDeveloper() const;
		int FailedTries() const;
	private:
		std::string pin;
		bool developer;
		int failed;
};

// Every edit goes through here, and is refused unless a developer is logged in.
class Editor {
	public:
		Editor(MapData& data, DevAccess& access);
		EditResult AddRoom(const std::string& name);
		EditResult RenameRoom(const std::string& oldName, const std::string& newName);
		EditResult SetConnection(const std::string& a, const std::string& b, int distance);
		EditResult RemoveConnection(const std::string& a, const std::string& b);
		EditResult Save(const std::string& roomFile, const std::string& dataFile);
	private:
		MapData& data;
		DevAccess& access;
		EditResult Denied() const;
};

#endif
