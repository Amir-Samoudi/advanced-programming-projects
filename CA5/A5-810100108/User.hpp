#ifndef User_HPP
#define User_HPP

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <regex>
#include "constants.hpp"
#include "Post.hpp"
#include "Notification.hpp"

using namespace std;

class User
{
public:
    User(string type_, string id_, string name_, string major_id_, string password_);
    User(string type_, string id_, string name_, string password_);
    ~User();
    User(const User &other);
    User &operator=(const User &other);
    string get_id();
    string get_password();
    string get_user_type();
    string get_major_id();
    string get_name();
    void send_new_post(string title, string message, string image_address);
    void delete_post(int post_id);
    virtual int get_semester();
    string get_posts_info();
    string get_post_info(string post_id);
    void add_new_connection(string user_id);
    vector<string> get_connected_users();
    void add_new_notification(string id, string name, string message);
    string get_notifications();
    void set_profile_photo(string photo_address);

private:
    string type;
    string id;
    string name;
    string major_id;
    string password;
    vector<Notification> notifications;
    vector<string> connected_users;
    string profile_photo;
    Post *find_post_by_id(int post_id);

protected:
    int post_id;
    vector<Post *> posts;
    string extract_parameter_in_quot(const string& input, string keyword);
    
};

#endif