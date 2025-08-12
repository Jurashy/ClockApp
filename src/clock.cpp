#include <chrono>
#include <ctime>
#include <string>
#include <iostream>
#include <SFML/Graphics.hpp>

std::string getLocalTimeString(){
	using namespace std::chrono;
	auto now = system_clock::now();

	std::time_t t  = system_clock::to_time_t(now);
	std::tm tm_local = *std::localtime(&t);
	char buf[16];
	std::strftime (buf, sizeof(buf), "%H:%M:%S", &tm_local);
	return std::string(buf);

}

std::string getMoscowTimeString(){
	using namespace std::chrono;
	auto now = system_clock::now();
	std::time_t t =system_clock::to_time_t(now);
	std::tm tm_gmt = *std:: gmtime(&t);
	tm_gmt.tm_hour += 3;

	std::mktime(&tm_gmt);
	char buf[16];

	std::strftime(buf, sizeof(buf),"%H:%M:%S", &tm_gmt);
	return std::string(buf);
}
int main()
{
	//code here
	sf::ContextSettings settings;
	settings.antialiasingLevel = 8;
	sf::RenderWindow window(sf::VideoMode(500, 200), "Dual Clock", sf::Style::Default, settings);


	//load font file

	sf::Font font;
	if(!font.loadFromFile("roboto.ttf")){
		std::cerr << "failed to load \n";
		return 1;
	}

	//create sf text
	sf::Text localText("", font, 24);
	sf::Text moscowText("", font, 24);

	// loop

	localText.setPosition(10.f, 20.f);
	moscowText.setPosition(10.f, 60.f);
	localText.setFillColor(sf::Color(0, 255, 180)); // cyan
	moscowText.setFillColor(sf::Color(255, 100, 100)); // soft red


	//set frame rate
	window.setFramerateLimit(1);

	//main loop
	while (window.isOpen()){
		sf::Event event;
		while (window.pollEvent(event)){
			if (event.type == sf::Event::Closed)
				window.close();
		}

		//update the text strings
		localText.setString(std::string("Local:: ") + getLocalTimeString());
		moscowText.setString(std::string("Moscow:: ") + getMoscowTimeString());

		//clear the window

		window.clear(sf::Color(20,20,20));
		window.draw(localText);
		window.draw(moscowText);
		window.display();

	}

	return 0;
}