#include "JsonFormatter.h"
#include "LogEvent.h"
#include <iomanip>
#include <sstream>

namespace {

std::string escapeJson(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (unsigned char symbol : text) {
        switch (symbol) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (symbol < 0x20) {
                    std::ostringstream hex;
                    hex << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                        << static_cast<int>(symbol);
                    out += hex.str();
                } else {
                    out += static_cast<char>(symbol);
                }
        }
    }
    return out;
}

std::string isoTimestamp(std::string timestamp) {
    const auto space = timestamp.find(' ');
    if (space != std::string::npos) timestamp[space] = 'T';
    return timestamp;
}

}  // namespace

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << "{\"timestamp\":\"" << escapeJson(isoTimestamp(event.timestamp()))
        << "\",\"level\":\"" << escapeJson(event.level())
        << "\",\"source\":\"" << escapeJson(event.source())
        << "\",\"message\":\"" << escapeJson(event.message()) << "\"}";
    return out.str();
}
