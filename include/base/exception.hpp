#ifndef HTTP_EXCEPTION_HPP
#define HTTP_EXCEPTION_HPP

#include <string>

class InvalidParameterException : public std::exception {
private:
    std::string message_;
public:
    InvalidParameterException(const std::string& msg) : message_(msg) {}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

#endif // HTTP_EXCEPTION_HPP