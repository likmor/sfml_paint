#include "gameWindow.h"

gameWindow::gameWindow(std::shared_ptr<sf::VertexArray> array) {

	this->opened = true;
	this->m_pixelMap = array;
	init();
}

void gameWindow::init() {



	std::thread t1(&gameWindow::update, this);
	t1.detach();
}

void gameWindow::update() {
	window.create(sf::VideoMode(700, 700), "game window", sf::Style::Close);
	this->window.setFramerateLimit(45);
	while (this->window.isOpen())

	{


		sf::Event event;
		int x;
		int y;
		while (this->window.pollEvent(event))
		{

			if (event.type == sf::Event::Closed)
			{
				this->window.close();
				opened = false;
			}
			else if (event.type == sf::Event::MouseButtonPressed) {
				mousePressed = true;
				x = sf::Mouse::getPosition(window).x + 0.5;
				y = sf::Mouse::getPosition(window).y + 0.5;
				drawPixels(sf::Vector2i(x, y));

			}
			else if (event.type == sf::Event::MouseButtonReleased) {
				mousePressed = false;
			}
			else if (event.type == sf::Event::MouseMoved) {
				int a = sf::Mouse::getPosition(window).x + 0.5;
				int b = sf::Mouse::getPosition(window).y + 0.5;
				if (mousePressed && !(a < 1) && !(a > 700) && !(b < 1) && !(b > 700)) {

					drawPixels(sf::Vector2i(x, y), (sf::Vector2i(a, b)));
					x = a;
					y = b;

				}
			}


		}
		this->window.clear();

		this->window.draw(*m_pixelMap);


		this->window.display();
		if (this->closeWindow && window.isOpen()) {
			opened = false;
			this->window.close();
		}

	}

}

void gameWindow::close() {
	this->closeWindow = true;
}

void gameWindow::clearMap()
{
	for (int i = 0; i < 700 * 701; ++i) {
		(*this->m_pixelMap)[i].color = sf::Color::Black;
	}
}



void gameWindow::drawPixels(sf::Vector2i mouse) {
	if (brushSize == 1) {
		drawPixel(sf::Vector2i(mouse.x, mouse.y));
	}
	else if (brushSize == 2) {
		drawPixel(sf::Vector2i(mouse.x, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x, mouse.y - 1));
	}
	else if (brushSize == 3) {
		drawPixel(sf::Vector2i(mouse.x, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y));
		drawPixel(sf::Vector2i(mouse.x + 1, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x, mouse.y + 1));
	}
	else if (brushSize == 4) {
		drawPixel(sf::Vector2i(mouse.x, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x, mouse.y + 1));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y + 1));
		drawPixel(sf::Vector2i(mouse.x - 2, mouse.y));
		drawPixel(sf::Vector2i(mouse.x - 2, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x - 1, mouse.y - 2));
		drawPixel(sf::Vector2i(mouse.x, mouse.y - 2));
		drawPixel(sf::Vector2i(mouse.x + 1, mouse.y - 1));
		drawPixel(sf::Vector2i(mouse.x + 1, mouse.y));
	}
	else if (brushSize > 4) {

		//		if (brushSize % 2 != 0) {
		if (1) {
			int size = brushSize / 2;
			for (int i = 1; i <= size; i++) {
				drawPixel(sf::Vector2i(mouse.x - i, mouse.y));
				for (int j = 1; j <= size; j++) {
					if (!(i == size && j == size))
						drawPixel(sf::Vector2i(mouse.x - i, mouse.y - j));
				}
				for (int j = 1; j <= size; j++) {
					if (!(i == size && j == size))
						drawPixel(sf::Vector2i(mouse.x - i, mouse.y + j));
				}
			}
			for (int i = 1; i <= size; i++) {
				drawPixel(sf::Vector2i(mouse.x + i, mouse.y));
				for (int j = 1; j <= size; j++) {
					if (!(i == size && j == size))
						drawPixel(sf::Vector2i(mouse.x + i, mouse.y - j));
				}
				for (int j = 1; j <= size; j++) {
					if (!(i == size && j == size))
						drawPixel(sf::Vector2i(mouse.x + i, mouse.y + j));
				}
			}
			for (int i = 1; i <= size; i++) {
				drawPixel(sf::Vector2i(mouse.x, mouse.y + i));
			}
			for (int i = 1; i <= size; i++) {
				drawPixel(sf::Vector2i(mouse.x, mouse.y - i));
			}
			for (int line = 0; line < (brushSize / 2) + 0.5; line++) {
				for (int i = 0; i < (brushSize * brushSize) / 2; i++) {
					drawPixel(sf::Vector2i(mouse.x, mouse.y));
				}
			}



		}
	}

}

void gameWindow::drawPixels(sf::Vector2i old, sf::Vector2i mouse) {

	auto color = sf::Color(this->color[0] * 255, this->color[1] * 255, this->color[2] * 255, 255);
	if (abs(old.x - mouse.x) > 0 || abs(old.y - mouse.y) > 0) {


		float x1, x2, y1, y2;
		float k, b;
		int pointy;
		x1 = old.x;
		x2 = mouse.x;
		y1 = old.y;
		y2 = mouse.y;



		if (x1 - x2 == 0) {
			k = (y1 - y2);

		}
		else {
			k = (y1 - y2) / (x1 - x2);
		}
		int min = std::min(old.x, mouse.x);
		int max = std::max(old.x, mouse.x);
		b = y2 - k * x2;
		for (int i = min; i < max; i++) {
			pointy = static_cast<int>(k * i + b);
			drawPixels(sf::Vector2i(i, pointy));




		}
		min = std::min(old.y, mouse.y);
		max = std::max(old.y, mouse.y);
		for (int i = min; i < max; i++) {
			pointy = static_cast<int>((i - b) / k);





			drawPixels(sf::Vector2i(pointy, i));
		}
	}
}




void gameWindow::drawPixel(sf::Vector2i pos) {
	if (!(pos.y < 0 || pos.x < 0 || pos.y > 700 || pos.x > 700)) {
		auto color = sf::Color(this->color[0] * 255, this->color[1] * 255, this->color[2] * 255, 255);
		(*m_pixelMap)[pos.y * 700 + pos.x].position = sf::Vector2f(pos);
		(*m_pixelMap)[pos.y * 700 + pos.x].color = color;
	}

}

