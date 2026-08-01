#ifndef COMMENT_HPP
#define COMMENT_HPP

#include <string>
#include <iostream>

class Comment {
private:
    long long id;
    long long post_id;
    long long author_id;
    std::string text;
    std::string timestamp;

public:
    Comment() : id(0), post_id(0), author_id(0), text(""), timestamp("") {}
    Comment(long long _id, long long _post_id, long long _author_id, const std::string& _text, const std::string& _ts)
        : id(_id), post_id(_post_id), author_id(_author_id), text(_text), timestamp(_ts) {}

    long long get_key() const { return id; }
    long long get_id() const { return id; }
    long long get_post_id() const { return post_id; }
    long long get_author_id() const { return author_id; }
    std::string get_text() const { return text; }
    std::string get_timestamp() const { return timestamp; }

    bool operator<(const Comment& other) const { return id < other.id; }
    bool operator==(const Comment& other) const { return id == other.id; }

    friend std::ostream& operator<<(std::ostream& os, const Comment& c) {
        os << "   -> Comment[" << c.id << "] by User " << c.author_id << ": " << c.text << " (" << c.timestamp << ")";
        return os;
    }
};

#endif // COMMENT_HPP
