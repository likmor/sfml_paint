#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <thread>
#include "infoWindow.h"
#include "gameWindow.h"
#include <chrono>


class windowManager {
	class network {
	public:
		void startServer();
		void stopServer();
		void receiveServer();
		void sendServer();

		void startClient();
		void stopClient();
		void receiveClient();
		void sendClient();
	private:
		sf::UdpSocket socket;
		sf::IpAddress clientIp;
		sf::IpAddress serverIp;
		//		static bool shutdown;
	};
public:
	windowManager();
	void init();
	void update();

	std::shared_ptr<sf::VertexArray> pixelMap;
private:
	std::unique_ptr<network> net;
	std::unique_ptr<infoWindow> m_infoWindow;
	std::unique_ptr<gameWindow> m_gameWindow;

};

