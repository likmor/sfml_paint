#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>


class gameWindow {
public:
	gameWindow(std::shared_ptr<sf::VertexArray>);
	void init();
	void update();
	void close();
	bool opened = 0;
	bool closeWindow = 0;

	void clearMap();



	float color[3];
	int brushSize = 1;
	sf::RenderWindow window;
private:
	void drawPixels(sf::Vector2i);
	void drawPixels(sf::Vector2i, sf::Vector2i);
	void drawPixel(sf::Vector2i);
	bool mousePressed;
	std::shared_ptr<sf::VertexArray> m_pixelMap;

};