#include "facade/GameFacade.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

namespace {

std::string trim(const std::string& text) {
    auto space = [](unsigned char c) { return std::isspace(c) != 0; };
    auto begin = std::find_if_not(text.begin(), text.end(), space);
    auto end = std::find_if_not(text.rbegin(), text.rend(), space).base();
    if (begin >= end) return {};
    return std::string(begin, end);
}

}

int main() {
    GameFacade game;

    std::string line;
    while (std::getline(std::cin, line)) {
        line = trim(line);
        if (line.empty()) continue;
        if (line == "exit" || line == "quit") break;
        game.processInput(line);
    }
}