#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>

#include "SocialNetwork.hpp"

using namespace std;

void toLower(string &s)
{
    auto func = [](unsigned char c)
    {
        return std::tolower(c);
    };

    transform(s.begin(), s.end(), s.begin(), func);
}

int main()
{
    SocialNetwork facebook;

    string line;
    while (true)
    {
        getline(cin, line);
        if (line.empty())
            break;

        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "ADD_USER")
        {
            string username;
            ss >> username;
            toLower(username);

            facebook.add_user(username);
        }
        else if (cmd == "ADD_FRIEND")
        {
            string user1, user2;
            ss >> user1 >> user2;
            toLower(user1);
            toLower(user2);

            facebook.add_friend(user1, user2);
        }
        else if (cmd == "LIST_FRIENDS")
        {
            string username;
            ss >> username;
            toLower(username);

            facebook.list_friends(username);
        }
        else if (cmd == "SUGGEST_FRIENDS")
        {
            string username;
            int N;
            ss >> username >> N;
            toLower(username);

            facebook.suggest_friends(username, N);
        }
        else if (cmd == "DEGREES_OF_SEPARATION")
        {
            string user1, user2;
            ss >> user1 >> user2;
            toLower(user1);
            toLower(user2);

            cout << "DOF: " << user1 << " " << user2 << " " << facebook.degrees_of_separation(user1, user2) << endl;
        }
        else if (cmd == "ADD_POST")
        {
            string post_content, username;
            ss >> username;

            getline(ss >> ws, post_content);

            toLower(username);
            toLower(post_content);

            facebook.add_post(username, post_content);
        }
        else if (cmd == "OUTPUT_POSTS")
        {
            string username;
            int N;
            ss >> username >> N;
            toLower(username);

            facebook.output_posts(username, N);
        }
        else if (cmd == "EXIT")
        {
            break;
        }
        else
        {
            cout << "Unknown command: " << cmd << endl;
        }
    }

    return 0;
}