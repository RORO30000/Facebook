#ifndef USER_HPP
#define USER_HPP

#include <string>
#include <iostream>

class User {
private:
    long long id;
    std::string name;
    std::string email;
    std::string birthdate;

public:
    User() : id(0), name(""), email(""), birthdate("") {}
    User(long long _id, const std::string& _name, const std::string& _email, const std::string& _birthdate)
        : id(_id), name(_name), email(_email), birthdate(_birthdate) {}

    long long get_key() const { return id; }
    long long get_id() const { return id; }
    std::string get_name() const { return name; }
    std::string get_email() const { return email; }
    std::string get_birthdate() const { return birthdate; }

    void set_name(const std::string& _name) { name = _name; }
    void set_email(const std::string& _email) { email = _email; }
    void set_birthdate(const std::string& _bd) { birthdate = _bd; }

    bool operator<(const User& other) const {
        return id < other.id;
    }

    bool operator==(const User& other) const {
        return id == other.id;
    }

    bool operator!=(const User& other) const {
        return id != other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const User& u) {
        os << "User[ID: " << u.id << ", Name: " << u.name << ", Email: " << u.email << ", Date: " << u.birthdate << "]";
        return os;
    }
};

#endif // USER_HPP
