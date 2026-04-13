#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <imgui.h>
#include <imgui-SFML.h>


class infoWindow {
public:
	infoWindow();
	void init();
	void update();
	void close();
	bool opened = 0;

	void setPosition(int, int);
	bool clearMap;

	bool net;
	std::string netData[3];

	char* ip;

	float color[3] = {0.7,0.3,0.2};
	int brushSize;
	sf::RenderWindow window;
private:
	bool closeWindow = 0;
	int x;
	int y;
};

