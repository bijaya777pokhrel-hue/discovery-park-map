# Discovery Park Interactive Map

A desktop map app that helps UNT students and faculty find their way around UNT's Discovery Park. You enter where you are and where you need to go, and the app finds the shortest route. You can also browse both floors of the building and click marked spots to see real photos of each hallway and wing.

Built for CSCE 3444 (Software Engineering), Section 400, Fall 2026: Group 10, "We Make Map".

## Team

| Name | Role focus |
|---|---|
| Korbin Olsen | Pathing and data model (graph structure, shortest-path algorithm, room index) |
| Aaron Nguyen | UI wireframes and map view control design |
| Isabella Pantoja | Map interaction and photo viewing (map window, click-to-show photos, 72 photo points) |
| Bijaya Pokhrel | Path display and validation (red route line, invalid room handling, tests) |

## Tech stack

- **Language:** C++
- **Graphics:** SFML 2.6 (map window)
- **Build:** make, g++
- **Project management:** Trello, Production Plan, GitHub

## Features

**Map window (`MapView`)**
- Floor 1 and floor 2 maps; press **F** to switch floors
- Zoom with the mouse wheel or the **+** and **-** keys; zoom stays centered on the cursor
- Click and drag to pan
- 72 blue photo points; click one to see a real photo of that spot, use the **arrow keys** to browse, press **Esc** or click to close
- Press **R** to show the latest route from the route finder as a **red line** on the map (green dot = start, red dot = end)

**Route finder (`ShortestPath`)**
- Shortest path between two rooms (Dijkstra's algorithm on an adjacency matrix)
- Accepts lowercase and extra spaces (`" a101b "` works)
- Invalid rooms get a red X and "Did you mean" suggestions, and the app asks again instead of quitting
- The route is shown as a red line of rooms with the number of stops and total distance, and saved to `route.txt` so the map window can draw it

**Developer map editor (`MapEditor`)**
- Anyone can look up a room's hallway connections
- Only developers (PIN in `dev_pin.txt`, which is not uploaded) can add or rename rooms, add, change or remove connections, and save
- Three wrong PINs lock the developer login until restart
- Saved changes go straight into the files the route finder reads

Example:
```
Enter Start Room: A10
X Start: Room "A10" was not found in Discovery Park. Did you mean: A100, A101, A101A?
Enter Start Room: A100
Enter End Room: A101C
Route: A100 to A101C
A100 --> A101 --> A101A --> A101B --> A101C
Stops: 3 | Total distance: 14
```

## How to run

```
make              # builds ShortestPath, MapEditor and the tests
./ShortestPath    # route finder (also saves route.txt)
make test         # runs all 84 tests

make MapView      # map window (needs SFML 2.6.1 in ~/SFML-2.6.1)
./MapView         # press R to show the route from ShortestPath

echo 3444 > dev_pin.txt   # pick your own developer PIN
./MapEditor               # developer map editor
```

**Tests (84, all passing)**

| Test | Checks | Count |
|---|---|---|
| `test_validation.cpp` | Room validation and route display | 14 |
| `test_pathfinding.sh` | Shortest path on the real data and on a test map with shortcuts | 13 |
| `test_mapcontrols.cpp` | Zoom limits, panning, floor toggle, photo open and close | 23 |
| `test_mapeditor.cpp` | Add, rename, connect, remove, save, and developer-only access | 34 |

## Files

| File | What it does |
|---|---|
| `main.cpp`, `AdjMatrix.*`, `miniVector.*` | Shortest-path search |
| `RoomValidator.*` | Checks typed room names and suggests close matches |
| `PathDisplay.*` | Shows the red route line, distance and error messages |
| `MapData.*`, `MapEditor.cpp` | Developer map editor and access checks |
| `room_positions.txt` | Where rooms are on the floor maps, for drawing the route line |
| `test_*.cpp`, `test_pathfinding.sh` | Tests |
| `photo_test.cpp`, `floortoggle.*`, `zoommap.*`, `mousepanning.*`, `viewphoto.*` | Map window |
| `roomListNumbered.txt` | All 635 Discovery Park rooms |
| `data.txt` | Hallway connections and distances between rooms |
| `photos.txt`, `photos/`, `images/` | Photo points, photos and floor maps |

## Project management

Tasks were planned in our Production Plan (owners, priorities, time estimates) and tracked on our Trello board (Backlog / In Progress / Done). Links are on the class Information Sheet.

## Status

Final version for the Fall 2026 presentation. Finished: map window with both floors, zoom, panning, floor toggle and 72 photo points; shortest-path search; room validation; red route line in the terminal and on the map; developer map editor with PIN access; 84 tests.

## Next steps

- Add hallway connections and map positions for every room (route data currently covers the A wing test section)
- Choose start and end rooms by clicking the map, in one program
- Make the route line follow the hallways instead of going room to room
- Web or mobile version, and more UNT buildings
