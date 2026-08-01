#ifndef SOCIAL_NETWORK_BACKEND_HPP
#define SOCIAL_NETWORK_BACKEND_HPP

#include <string>
#include <chrono>
#include "../include/ds/Vector.hpp"
#include "../include/ds/HashTable.hpp"
#include "../include/ds/AVLTree.hpp"
#include "../include/ds/MaxHeap.hpp"
#include "../include/ds/Graph.hpp"
#include "../include/models/User.hpp"
#include "../include/models/Post.hpp"
#include "../include/models/Comment.hpp"

class UserActivity {
private:
    long long user_id;
    int activity_score;
public:
    UserActivity() : user_id(0), activity_score(0) {}
    UserActivity(long long id, int score) : user_id(id), activity_score(score) {}

    long long get_key() const { return user_id; }
    long long get_user_id() const { return user_id; }
    int get_score() const { return activity_score; }

    bool operator>(const UserActivity& other) const {
        if (activity_score != other.activity_score) {
            return activity_score > other.activity_score;
        }
        return user_id < other.user_id;
    }
    bool operator>=(const UserActivity& other) const {
        return (*this > other) || (activity_score == other.activity_score && user_id == other.user_id);
    }
    bool operator<(const UserActivity& other) const {
        return activity_score < other.activity_score;
    }
    bool operator==(const UserActivity& other) const {
        return user_id == other.user_id;
    }

    friend std::ostream& operator<<(std::ostream& os, const UserActivity& ua) {
        os << "User ID: " << ua.user_id << " | Activity Score: " << ua.activity_score;
        return os;
    }
};

class SocialNetworkBackend {
private:
    HashTable<User, DefaultHash<long long>, 101> users_by_id;
    HashTable<Post, DefaultHash<long long>, 101> posts_by_id;
    Graph friendship_graph;
    Vector<long long> all_user_ids;
    Vector<long long> all_post_ids;
    long long next_post_id;
    long long next_comment_id;

public:
    SocialNetworkBackend();

    // 1. Gestión de Usuarios
    bool register_user(long long id, const std::string& name, const std::string& email, const std::string& birthdate);
    bool delete_user(long long id);
    bool find_user_by_id(long long id, User& out_user) const;
    bool find_user_by_email(const std::string& email, User& out_user) const;
    Vector<User> get_all_users() const;

    // 2. Gestión de Publicaciones
    bool create_post(long long post_id, long long owner_id, const std::string& timestamp, const std::string& text);
    bool delete_post(long long post_id);
    bool like_post(long long post_id);
    bool add_comment_to_post(long long post_id, long long author_id, const std::string& text, const std::string& timestamp);
    bool find_post(long long post_id, Post& out_post) const;
    Vector<Post> get_user_posts(long long user_id) const;

    // 3. Red de Amistad y Grafos
    bool add_friendship(long long u1, long long u2);
    bool remove_friendship(long long u1, long long u2);
    bool get_shortest_path(long long start, long long end, Vector<long long>& path) const;
    Vector<long long> get_common_friends(long long u1, long long u2) const;
    Vector<long long> get_friend_recommendations(long long user_id, size_t top_n) const;
    Vector<long long> get_friends(long long user_id) const;

    // 4. Analítica y Rankings
    Vector<UserActivity> get_top_active_users(size_t top_n) const;
    Vector<Post> get_top_liked_posts(size_t top_n) const;

    // 5. Benchmark & Generación Sintética
    void generate_synthetic_data(int num_users, int num_posts, int num_friendships);
    void run_benchmarks();
};

#endif // SOCIAL_NETWORK_BACKEND_HPP
