#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "Vector.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "HashTable.hpp"
#include "MaxHeap.hpp"

class Graph {
private:
    struct AdjNode {
        long long user_id;
        Vector<long long> neighbors;
        
        long long get_key() const { return user_id; }
        bool operator<(const AdjNode& other) const { return user_id < other.user_id; }
        bool operator==(const AdjNode& other) const { return user_id == other.user_id; }
        bool operator!=(const AdjNode& other) const { return user_id != other.user_id; }
    };

    HashTable<AdjNode, DefaultHash<long long>, 101> adj_table;
    Vector<long long> all_vertices;

public:
    Graph() = default;

    bool has_vertex(long long u) const {
        AdjNode dummy;
        dummy.user_id = u;
        return adj_table.find(dummy);
    }

    void add_vertex(long long u) {
        if (!has_vertex(u)) {
            AdjNode node;
            node.user_id = u;
            adj_table.insert(node);
            all_vertices.push_back(u);
        }
    }

    void add_edge(long long u, long long v) {
        if (u == v) return;
        add_vertex(u);
        add_vertex(v);

        AdjNode nodeU;
        if (adj_table.search(u, nodeU)) {
            bool found = false;
            for (size_t i = 0; i < nodeU.neighbors.size(); ++i) {
                if (nodeU.neighbors[i] == v) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                nodeU.neighbors.push_back(v);
                adj_table.insert(nodeU);
            }
        }

        AdjNode nodeV;
        if (adj_table.search(v, nodeV)) {
            bool found = false;
            for (size_t i = 0; i < nodeV.neighbors.size(); ++i) {
                if (nodeV.neighbors[i] == u) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                nodeV.neighbors.push_back(u);
                adj_table.insert(nodeV);
            }
        }
    }

    void remove_edge(long long u, long long v) {
        AdjNode nodeU;
        if (adj_table.search(u, nodeU)) {
            Vector<long long> new_neighbors;
            for (size_t i = 0; i < nodeU.neighbors.size(); ++i) {
                if (nodeU.neighbors[i] != v) {
                    new_neighbors.push_back(nodeU.neighbors[i]);
                }
            }
            nodeU.neighbors = new_neighbors;
            adj_table.insert(nodeU);
        }

        AdjNode nodeV;
        if (adj_table.search(v, nodeV)) {
            Vector<long long> new_neighbors;
            for (size_t i = 0; i < nodeV.neighbors.size(); ++i) {
                if (nodeV.neighbors[i] != u) {
                    new_neighbors.push_back(nodeV.neighbors[i]);
                }
            }
            nodeV.neighbors = new_neighbors;
            adj_table.insert(nodeV);
        }
    }

    bool has_edge(long long u, long long v) const {
        AdjNode nodeU;
        if (adj_table.search(u, nodeU)) {
            for (size_t i = 0; i < nodeU.neighbors.size(); ++i) {
                if (nodeU.neighbors[i] == v) return true;
            }
        }
        return false;
    }

    Vector<long long> get_neighbors(long long u) const {
        AdjNode nodeU;
        if (adj_table.search(u, nodeU)) {
            return nodeU.neighbors;
        }
        return Vector<long long>();
    }

    bool shortest_path(long long start, long long end, Vector<long long>& path) const {
        path.clear();
        if (!has_vertex(start) || !has_vertex(end)) return false;
        if (start == end) {
            path.push_back(start);
            return true;
        }

        struct ParentMapNode {
            long long id;
            long long parent_id;
            long long get_key() const { return id; }
            bool operator<(const ParentMapNode& other) const { return id < other.id; }
            bool operator==(const ParentMapNode& other) const { return id == other.id; }
            bool operator!=(const ParentMapNode& other) const { return id != other.id; }
        };

        HashTable<ParentMapNode, DefaultHash<long long>, 201> visited_parent;
        Queue<long long> q;

        q.push(start);
        ParentMapNode start_pn{start, -1};
        visited_parent.insert(start_pn);

        bool found = false;
        while (!q.empty()) {
            long long curr = q.front();
            q.pop();

            if (curr == end) {
                found = true;
                break;
            }

            Vector<long long> neighbors = get_neighbors(curr);
            for (size_t i = 0; i < neighbors.size(); ++i) {
                long long neighbor = neighbors[i];
                ParentMapNode fetched;
                if (!visited_parent.search(neighbor, fetched)) {
                    visited_parent.insert(ParentMapNode{neighbor, curr});
                    q.push(neighbor);
                }
            }
        }

        if (!found) return false;

        Vector<long long> rev_path;
        long long curr = end;
        while (curr != -1) {
            rev_path.push_back(curr);
            ParentMapNode fetched;
            if (visited_parent.search(curr, fetched)) {
                curr = fetched.parent_id;
            } else {
                break;
            }
        }

        for (long long i = static_cast<long long>(rev_path.size()) - 1; i >= 0; --i) {
            path.push_back(rev_path[static_cast<size_t>(i)]);
        }

        return true;
    }

