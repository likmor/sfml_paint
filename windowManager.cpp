#include "windowManager.h"
#include "infoWindow.h"



windowManager::windowManager() {

	init();
}

void windowManager::init() {
	pixelMap = std::make_shared<sf::VertexArray>(sf::Points, 700 * 701);

	this->m_gameWindow = std::make_unique<gameWindow>(this->pixelMap);
	this->m_infoWindow = std::make_unique<infoWindow>();

	this->net = std::make_unique<network>();

	update();
}

void windowManager::update() {

	while (true) {
		int x = 0, y = 0;
		if (m_infoWindow->opened && m_gameWindow->opened) {
			int winPos_x = m_gameWindow->window.getPosition().x;
			int winPos_y = m_gameWindow->window.getPosition().y;
			if (!winPos_x == x || !winPos_y == y) {
				x = winPos_x;
				y = winPos_y;
				m_infoWindow->setPosition(x + 720, y);
			}
			if (m_infoWindow->color[0] != m_gameWindow->color[0] || m_infoWindow->color[1] != m_gameWindow->color[1] || m_infoWindow->color[2] != m_gameWindow->color[2]) {
				for (int i = 0; i < 3; i++) {
					m_gameWindow->color[i] = m_infoWindow->color[i];
				}
			}
			if (m_infoWindow->brushSize != m_gameWindow->brushSize) {
				m_gameWindow->brushSize = m_infoWindow->brushSize;
			}
			if (m_infoWindow->clearMap == true) {
				
				m_gameWindow->clearMap();
				m_infoWindow->clearMap = false;
			}
		}
		else if (!m_infoWindow->opened && m_gameWindow->opened) {
			m_infoWindow->init();
			m_infoWindow->opened = true;
		}
		else if (m_infoWindow->opened && !m_gameWindow->opened) {
			m_infoWindow->close();
		}
		else {
			std::cout << "closed" << std::endl;
		}



		

		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}
}


//SERVER//
void windowManager::network::startServer() {
//	shutdown = false;
	std::cout << "Starting server" << '\n';
	if (socket.bind(228) != sf::Socket::Done) {
		std::cout << "Error binding" << '\n';
	}


	

}

void windowManager::network::stopServer() {
//	shutdown = true;
}

void windowManager::network::receiveServer() {
	char data[100];
	std::size_t received;
	sf::IpAddress sender;
	unsigned short port;
	if (socket.receive(data, 100, received, sender, port) != sf::Socket::Done)
	{
		// error...
	}
	std::cout << "Received " << received << " bytes from " << sender << " on port " << port << std::endl;

}

void windowManager::network::sendServer() {
	std::string data = "test";
	sf::IpAddress recipient = "192.168.0.5";
	unsigned short port = 54000;
	if (socket.send(data.c_str(), data.size(), recipient, port) != sf::Socket::Done)
	{
		// error...
	}
}


//CLIENT//
void windowManager::network::startClient() {

}

void windowManager::network::stopClient() {

}

void windowManager::network::receiveClient() {

}

void windowManager::network::sendClient() {
	std::string data = "test";
	sf::IpAddress recipient = sf::IpAddress::LocalHost;
	unsigned short port = 228;
	if (socket.send(data.c_str(), data.size(), recipient, port) != sf::Socket::Done)
	{
		// error...
	}
}
