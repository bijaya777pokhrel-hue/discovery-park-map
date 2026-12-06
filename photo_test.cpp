// Connects the FloorToggle, MousePanning and ViewPhoto classes to a window.
//
// To build:
//   g++ photo_test.cpp floortoggle.cpp mousepanning.cpp viewphoto.cpp -o photo_test \
//       -I ~/SFML-2.6.1/include -L ~/SFML-2.6.1/lib -lsfml-graphics -lsfml-window -lsfml-system
//
// Controls:
//   Left-drag to pan the map
//   Click a dot to show the spot's photo
//   Click again or press esc to close the photo
//   Press f to switch floors

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "floortoggle.h"
#include "mousepanning.h"
#include "viewphoto.h"
#include "zoommap.h"
struct PhotoPoint
{
    int floor;
    float x;
    float y;
    std::string file;
};
int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 800), "Discovery Park Map");
    window.setFramerateLimit(60);
    sf::Texture floorTex[3];
    if (!floorTex[1].loadFromFile("images/floor1.png") || !floorTex[2].loadFromFile("images/floor2.png"))
    {
        std::cerr << "Could not load floor images from images/\n";
        return 1;
    }
    std::vector<PhotoPoint> points;
    std::ifstream pointFile("photos.txt");
    std::string line;
    while (std::getline(pointFile, line))
    {
        if (line.empty() || line[0] == '#')
            continue;
        PhotoPoint p;
        std::istringstream fields(line);
        if (fields >> p.floor >> p.x >> p.y >> p.file)
            points.push_back(p);
        else
            std::cerr << "Skipping, bad line in photos.txt: " << line << "\n";
    }
    std::cout << "Loaded " << points.size() << " photo points\n";
    FloorToggle floors;
    MousePanning pan;
    ViewPhoto viewer;
    ZoomMap zoom;
    int currentIndex = -1;
    sf::Texture photoTex;

    const float RADIUS = 8.f;
    // Zoom while keeping the map point under in the same place
    auto zoomAt = [&](bool zoomingIn, float screenX, float screenY)
    {
        float oldZoom = zoom.getZoom();
        if (zoomingIn)
            zoom.zoomIn();
        else
            zoom.zoomOut();
        float ratio = zoom.getZoom() / oldZoom;
        float newOffX = screenX - (screenX - pan.getOffX()) * ratio;
        float newOffY = screenY - (screenY - pan.getOffY()) * ratio;
        pan.setOffset((int)std::lround(newOffX), (int)std::lround(newOffY));
    };
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (e.type == sf::Event::KeyPressed)
            {
                if (e.key.code == sf::Keyboard::F && !viewer.isPhotoOpen())
                    floors.moveFloor();
                // Left/Right arrows step through the photos while one is open
                if (viewer.isPhotoOpen() &&
                    (e.key.code == sf::Keyboard::Right || e.key.code == sf::Keyboard::Left))
                {
                    int n = (int)points.size();
                    int step = (e.key.code == sf::Keyboard::Right) ? 1 : n - 1;
                    currentIndex = (currentIndex + step) % n;
                    const PhotoPoint& p = points[currentIndex];
                    floors.setFloor(p.floor);
                    currentIndex = (int)(&p - &points[0]);
                    if (photoTex.loadFromFile(p.file))
                        viewer.displayPhoto(p.file);
                    else
                        std::cerr << "Missing photo: " << p.file << "\n";
                    std::cout << "Photo " << currentIndex + 1 << " of " << n << ": " << p.file << "\n";
                }
                if (e.key.code == sf::Keyboard::Escape)
                    viewer.closePhoto(); 
                    // + and - keys zoom around the middle of the window
                float cx = window.getSize().x / 2.f;
                float cy = window.getSize().y / 2.f;
                if (e.key.code == sf::Keyboard::Add || e.key.code == sf::Keyboard::Equal)
                    zoomAt(true, cx, cy);
                if (e.key.code == sf::Keyboard::Subtract || e.key.code == sf::Keyboard::Hyphen)
                    zoomAt(false, cx, cy);
            }
            else if (e.type == sf::Event::MouseWheelScrolled && e.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel && !viewer.isPhotoOpen())
            {
                // Scroll up = zoom in, scroll down = zoom out
                zoomAt(e.mouseWheelScroll.delta > 0, (float)e.mouseWheelScroll.x, (float)e.mouseWheelScroll.y);
            }
            else if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left)
            {
                // A click anywhere closes an open photo
                if (viewer.isPhotoOpen())
                {
                    viewer.closePhoto();
                    continue;
                }
                // Convert the screen click to map-image coordinates
                float z = zoom.getZoom();
                float mapX = (e.mouseButton.x - pan.getOffX()) / z;
                float mapY = (e.mouseButton.y - pan.getOffY()) / z;
                bool hitPoint = false;
                for (const PhotoPoint& p : points)
                {
                    if (p.floor != floors.getFloor())
                        continue;
                    if (std::hypot(mapX - p.x, mapY - p.y) <= RADIUS)
                    {
                        if (photoTex.loadFromFile(p.file))
                            viewer.displayPhoto(p.file);
                        else
                            std::cerr << "Missing photo: " << p.file << "\n";
                        hitPoint = true;
                        break;
                    }
                }
                // Clicking empty map starts a drag instead
                if (!hitPoint)
                    pan.startDrag(e.mouseButton.x, e.mouseButton.y);
            }
            else if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Right)
            {
                // Print the map position under the cursor, ready to paste into photos.txt
                float z = zoom.getZoom();
                int mapX = (int)std::lround((e.mouseButton.x - pan.getOffX()) / z);
                int mapY = (int)std::lround((e.mouseButton.y - pan.getOffY()) / z);
                std::cout << floors.getFloor() << " " << mapX << " " << mapY << " photos/NAME.jpg\n";
            }
            else if (e.type == sf::Event::MouseButtonReleased &&
                     e.mouseButton.button == sf::Mouse::Left)
            {
                pan.stopDrag();
            }
            else if (e.type == sf::Event::MouseMoved)
            {
                pan.drag(e.mouseMove.x, e.mouseMove.y);
            }
        }

        window.clear(sf::Color::White);
        // Floor image, shifted by the pan offset
        sf::Sprite mapSprite(floorTex[floors.getFloor()]);
        mapSprite.setScale(zoom.getZoom(), zoom.getZoom());
        mapSprite.setPosition((float)pan.getOffX(), (float)pan.getOffY());
        window.draw(mapSprite);
        // Photo dots for the current floor only
        for (const PhotoPoint& p : points)
        {
            if (p.floor != floors.getFloor())
                continue;
            sf::CircleShape dot(RADIUS);
            dot.setOrigin(RADIUS, RADIUS);
            dot.setFillColor(sf::Color(0, 120, 215));
            dot.setOutlineColor(sf::Color::White);
            dot.setOutlineThickness(2.f);
            dot.setPosition(p.x * zoom.getZoom() + pan.getOffX(), p.y * zoom.getZoom() + pan.getOffY());
            window.draw(dot);
        }
        // Photo overlay dim the map and center the photo at up to 80% of the window
        if (viewer.isPhotoOpen())
        {
            sf::Vector2f win((float)window.getSize().x, (float)window.getSize().y);
            sf::RectangleShape dim(win);
            dim.setFillColor(sf::Color(0, 0, 0, 170));
            window.draw(dim);
            sf::Sprite photo(photoTex);
            sf::Vector2u size = photoTex.getSize();
            float scale = std::min(0.8f * win.x / size.x, 0.8f * win.y / size.y);
            photo.setScale(scale, scale);
            photo.setPosition((win.x - size.x * scale) / 2.f,
                              (win.y - size.y * scale) / 2.f);
            window.draw(photo);
        }
        window.display();
    }
    return 0;
}
