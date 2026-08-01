#ifndef POST_HPP
#define POST_HPP

#include <string>
#include <iostream>
#include "../ds/Vector.hpp"
#include "Comment.hpp"

class Post {
private:
    long long id;
    long long owner_id;
    std::string timestamp;
    std::string text;
    int reactions_count;
    Vector<Comment> comments;

public:
    Post() : id(0), owner_id(0), timestamp(""), text(""), reactions_count(0) {}
    Post(long long _id, long long _owner_id, const std::string& _ts, const std::string& _text)
        : id(_id), owner_id(_owner_id), timestamp(_ts), text(_text), reactions_count(0) {}

    long long get_key() const { return id; }
    long long get_id() const { return id; }
    long long get_owner_id() const { return owner_id; }
    std::string get_timestamp() const { return timestamp; }
    std::string get_text() const { return text; }
    int get_reactions_count() const { return reactions_count; }
    const Vector<Comment>& get_comments() const { return comments; }

    void add_reaction() { reactions_count++; }
    void add_comment(const Comment& c) { comments.push_back(c); }

    bool operator<(const Post& other) const {
        return id < other.id;
    }

    bool operator==(const Post& other) const {
        return id == other.id;
    }

    bool operator!=(const Post& other) const {
        return id != other.id;
    }

    // Para MaxHeap basado en reacciones (Top posts)
    bool operator>(const Post& other) const {
        if (reactions_count != other.reactions_count) {
            return reactions_count > other.reactions_count;
        }
        return id > other.id;
    }

    bool operator>=(const Post& other) const {
        return (*this > other) || (*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Post& p) {
        os << "Post[" << p.id << "] by User " << p.owner_id << " at " << p.timestamp << "\n"
           << "  Text: " << p.text << "\n"
           << "  Likes/Reactions: " << p.reactions_count << " | Comments: " << p.comments.size();
        return os;
    }
};

#endif // POST_HPP
