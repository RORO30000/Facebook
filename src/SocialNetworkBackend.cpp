#include "SocialNetworkBackend.hpp"
#include <iostream>
#include <sstream>

SocialNetworkBackend::SocialNetworkBackend() : next_post_id(1), next_comment_id(1) {}

bool SocialNetworkBackend::register_user(long long id, const std::string& name, const std::string& email, const std::string& birthdate) {
    User u(id, name, email, birthdate);
    if (users_by_id.find(u)) {
        return false; // Ya existe
    }
    users_by_id.insert(u);
    friendship_graph.add_vertex(id);
    all_user_ids.push_back(id);
    return true;
}

bool SocialNetworkBackend::delete_user(long long id) {
    User u;
    if (!find_user_by_id(id, u)) {
        return false;
    }
    users_by_id.remove(u);
    // Eliminar de all_user_ids
    Vector<long long> new_ids;
    for (size_t i = 0; i < all_user_ids.size(); ++i) {
        if (all_user_ids[i] != id) {
            new_ids.push_back(all_user_ids[i]);
        }
    }
    all_user_ids = new_ids;
    return true;
}

bool SocialNetworkBackend::find_user_by_id(long long id, User& out_user) const {
    return users_by_id.search(id, out_user);
}

bool SocialNetworkBackend::find_user_by_email(const std::string& email, User& out_user) const {
    Vector<User> all = users_by_id.get_all_elements();
    for (size_t i = 0; i < all.size(); ++i) {
        if (all[i].get_email() == email) {
            out_user = all[i];
            return true;
        }
    }
    return false;
}

Vector<User> SocialNetworkBackend::get_all_users() const {
    return users_by_id.get_all_elements();
}

bool SocialNetworkBackend::create_post(long long post_id, long long owner_id, const std::string& timestamp, const std::string& text) {
    User owner;
    if (!find_user_by_id(owner_id, owner)) {
        return false; // El usuario propietario debe existir
    }
    Post p(post_id, owner_id, timestamp, text);
    if (posts_by_id.find(p)) {
        return false;
    }
    posts_by_id.insert(p);
    all_post_ids.push_back(post_id);
    return true;
}

bool SocialNetworkBackend::delete_post(long long post_id) {
    Post p;
    if (!find_post(post_id, p)) {
        return false;
    }
    posts_by_id.remove(p);
    Vector<long long> new_pids;
    for (size_t i = 0; i < all_post_ids.size(); ++i) {
        if (all_post_ids[i] != post_id) {
            new_pids.push_back(all_post_ids[i]);
        }
    }
    all_post_ids = new_pids;
    return true;
}

bool SocialNetworkBackend::like_post(long long post_id) {
    Post p;
    if (!find_post(post_id, p)) {
        return false;
    }
    posts_by_id.remove(p);
    p.add_reaction();
    posts_by_id.insert(p);
    return true;
}

bool SocialNetworkBackend::add_comment_to_post(long long post_id, long long author_id, const std::string& text, const std::string& timestamp) {
    User author;
    if (!find_user_by_id(author_id, author)) {
        return false;
    }
    Post p;
    if (!find_post(post_id, p)) {
        return false;
    }
    posts_by_id.remove(p);
    Comment c(next_comment_id++, post_id, author_id, text, timestamp);
    p.add_comment(c);
    posts_by_id.insert(p);
    return true;
}

bool SocialNetworkBackend::find_post(long long post_id, Post& out_post) const {
    return posts_by_id.search(post_id, out_post);
}

Vector<Post> SocialNetworkBackend::get_user_posts(long long user_id) const {
    Vector<Post> all_posts = posts_by_id.get_all_elements();
    Vector<Post> user_posts;
    for (size_t i = 0; i < all_posts.size(); ++i) {
        if (all_posts[i].get_owner_id() == user_id) {
            user_posts.push_back(all_posts[i]);
        }
    }
    return user_posts;
}

bool SocialNetworkBackend::add_friendship(long long u1, long long u2) {
    User user1, user2;
    if (!find_user_by_id(u1, user1) || !find_user_by_id(u2, user2)) {
        return false;
    }
    friendship_graph.add_edge(u1, u2);
    return true;
}

bool SocialNetworkBackend::remove_friendship(long long u1, long long u2) {
    friendship_graph.remove_edge(u1, u2);
    return true;
}

bool SocialNetworkBackend::get_shortest_path(long long start, long long end, Vector<long long>& path) const {
    return friendship_graph.shortest_path(start, end, path);
}

Vector<long long> SocialNetworkBackend::get_common_friends(long long u1, long long u2) const {
    return friendship_graph.common_friends(u1, u2);
}

Vector<long long> SocialNetworkBackend::get_friend_recommendations(long long user_id, size_t top_n) const {
    return friendship_graph.recommend_friends(user_id, top_n);
}

Vector<long long> SocialNetworkBackend::get_friends(long long user_id) const {
    return friendship_graph.get_neighbors(user_id);
}

