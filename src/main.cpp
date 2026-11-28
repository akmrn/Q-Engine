#include "core/Application.hpp"
#include <iostream>

int main() {
    try {
        Qeng::Application app;
        return app.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Fetal error: Unknown exception occurred. \n";
        return 2;
    }
} // main