    Vector<long long> common_friends(long long u, long long v) const {
        Vector<long long> common;
        Vector<long long> neighborsU = get_neighbors(u);
        Vector<long long> neighborsV = get_neighbors(v);

        for (size_t i = 0; i < neighborsU.size(); ++i) {
            long long fu = neighborsU[i];
            for (size_t j = 0; j < neighborsV.size(); ++j) {
                if (fu == neighborsV[j]) {
                    common.push_back(fu);
                    break;
                }
            }
        }
        return common;
    }

    struct Recommendation {
        long long user_id;
        int mutual_count;

        long long get_key() const { return user_id; }
        bool operator>(const Recommendation& other) const {
            if (mutual_count != other.mutual_count) {
                return mutual_count > other.mutual_count;
            }
            return user_id < other.user_id;
        }
        bool operator<(const Recommendation& other) const {
            if (mutual_count != other.mutual_count) {
                return mutual_count < other.mutual_count;
            }
            return user_id > other.user_id;
        }
        bool operator==(const Recommendation& other) const {
            return user_id == other.user_id;
        }
        bool operator>=(const Recommendation& other) const {
            return (*this > other) || (*this == other);
        }
        bool operator!=(const Recommendation& other) const {
            return user_id != other.user_id;
        }
    };

    Vector<long long> recommend_friends(long long u, size_t top_n) const {
        Vector<long long> direct_friends = get_neighbors(u);
        
        struct CountNode {
            long long user_id;
            int count;
            long long get_key() const { return user_id; }
            bool operator<(const CountNode& other) const { return user_id < other.user_id; }
            bool operator==(const CountNode& other) const { return user_id == other.user_id; }
            bool operator!=(const CountNode& other) const { return user_id != other.user_id; }
        };

        HashTable<CountNode, DefaultHash<long long>, 101> counts;

        for (size_t i = 0; i < direct_friends.size(); ++i) {
            long long friend_id = direct_friends[i];
            Vector<long long> friends_of_friend = get_neighbors(friend_id);
            for (size_t j = 0; j < friends_of_friend.size(); ++j) {
                long long fof = friends_of_friend[j];
                if (fof == u) continue;

                bool is_direct = false;
                for (size_t k = 0; k < direct_friends.size(); ++k) {
                    if (direct_friends[k] == fof) {
                        is_direct = true;
                        break;
                    }
                }
                if (is_direct) continue;

                CountNode cn;
                if (counts.search(fof, cn)) {
                    cn.count++;
                    counts.insert(cn);
                } else {
                    counts.insert(CountNode{fof, 1});
                }
            }
        }

        MaxHeap<Recommendation> heap;
        for (size_t i = 0; i < all_vertices.size(); ++i) {
            long long candidate = all_vertices[i];
            if (candidate == u) continue;
            bool is_direct = false;
            for (size_t k = 0; k < direct_friends.size(); ++k) {
                if (direct_friends[k] == candidate) {
                    is_direct = true;
                    break;
                }
            }
            if (is_direct) continue;

            CountNode cn;
            if (counts.search(candidate, cn)) {
                heap.insert(Recommendation{cn.user_id, cn.count});
            }
        }

        Vector<long long> result;
        size_t added = 0;
        while (!heap.empty() && added < top_n) {
            Recommendation rec = heap.extract_max();
            result.push_back(rec.user_id);
            added++;
        }

        return result;
    }
};

#endif // GRAPH_HPP
