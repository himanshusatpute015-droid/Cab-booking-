#ifndef UIANIMATIONS_H
#define UIANIMATIONS_H

#include <string>
#include <iostream>
#include <vector>

// ============================================================================
// TERMINAL UI & ANIMATIONS ENGINE
// Cross-platform ANSI color wrappers and ASCII animation utilities.
// On Windows, Virtual Terminal Processing is initialized automatically.
// ============================================================================

namespace UI {

    // ANSI Color Codes
    extern const char* RESET;
    extern const char* BOLD;
    extern const char* DIM;
    extern const char* RED;
    extern const char* GREEN;
    extern const char* YELLOW;
    extern const char* BLUE;
    extern const char* MAGENTA;
    extern const char* CYAN;
    extern const char* WHITE;
    extern const char* GRAY;
    
    // Bold Color Variants
    extern const char* BOLD_RED;
    extern const char* BOLD_GREEN;
    extern const char* BOLD_YELLOW;
    extern const char* BOLD_CYAN;
    extern const char* BOLD_WHITE;
    extern const char* BOLD_MAGENTA;

    // Platform Initialization
    void initTerminal();
    void clearScreen();
    void pauseConsole();

    // Animation Effects
    void typewriterPrint(const std::string& text, int delayMs = 15);
    void showSpinner(const std::string& message, int durationMs = 1200);
    void showProgressBar(const std::string& taskName, int durationMs = 1500);
    void animateCabDrive(const std::string& pickup, const std::string& destination);
    
    // Styled UI Helpers
    void printHeader(const std::string& title);
    void printBanner();
    void printCard(const std::string& title, const std::vector<std::string>& details);
    void printDivider();
    void printSubHeader(const std::string& subtitle);

} // namespace UI

#endif // UIANIMATIONS_H
