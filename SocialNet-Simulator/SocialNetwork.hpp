#ifndef SOCIALNETWORK_HPP
#define SOCIALNETWORK_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <queue>

#include "avl.hpp"
#include "Post.hpp"

class SocialNetwork
{
private:
    std::unordered_map<std::string, AVLTree<std::string>> adj;
    struct PostCreatedAtGreater
    {
        bool operator()(const Post &a, const Post &b) const
        {
            if (a.created_at() != b.created_at())
                return a.created_at() > b.created_at(); // newer first
            // Tiebreaker to maintain strict weak ordering when timestamps equal
            return a.content() < b.content();
        }
    };
    std::unordered_map<std::string, AVLTree<Post, PostCreatedAtGreater>> posts;

public:
    SocialNetwork() = default;
    ~SocialNetwork() = default;

    static bool cmp(const std::pair<std::string, int> &a, const std::pair<std::string, int> &b)
    {
        if (a.second != b.second)
            return a.second > b.second;
        return a.first < b.first;
    }

    void add_user(const std::string &u)
    {
        if (adj.count(u))
        {
            std::cout << "Error: User " << u << " already exists." << std::endl;
        }
        else
        {
            adj[u] = AVLTree<std::string>();
            posts[u] = AVLTree<Post, PostCreatedAtGreater>();
            std::cout << "User " << u << " added." << std::endl;
        }
    }

    void add_friend(const std::string &u, const std::string &v)
    {
        if (u == v)
        {
            std::cout << "Error: A user cannot befriend themselves." << std::endl;
            return;
        }

        if (adj.count(u) == 0)
        {
            std::cout << "Error: User " << u << " not found." << std::endl;
            return;
        }

        if (adj.count(v) == 0)
        {
            std::cout << "Error: User " << v << " not found." << std::endl;
            return;
        }

        // Check if already friends using AVL search
        if (adj[u].search(v))
        {
            std::cout << "Error: Users " << u << " and " << v << " are already friends." << std::endl;
            return;
        }

        // Add undirected friendship
        adj[u].insert(v);
        adj[v].insert(u);

        std::cout << "Friendship between " << u << " and " << v << " added." << std::endl;
    }

    void list_friends(const std::string &u)
    {
        if (adj.count(u) == 0)
        {
            std::cout << "Error: User " << u << " not found." << std::endl;
            return;
        }

        std::vector<std::string> friends;
        friends = adj[u].inorder();

        if (friends.empty())
        {
            std::cout << u << " has no friends." << std::endl;
        }
        else
        {
            std::cout << "Friends of " << u << ": ";

            int m = static_cast<int>(friends.size());
            for (int i = 0; i < m; i++)
            {
                std::cout << friends[i];
                if (i != m - 1)
                    std::cout << ", ";
            }
            std::cout << std::endl;
        }
    }

    void suggest_friends(const std::string &u, int N)
    {
        if (adj.count(u) == 0)
        {
            std::cout << "Error: User " << u << " not found." << std::endl;
            return;
        }

        if (N > 0)
        {
            std::unordered_map<std::string, int> mutual_friend_count;
            std::vector<std::string> user_friends = adj[u].inorder();

            for (const auto &v : user_friends)
            {
                std::vector<std::string> friends_of_friend = adj[v].inorder();
                for (const auto &w : friends_of_friend)
                {
                    if (w != u && !adj[u].search(w))
                    {
                        mutual_friend_count[w]++;
                    }
                }
            }

            auto it = mutual_friend_count.begin();
            std::vector<std::pair<std::string, int>> suggestions;
            while (it != mutual_friend_count.end())
            {
                suggestions.push_back({it->first, it->second});
                it++;
            }

            sort(suggestions.begin(), suggestions.end(), cmp);
            int m = static_cast<int>(suggestions.size());

            std::cout << "Suggested friends of " << u << ": ";

            for (int i = 0; i < std::min(N, m); i++)
            {
                std::cout << suggestions[i].first;
                if (i != std::min(N, m) - 1)
                    std::cout << ", ";
            }

            std::cout << std::endl;
        }
    }

    int degrees_of_separation(const std::string &u, const std::string &v)
    {
        if (u == v)
            return 0;

        auto itU = adj.find(u);
        auto itV = adj.find(v);
        if (itU == adj.end() || itV == adj.end())
            return -1;

        std::unordered_map<std::string, int> dist;
        std::queue<std::string> q;
        dist[u] = 0;
        q.push(u);

        while (!q.empty())
        {
            std::string cur = q.front();
            q.pop();

            int dcur = dist[cur];
            if (cur == v)
                return dcur;

            const auto it = adj.find(cur);
            if (it == adj.end())
                continue;
            const std::vector<std::string> neighbors = it->second.inorder();
            for (const std::string &w : neighbors)
            {
                if (dist.find(w) == dist.end())
                {
                    dist[w] = dcur + 1;
                    q.push(w);
                }
            }
        }
        return -1;
    }

    void add_post(const std::string &u, const std::string &post_content)
    {
        Post p(post_content);
        if (posts.count(u) == 0)
        {
            std::cout << "Error: User " << u << " not found." << std::endl;
            return;
        }

        posts[u].insert(p);
        std::cout << "Post added for user " << u << "." << std::endl;
    }

    void output_posts(const std::string &u, int N)
    {
        if (adj.count(u) == 0)
        {
            std::cout << "Error: User " << u << " not found." << std::endl;
            return;
        }

        std::vector<Post> all = posts[u].inorder(); // now descending (newest first)
        int total = static_cast<int>(all.size());
        int limit;
        if (N == -1)
            limit = total;
        else if (N < 0)
            limit = 0;
        else
            limit = std::min(N, total);

        if (limit == 0)
        {
            std::cout << "No posts for " << u << "." << std::endl;
            return;
        }

        std::cout << "Recent posts of " << u << ": ";
        for (int i = 0; i < limit; ++i)
        {
            std::cout << all[i].content();
            if (i != limit - 1)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif