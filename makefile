all: ShortestPath MapEditor ValidationTest MapControlsTest MapEditorTest

ShortestPath: main.o AdjMatrix.o miniVector.o RoomValidator.o PathDisplay.o
	g++ -fsanitize=address -g -o ShortestPath main.o AdjMatrix.o miniVector.o RoomValidator.o PathDisplay.o

MapEditor: MapEditor.cpp MapData.o PathDisplay.o
	g++ -o MapEditor MapEditor.cpp MapData.o PathDisplay.o

main.o: main.cpp AdjMatrix.h miniVector.h RoomValidator.h PathDisplay.h
	g++ -c main.cpp

AdjMatrix.o: AdjMatrix.h AdjMatrix.cpp
	g++ -c AdjMatrix.cpp

miniVector.o: miniVector.h miniVector.cpp
	g++ -c miniVector.cpp

RoomValidator.o: RoomValidator.h RoomValidator.cpp
	g++ -c RoomValidator.cpp

PathDisplay.o: PathDisplay.h PathDisplay.cpp
	g++ -c PathDisplay.cpp

MapData.o: MapData.h MapData.cpp
	g++ -c MapData.cpp

# Map window (needs SFML 2.6; if SFML is somewhere else, change the -I and -L paths)
MapView: photo_test.cpp floortoggle.cpp mousepanning.cpp viewphoto.cpp zoommap.cpp
	g++ photo_test.cpp floortoggle.cpp mousepanning.cpp viewphoto.cpp zoommap.cpp -o MapView \
		-I ~/SFML-2.6.1/include -L ~/SFML-2.6.1/lib -lsfml-graphics -lsfml-window -lsfml-system

# ---- Tests ----
ValidationTest: test_validation.cpp RoomValidator.o PathDisplay.o
	g++ -o ValidationTest test_validation.cpp RoomValidator.o PathDisplay.o

MapControlsTest: test_mapcontrols.cpp zoommap.cpp mousepanning.cpp floortoggle.cpp viewphoto.cpp
	g++ -o MapControlsTest test_mapcontrols.cpp zoommap.cpp mousepanning.cpp floortoggle.cpp viewphoto.cpp

MapEditorTest: test_mapeditor.cpp MapData.o
	g++ -o MapEditorTest test_mapeditor.cpp MapData.o

test: ShortestPath ValidationTest MapControlsTest MapEditorTest
	./ValidationTest
	bash test_pathfinding.sh
	./MapControlsTest
	./MapEditorTest

clean:
	rm -f *.o *.gch ShortestPath MapEditor MapView ValidationTest MapControlsTest MapEditorTest
