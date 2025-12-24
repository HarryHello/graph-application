// logger.hpp

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

namespace logger
{
    enum Level
    {
        INFOR,
        WARNN,
        DEBUG,
        ERROR
    };

    class Logger
    {
    private:
        bool do_console_output_;
        bool do_file_output_;
        std::string file_path_;
        std::ofstream log_file_;

        std::string getLevelPrefix(Level level) const;

    public:
        Logger(bool console_output = true, bool file_output = false, const std::string &file_path = "");
        ~Logger();

        static std::string timestamp();
        template <typename... Args>
        void log(Level level, Args &&...args);
        template <typename... Args>
        void print(Args &&...args);
    };

    template <typename... Args>
    void print(Args &&...args);

} // namespace logger

std::string logger::Logger::getLevelPrefix(Level level) const
{
    switch (level)
    {
    case INFOR:
        return "[INFOR]";
    case WARNN:
        return "[WARNN]";
    case DEBUG:
        return "[DEBUG]";
    case ERROR:
        return "[ERROR]";
    default:
        return "[UNKNW]";
    }
}

std::string logger::Logger::timestamp()
{
    auto now = std::chrono::system_clock::now();
    auto now_time_t = std::chrono::system_clock::to_time_t(now);
    auto now_tm = std::localtime(&now_time_t);

    std::ostringstream oss;
    oss << std::put_time(now_tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

logger::Logger::Logger(bool console_output, bool file_output, const std::string &file_path)
    : do_console_output_(console_output), do_file_output_(file_output), file_path_(file_path)
{
    if (do_file_output_ && !file_path_.empty())
    {
        log_file_.open(file_path_, std::ios::out | std::ios::app);
        if (!log_file_.is_open())
        {
            std::cerr << "Failed to open log file: " << file_path_ << std::endl;
            do_file_output_ = false;
        }
    }
}

logger::Logger::~Logger()
{
    if (log_file_.is_open())
    {
        log_file_.close();
    }
}

template <typename... Args>
void logger::Logger::log(Level level, Args &&...args)
{
    std::ostringstream oss;
    oss << timestamp() << " " << getLevelPrefix(level) << " ";

    // 递归展开参数包
    (oss << ... << std::forward<Args>(args)) << "\n";

    std::string log_message = oss.str();

    if (do_console_output_)
    {
        switch (level)
        {
        case INFOR:
            std::cout << log_message;
            break;
        case WARNN:
            std::clog << log_message;
            break;
        case DEBUG:
            std::clog << log_message;
            break;
        case ERROR:
            std::cerr << log_message;
            break;
        }
    }

    if (do_file_output_ && log_file_.is_open())
    {
        log_file_ << log_message;
        log_file_.flush();
    }
}

template <typename... Args>
void logger::Logger::print(Args &&...args)
{
    std::ostringstream oss;

    // 递归展开参数包
    (oss << ... << std::forward<Args>(args));

    std::cout << oss.str();

    if (do_file_output_ && log_file_.is_open())
    {
        log_file_ << oss.str();
        log_file_.flush();
    }
}

template <typename... Args>
void logger::print(Args &&...args)
{
    std::ostringstream oss;

    // 递归展开参数包
    (oss << ... << std::forward<Args>(args));

    std::cout << oss.str();
}