#include "Tools.hpp"

void StarVK::Debug::LOG(ErrorLevel level, std::string message, sU32 code) {
    switch (level) {
    case ErrorLevel::ERROR:      std::cout << "\033[31m"; break;
    case ErrorLevel::FATAL:      std::cout << "\033[91m"; break;
    case ErrorLevel::INFO:       std::cout << "\033[37m"; break;
    case ErrorLevel::SUCCESS:    std::cout << "\033[32m"; break;
    case ErrorLevel::DEBUG:      std::cout << "\033[96m"; break;
    case ErrorLevel::VKERROR:    std::cout << "\033[91m"; break;
    default:                     std::cout << "\033[37m"; break;
    }

    switch (level) {
    case ErrorLevel::VKERROR:
        std::cout << "[VK ERROR] : " << message << " [WITH CODE] " << std::to_string(code);
        break;
    case ErrorLevel::ERROR:
        std::cout << "[ERROR] : " << message << " [WITH CODE] " << std::to_string(code);
        break;
    case ErrorLevel::FATAL:
        std::cout << "[FATAL ERROR] : " << message << " [WITH CODE] " << std::to_string(code);
        break;
    case ErrorLevel::INFO:
        std::cout << "[INFO] : " << message;
        break;
    case ErrorLevel::SUCCESS:
        std::cout << "[SUCCESS] : " << message;
        break;
    case ErrorLevel::DEBUG:
        std::cout << "[DEBUG] : " << message;
        break;
    default:
        std::cout << message;
        break;
    }

    std::cout << "\033[0m\n";
}

void StarVK::Debug::ClearConsole() {
    std::cout << "\033[2J\033[1;1H";
}

/*

StarVK::Debug::LOG(StarVK::ErrorLevel::ERROR, "Message", 12);
StarVK::Debug::LOG(StarVK::ErrorLevel::FATAL, "Fatal error", 15);
StarVK::Debug::LOG(StarVK::ErrorLevel::INFO, "Information", 0);
StarVK::Debug::LOG(StarVK::ErrorLevel::SUCCESS, "Success message", 0);
StarVK::Debug::LOG(StarVK::ErrorLevel::DEBUG, "Debug message", 0);

*/