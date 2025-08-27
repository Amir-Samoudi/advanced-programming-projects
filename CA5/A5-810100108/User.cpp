#include "User.hpp"

User::User(string type_, string id_, string name_, string major_id_, string password_)
{
    type = type_;
    id = id_;
    name = name_;
    major_id = major_id_;
    password = password_;
    post_id = 1;
    notifications = {};
    connected_users = {};
    profile_photo = NO_IMAGE;
}

User::User(string type_, string id_, string name_, string password_)
{
    type = type_;
    id = id_;
    name = name_;
    major_id = EMPTY_STRING;
    password = password_;
    post_id = 1;
    notifications = {};
    connected_users = {};
    profile_photo = NO_IMAGE;
}

User::~User()
{
    for (Post *post : posts)
    {
        delete post;
    }
    posts.clear();
}

User::User(const User &other)
    : type(other.type), id(other.id), name(other.name), major_id(other.major_id), password(other.password), post_id(other.post_id)
{
    for (Post *post : other.posts)
    {
        posts.push_back(new Post(*post));
    }
    notifications = other.notifications;
    connected_users = other.connected_users;
}

User &User::operator=(const User &other)
{
    if (this == &other)
    {
        return *this;
    }

    for (Post *post : posts)
    {
        delete post;
    }
    posts.clear();

    type = other.type;
    id = other.id;
    name = other.name;
    major_id = other.major_id;
    password = other.password;
    post_id = other.post_id;

    for (Post *post : other.posts)
    {
        posts.push_back(new Post(*post));
    }
    notifications = other.notifications;
    connected_users = other.connected_users;

    return *this;
}

string User::get_id()
{
    return id;
}
string User::get_password()
{
    return password;
}

string User::get_user_type()
{
    return type;
}

string User::get_major_id()
{
    return major_id;
}

string User::get_name()
{
    return name;
}

void User::send_new_post(string title, string message, string image_address)
{
    if (title == EMPTY_STRING || message == EMPTY_STRING)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    if (image_address == EMPTY_STRING){
        image_address = NO_IMAGE;
    }
    posts.push_back(new Post(title, message, post_id, image_address));
    post_id++;
}

void User::delete_post(int post_id)
{
    if (post_id <= 0)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    Post *matched_post = find_post_by_id(post_id);
    if (matched_post == NULL)
    {
        throw invalid_argument(NOT_FOUND);
    }
    auto it = find(posts.begin(), posts.end(), matched_post);
    posts.erase(it);
    delete matched_post;
}

Post *User::find_post_by_id(int post_id)
{
    for (auto post : posts)
    {
        if (post->get_id() == post_id)
            return post;
    }
    return NULL;
}

int User::get_semester()
{
    return NOT_VALID_SEMESTER;
}

string User::get_posts_info()
{
    string post_info;
    for (int i = posts.size() - 1; i >= 0; i--)
    {
        post_info += to_string(posts[i]->get_id()) + " " + posts[i]->get_title() + '\n';
    }
    return post_info;
}

string User::get_post_info(string post_id)
{
    Post *matched_post = find_post_by_id(stoi(post_id));
    if (matched_post == NULL)
    {
        throw invalid_argument(NOT_FOUND);
    }
    return post_id + ' ' + matched_post->get_title() + ' ' +  matched_post->get_message() + '\n';
}

void User::add_new_connection(string user_id)
{
    for (auto connected_user : connected_users)
    {
        if (connected_user == user_id)
            throw invalid_argument(BAD_REQUEST);
    }
    connected_users.push_back(user_id);
}

vector<string> User::get_connected_users()
{
    return connected_users;
}

void User::add_new_notification(string id, string name, string message)
{
    Notification new_notif;
    new_notif.user_id = id;
    new_notif.user_name = name;
    new_notif.message = message;
    notifications.push_back(new_notif);
}

string User::get_notifications()
{
    if (notifications.empty())
        throw invalid_argument(EMPTY);

    string notifications_info;
    while (!notifications.empty())
    {
        Notification notif = notifications.back();
        notifications_info += notif.user_id + ' ' + notif.user_name + ": " + notif.message + '\n';
        notifications.pop_back();
    }
    return notifications_info;
}

void User::set_profile_photo(string photo_address)
{
    profile_photo = photo_address;
}

string User::extract_parameter_in_quot(const string& input, string keyword) {
    size_t pos = input.find(keyword);    
    if (pos == string::npos) {
        return EMPTY_STRING;
    }

    pos += keyword.length();
    while (pos < input.length() && input[pos] == ' ') {
        ++pos;
    }
    if (pos < input.length() && input[pos] == '"') {
        size_t startPos = pos;

        size_t endPos = input.find('"', pos + 1);
        if (endPos == string::npos) {

            return EMPTY_STRING;
        }
        endPos++;
        return input.substr(startPos, endPos - startPos);
    }
    return EMPTY_STRING;
}

