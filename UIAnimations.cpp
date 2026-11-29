#include "UIAnimations.h"
#include <cstdlib>
#include <iomanip>
#include <algorithm>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <thread>
#include <chrono>
#endif

namespace UI {

    const char* RESET        = "\033[0m";
    const char* BOLD         = "\033[1m";
    const char* DIM          = "\033[2m";
    const char* RED          = "\033[31m";
    const char* GREEN        = "\033[32m";
    const char* YELLOW       = "\033[33m";
    const char* BLUE         = "\033[34m";
    const char* MAGENTA      = "\033[35m";
    const char* CYAN         = "\033[36m";
    const char* WHITE        = "\033[37m";
    const char* GRAY         = "\033[90m";

    const char* BOLD_RED     = "\033[1;31m";
    const char* BOLD_GREEN   = "\033[1;32m";
    const char* BOLD_YELLOW  = "\033[1;33m";
    const char* BOLD_CYAN    = "\033[1;36m";
    const char* BOLD_WHITE   = "\033[1;37m";
    const char* BOLD_MAGENTA = "\033[1;35m";

    // Helper sleep function for portable delays
    static void sleepMs(int ms) {
#ifdef _WIN32
        Sleep(ms);
#else
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
#endif
    }

    void initTerminal() {
#ifdef _WIN32
        // Enable ANSI escape sequence processing in Windows Console
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
        SetConsoleOutputCP(CP_UTF8);
#endif
    }

    void clearScreen() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    void pauseConsole() {
        std::cout << "\n" << BOLD_YELLOW << "Press Enter to return..." << RESET;
        if (std::cin.eof()) return;
        std::cin.ignore(10000, '\n');
    }

    void typewriterPrint(const std::string& text, int delayMs) {
        for (char c : text) {
            std::cout << c << std::flush;
            sleepMs(delayMs);
        }
    }

    void showSpinner(const std::string& message, int durationMs) {
        const char spinnerChars[] = {'|', '/', '-', '\\'};
        int steps = durationMs / 100;
        std::cout << BOLD_CYAN << "  " << message << " " << RESET;
        for (int i = 0; i < steps; ++i) {
            std::cout << BOLD_YELLOW << spinnerChars[i % 4] << "\b" << std::flush;
            sleepMs(100);
        }
        std::cout << BOLD_GREEN << "[DONE]" << RESET << "\n";
    }

    void showProgressBar(const std::string& taskName, int durationMs) {
        int totalWidth = 28;
        int steps = 20;
        int stepDelay = durationMs / steps;

        for (int i = 0; i <= steps; ++i) {
            float progress = (float)i / steps;
            int filled = static_cast<int>(progress * totalWidth);

            std::cout << "\r  " << BOLD_CYAN << std::left << std::setw(24) << taskName << RESET << " [";
            std::cout << BOLD_GREEN;
            for (int j = 0; j < filled; ++j) std::cout << "=";
            if (filled < totalWidth) std::cout << ">";
            for (int j = filled + 1; j < totalWidth; ++j) std::cout << " ";
            std::cout << RESET << "] " << BOLD_YELLOW << int(progress * 100) << "%" << RESET << std::flush;

            sleepMs(stepDelay);
        }
        std::cout << "\n";
    }

    void animateCabDrive(const std::string& pickup, const std::string& destination) {
        clearScreen();
        std::cout << BOLD_CYAN << "+----------------------------------------------------------+" << RESET << "\n";
        std::cout << BOLD_YELLOW << "|                 RIDE IN PROGRESS...                      |" << RESET << "\n";
        std::cout << BOLD_CYAN << "+----------------------------------------------------------+" << RESET << "\n";
        std::cout << CYAN << "  FROM: " << BOLD_WHITE << pickup << CYAN << "   ===>   TO: " << BOLD_WHITE << destination << RESET << "\n\n";

        const std::string carLine1 = "   ______";
        const std::string carLine2 = "  /|_||_`\\__";
        const std::string carLine3 = " (   _    _  \\";
        const std::string carLine4 = "=`-(_)--(_)-'";

        int screenWidth = 50;
        int totalSteps = 30;

        for (int pos = 0; pos < totalSteps; ++pos) {
            std::string padding(pos, ' ');
            
            if (pos > 0) {
                std::cout << "\033[5A";
            }

            std::cout << "\r" << std::string(screenWidth + 10, ' ') << "\r";
            std::cout << padding << BOLD_YELLOW << carLine1 << RESET << "\n";

            std::cout << "\r" << std::string(screenWidth + 10, ' ') << "\r";
            std::cout << padding << BOLD_CYAN << carLine2 << RESET << "\n";

            std::cout << "\r" << std::string(screenWidth + 10, ' ') << "\r";
            std::cout << padding << BOLD_GREEN << carLine3 << RESET << "\n";

            std::cout << "\r" << std::string(screenWidth + 10, ' ') << "\r";
            std::cout << padding << BOLD_WHITE << carLine4 << RESET << "\n";

            std::cout << "\r" << RED << "~~~~~" << YELLOW << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << RESET << "\n";
            std::flush(std::cout);

            sleepMs(70);
        }

        std::cout << "\n  " << BOLD_GREEN << "[SUCCESS] Destination Reached: " << BOLD_WHITE << destination << "!" << RESET << "\n\n";
        sleepMs(600);
    }

    void printHeader(const std::string& title) {
        std::cout << BOLD_CYAN << "\n+----------------------------------------------------------+" << RESET << "\n";
        std::cout << BOLD_YELLOW << "  " << title << RESET << "\n";
        std::cout << BOLD_CYAN << "+----------------------------------------------------------+" << RESET << "\n\n";
    }

    void printSubHeader(const std::string& subtitle) {
        std::cout << BOLD_WHITE << "\n  >>> " << subtitle << RESET << "\n";
        std::cout << GRAY << "  --------------------------------------------------------" << RESET << "\n";
    }

    void printDivider() {
        std::cout << GRAY << "  --------------------------------------------------------" << RESET << "\n";
    }

    void printCard(const std::string& title, const std::vector<std::string>& details) {
        std::cout << BOLD_CYAN << "\n+----------------------------------------------------------+" << RESET << "\n";
        std::cout << BOLD_YELLOW << "| " << std::left << std::setw(57) << title << "|" << RESET << "\n";
        std::cout << BOLD_CYAN << "+----------------------------------------------------------+" << RESET << "\n";
        for (const auto& line : details) {
            std::cout << "| " << std::left << std::setw(57) << line << "|\n";
        }
        std::cout << BOLD_CYAN << "+----------------------------------------------------------+" << RESET << "\n";
    }

    void printBanner() {
        clearScreen();
        std::cout << BOLD_CYAN << R"(
  ==============================================================
   ___      _       ___                 _        _         
  / C \__ _| |__   / __\ ___   ___ | | _(_)_ __   __ _ 
 / /  / _` | '_ \ /__\/// _ \ / _ \| |/ / | '_ \ / _` |
/ /__| (_| | |_) / \/  \ (_) | (_) |   <| | | | | (_| |
\____/\__,_|_.__/\_____/\___/ \___/|_|\_\_|_| |_|\__, |
                                                 |___/ 
  ==============================================================
)" << RESET;
        std::cout << BOLD_YELLOW << "         CAB EXPRESS - SMART URBAN MOBILITY NETWORK" << RESET << "\n";
        std::cout << GRAY << "        Fast • Reliable • Safe • Premium Fare Management" << RESET << "\n\n";
    }

} // namespace UI