Vector<UserActivity> SocialNetworkBackend::get_top_active_users(size_t top_n) const {
    Vector<User> users = get_all_users();
    Vector<Post> all_posts = posts_by_id.get_all_elements();

    MaxHeap<UserActivity> heap;

    for (size_t i = 0; i < users.size(); ++i) {
        long long uid = users[i].get_id();
        int posts_count = 0;
        int comments_count = 0;

        for (size_t j = 0; j < all_posts.size(); ++j) {
            if (all_posts[j].get_owner_id() == uid) {
                posts_count++;
                comments_count += static_cast<int>(all_posts[j].get_comments().size());
            } else {
                const Vector<Comment>& comms = all_posts[j].get_comments();
                for (size_t k = 0; k < comms.size(); ++k) {
                    if (comms[k].get_author_id() == uid) {
                        comments_count++;
                    }
                }
            }
        }

        Vector<long long> friends = friendship_graph.get_neighbors(uid);
        int friends_count = static_cast<int>(friends.size());

        int score = posts_count * 3 + comments_count * 2 + friends_count * 1;
        heap.insert(UserActivity(uid, score));
    }

    Vector<UserActivity> result;
    size_t added = 0;
    while (!heap.empty() && added < top_n) {
        result.push_back(heap.extract_max());
        added++;
    }
    return result;
}

Vector<Post> SocialNetworkBackend::get_top_liked_posts(size_t top_n) const {
    Vector<Post> all_posts = posts_by_id.get_all_elements();
    MaxHeap<Post> heap;

    for (size_t i = 0; i < all_posts.size(); ++i) {
        heap.insert(all_posts[i]);
    }

    Vector<Post> result;
    size_t added = 0;
    while (!heap.empty() && added < top_n) {
        result.push_back(heap.extract_max());
        added++;
    }
    return result;
}

void SocialNetworkBackend::generate_synthetic_data(int num_users, int num_posts, int num_friendships) {
    std::cout << "[Synthetic Generator] Generando " << num_users << " usuarios, " << num_posts << " publicaciones y " << num_friendships << " amistades...\n";
    
    // Generar usuarios
    for (int i = 1; i <= num_users; ++i) {
        long long uid = static_cast<long long>(i);
        std::string name = "User_" + std::to_string(i);
        std::string email = "user" + std::to_string(i) + "@fb.com";
        std::string date = "2026-01-01";
        register_user(uid, name, email, date);
    }

    // Generar publicaciones
    for (int i = 1; i <= num_posts; ++i) {
        long long pid = static_cast<long long>(i);
        long long owner_id = static_cast<long long>((i % num_users) + 1);
        std::string ts = "2026-07-31 12:00:00";
        std::string text = "Esta es la publicacion sintetica numero " + std::to_string(i);
        create_post(pid, owner_id, ts, text);
        
        // Agregar algunas reacciones aleatorias
        int likes = (i * 17) % 50;
        for (int l = 0; l < likes; ++l) {
            like_post(pid);
        }
    }

    // Generar amistades
    for (int i = 0; i < num_friendships; ++i) {
        long long u1 = static_cast<long long>((i * 31) % num_users + 1);
        long long u2 = static_cast<long long>((i * 97) % num_users + 1);
        if (u1 != u2) {
            add_friendship(u1, u2);
        }
    }
    std::cout << "[Synthetic Generator] ¡Datos sintéticos generados exitosamente!\n";
}

void SocialNetworkBackend::run_benchmarks() {
    std::cout << "\n========================================\n";
    std::cout << "      BENCHMARK DE RENDIMIENTO (C++)    \n";
    std::cout << "========================================\n";

    SocialNetworkBackend bench_net;
    int N = 5000;

    // 1. Inserción de usuarios
    auto start_time = std::chrono::high_resolution_clock::now();
    for (int i = 1; i <= N; ++i) {
        bench_net.register_user(i, "BenchUser" + std::to_string(i), "b" + std::to_string(i) + "@test.com", "2026-01-01");
    }
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration_insert = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    std::cout << "1. Inserción de " << N << " usuarios (Tabla Hash + AVL): " << duration_insert << " ms\n";

    // 2. Búsqueda de usuarios por ID
    start_time = std::chrono::high_resolution_clock::now();
    for (int i = 1; i <= N; i += 5) {
        User u;
        bench_net.find_user_by_id(i, u);
    }
    end_time = std::chrono::high_resolution_clock::now();
    auto duration_search = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    std::cout << "2. Búsqueda de " << (N / 5) << " usuarios por ID (O(1) Hash / O(log n) AVL): " << duration_search << " ms\n";

    // 3. Creación de conexiones de amistad (Grafo)
    start_time = std::chrono::high_resolution_clock::now();
    for (int i = 1; i < N; ++i) {
        bench_net.add_friendship(i, i + 1);
        if (i + 5 <= N) {
            bench_net.add_friendship(i, i + 5);
        }
    }
    end_time = std::chrono::high_resolution_clock::now();
    auto duration_graph = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    std::cout << "3. Creación de conexiones de amistad en Grafo: " << duration_graph << " ms\n";

    // 4. BFS (Camino más corto)
    start_time = std::chrono::high_resolution_clock::now();
    Vector<long long> path;
    bench_net.get_shortest_path(1, N, path);
    end_time = std::chrono::high_resolution_clock::now();
    auto duration_bfs = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();
    std::cout << "4. Búsqueda BFS de camino más corto (1 -> " << N << "): " << duration_bfs << " us (Pasos: " << path.size() << ")\n";

    std::cout << "========================================\n\n";
}
