#include <iostream>
#include <string>
#include <deque>
#include <ctime>
#include <iomanip>

enum LogLevel { LOG_NORMAL, LOG_NOTICE, LOG_ERROR };

class Log {
public:
    static Log* Instance() { static Log inst; return &inst; }

    void message(LogLevel level, const std::string& msg) {
        m_events.push_back({std::time(nullptr), level, msg});
        if (m_events.size() > 10) m_events.pop_front();
    }

    void print() {
        for (const auto& e : m_events) {
            std::tm tm = *std::localtime(&e.time);
            std::cout << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
                      << " [" << name(e.level) << "] " << e.msg << "\n";
        }
    }

private:
    Log() = default;
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;

    struct Event { std::time_t time; LogLevel level; std::string msg; };

    static const char* name(LogLevel l) {
        switch (l) {
            case LOG_NORMAL: return "NORMAL";
            case LOG_NOTICE: return "NOTICE";
            case LOG_ERROR:  return "ERROR";
        }
        return "?";
    }

    std::deque<Event> m_events;
};


int main() {
    Log* log = Log::Instance();
    log->message(LOG_NORMAL, "program loaded");
    log->message(LOG_NOTICE, "config not found, using defaults");
    log->message(LOG_ERROR,  "error happens! help me!");
    log->print();
}
