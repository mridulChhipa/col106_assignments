# Social Network — How to Build and Use

This project implements:
- A generic templated AVL tree (`avl.hpp`) with custom comparator support and in-order traversal
- A simple social network wrapper (`SocialNetwork.hpp`) using AVL sets for friends and time-ordered posts
- A `Post` type (`Post.hpp`) that stores `content` and a `created_at` timestamp
- An optional generic `Graph.hpp` (not required for running the social features)

The code is header-only except for your program entry point. You can write a tiny `main.cpp` (example below) that reads commands and calls the `SocialNetwork` APIs.

## Requirements
- C++17 compiler (GCC/Clang/MSVC). On Windows, MinGW-w64 g++ or MSVC (Visual Studio Build Tools) works.

## Build (Windows, cmd.exe)
- If you already have a `main.cpp` that includes and uses `SocialNetwork.hpp`:

```bat
rem Compile with g++
g++ -std=c++17 -O2 main.cpp -o social.exe

rem Run with input redirection
social.exe < input.txt > output.txt
```

If you use MSVC from a Developer Command Prompt:

```bat
cl /std:c++17 /O2 main.cpp
main.exe < input.txt > output.txt
```

> Note: The project is header-only; ensure `main.cpp` lives in the same folder or uses proper include paths.

## Supported commands (intended interface)
These map directly to the methods in `SocialNetwork`.

- `ADD_USER <u>`
  - Adds a user `u`. Prints an error if the user already exists.

- `ADD_FRIEND <u> <v>`
  - Adds an undirected friendship between `u` and `v`. Prints errors if users don’t exist, self-friend, or already friends.

- `LIST_FRIENDS <u>`
  - Prints the friends of `u` in sorted order (lexicographic by name).

- `SUGGEST_FRIENDS <u> <N>`
  - Suggests up to `N` users based on mutual friends (sorted by count desc, then name asc).

- `DEGREES_OF_SEPARATION <u> <v>`
  - Computes the length of the shortest path between `u` and `v` via BFS over the friend graph; prints `-1` if no path.

- `ADD_POST <u> <content>`
  - Adds a post for `u` with the given content and a timestamp set to `now`.
  - Tip: Keep `<content>` a single token (no spaces) unless your parser handles quoted strings.

- `OUTPUT_POSTS <u> <N>`
  - Outputs the most recent `N` posts of `u` in reverse chronological order (newest first). If `N` is `-1`, outputs all posts. If fewer than `N` posts exist, outputs all.

Internally, posts are kept in an `AVLTree<Post, PostCreatedAtGreater>` where the comparator orders newest-first; an in-order traversal already returns posts from newest to oldest.

## Example `main.cpp` (minimal parser)
Below is a simple driver that supports the commands above. Save as `main.cpp` next to the headers if you don’t already have one.

```cpp
#include <bits/stdc++.h>
#include "SocialNetwork.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    SocialNetwork sn;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "ADD_USER") {
            std::string u; std::cin >> u; sn.add_user(u);
        } else if (cmd == "ADD_FRIEND") {
            std::string u, v; std::cin >> u >> v; sn.add_friend(u, v);
        } else if (cmd == "LIST_FRIENDS") {
            std::string u; std::cin >> u; sn.list_friends(u);
        } else if (cmd == "SUGGEST_FRIENDS") {
            std::string u; int N; std::cin >> u >> N; sn.suggest_friends(u, N);
        } else if (cmd == "DEGREES_OF_SEPARATION") {
            std::string u, v; std::cin >> u >> v; 
            int d = sn.degrees_of_separation(u, v);
            std::cout << d << "\n";
        } else if (cmd == "ADD_POST") {
            std::string u, content; std::cin >> u >> content; sn.add_post(u, content);
        } else if (cmd == "OUTPUT_POSTS") {
            std::string u; int N; std::cin >> u >> N; sn.output_posts(u, N);
        } else {
            // Unknown command: consume rest of line and optionally report
            std::string rest; std::getline(std::cin, rest);
        }
    }
    return 0;
}
```

## Sample run
With `input.txt`:

```text
ADD_USER A
ADD_USER B
ADD_FRIEND A B
LIST_FRIENDS A
ADD_POST A Hello
ADD_POST A World
OUTPUT_POSTS A 1
DEGREES_OF_SEPARATION A B
```

Run and capture output:

```bat
social.exe < input.txt > output.txt
```

This prints:

```text
User A added.
User B added.
Friendship between A and B added.
Friends of A: B
Post added for user A.
Post added for user A.
Recent posts of A: World
0
```

## Notes
- No `using namespace std;` is used in headers to avoid polluting includers.
- `avl.hpp` exposes `inorder()` that returns a vector of keys ordered by its comparator.
- Posts comparator is reverse chronological (newest first) with a content tie-breaker for stability.
- If you need multi-word post content, extend the parser to read the rest of the line after the username.
