# include <spiral_util.h>

# include <iostream>

void spiral::PrintWarn (const char* msg) {
    std::cout << "[WARN] " << msg << "\n";
}

void spiral::PrintInfo (const char* msg) {
    std::cout << "[INFO] " << msg << "\n";
}

void spiral::PrintDebug (const char* msg) {
    std::cout << "[DEBUG] " << msg << "\n";
}