#include <iostream>
#include <stdexcept>

#include "LaunchOptions.h"
#include "EventLog.h"

int main(int argc, char* argv[]) {
	try {
		LaunchOptions(argc, argv).run();
	} catch (const std::invalid_argument& error) {
		EventLog::instance().write(EventLog::Category::ProgramError, error.what());
		std::cerr << "Некорректные параметры: " << error.what() << '\n';
		return 1;
	} catch (const std::logic_error& error) {
		EventLog::instance().write(EventLog::Category::ProgramError, error.what());
		std::cerr << "Нарушение внутренней логики игры: " << error.what() << '\n';
		return 2;
	} catch (const std::runtime_error& error) {
		EventLog::instance().write(EventLog::Category::ProgramError, error.what());
		std::cerr << "Ошибка во время работы: " << error.what() << '\n';
		return 3;
	} catch (const std::exception& error) {
		EventLog::instance().write(EventLog::Category::ProgramError, error.what());
		std::cerr << "Непредвиденная ошибка: " << error.what() << '\n';
		return 4;
	}
	return 0;
}
