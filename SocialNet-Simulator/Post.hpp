#ifndef POST_HPP
#define POST_HPP

#include <string>
#include <chrono>

class Post {
private:
    std::string content_;
    std::chrono::system_clock::time_point created_at_;

public:
    Post() : content_(), created_at_(std::chrono::system_clock::now()) {}
    explicit Post(std::string content)
        : content_(content), created_at_(std::chrono::system_clock::now()) {}

    const std::string& content() const { return content_; }
    const std::chrono::system_clock::time_point& created_at() const { return created_at_; }
};

#endif // POST_HPP
