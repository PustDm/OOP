#pragma once
#include <string>

class Handler {
protected:
    Handler* next_ = nullptr;

public:
    Handler() = default;
    Handler(const Handler&) = delete;
    Handler& operator=(const Handler&) = delete;
    virtual ~Handler() = default;

    void setNext(Handler* next) { next_ = next; }

    virtual void handle(std::string& cmd) {
        if (next_) next_->handle(cmd);
    }
};
