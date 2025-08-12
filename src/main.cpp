#include <iostream>
#include <chrono>
#include <ctime>
// #include <SFML/Graphics.hpp>

int main()
{
	//code here
	using namespace std::chrono;

	//get current system time
	auto now = system_clock::now();
	std::time_t currentTime = system_clock::to_time_t(now);

	//local time
	std::tm localTime = *std::localtime(&currentTime);

	//moscow time
	std::tm moscowTime = *std:: gmtime(&currentTime);
	moscowTime.tm_hour += 3;
	if (moscowTime.tm_hour >= 24){
		moscowTime.tm_hour -= 24;
		moscowTime.tm_mday +=1;
	}

	std::cout << "local time :: " << std::asctime(&localTime);
	std::cout << "Moscow time :: " << std::asctime(&moscowTime);

	return 0;
}