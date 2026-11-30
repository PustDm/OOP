#pragma once
#include "Handler.h"
#include <iostream>
#include <string>

class UnknownHandler : public Handler {
public:
    void handle(std::string& cmd) override {
        std::cout << "[результат] Неизвестная команда: \"" << cmd
                  << "\". Введите help.\n";
    }
};
