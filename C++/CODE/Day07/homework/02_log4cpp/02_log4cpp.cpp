#include "01_log4cpp.h"
#include <log4cpp/FileAppender.hh>
#include <sstream>

Logger* Logger::_pInstance = nullptr;

Logger::Logger() {
    // 创建日志布局
    _layout = new PatternLayout();
    _layout->setConversionPattern("%d{%Y-%m-%d %H:%M:%S} [%p] %m%n");

    // 控制台输出
    _consoleAppender = new OstreamAppender("console", &std::cout);
    _consoleAppender->setLayout(_layout);

    // 文件输出 (日志文件名为app.log)
    _fileAppender = new FileAppender("file", "app.log");
    _fileAppender->setLayout(_layout);

    // 创建主日志器
    _category = &Category::getRoot();
    _category->setPriority(Priority::DEBUG);
    _category->addAppender(_consoleAppender);
    _category->addAppender(_fileAppender);
}

Logger::~Logger() {
    Category::shutdown();  // 清理log4cpp资源
    delete _layout;
    delete _consoleAppender;
    delete _fileAppender;
}

Logger* Logger::getInstance() {
    if (!_pInstance) {
        _pInstance = new Logger();
    }
    return _pInstance;
}

void Logger::destroy() {
    delete _pInstance;
    _pInstance = nullptr;
}

// 日志记录函数实现
void Logger::log(Priority::Value level, const char* file, int line, const char* func, const std::string& msg) {
    std::ostringstream oss;
    oss << "[" << file << ":" << line << "][" << func << "] " << msg;
    _category->log(level, oss.str());
}

void Logger::warn(const char* file, int line, const char* func, const std::string& msg) {
    log(Priority::WARN, file, line, func, msg);
}

void Logger::error(const char* file, int line, const char* func, const std::string& msg) {
    log(Priority::ERROR, file, line, func, msg);
}

void Logger::debug(const char* file, int line, const char* func, const std::string& msg) {
    log(Priority::DEBUG, file, line, func, msg);
}

void Logger::info(const char* file, int line, const char* func, const std::string& msg) {
    log(Priority::INFO, file, line, func, msg);
}
