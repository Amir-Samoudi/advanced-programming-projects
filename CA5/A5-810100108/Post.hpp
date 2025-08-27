#ifndef Post_HPP
#define Post_HPP

#include <string>
#include "constants.hpp"

using namespace std;

class Post {
public:
    Post(string title_, string message_, int id_, string image_address_);
    int get_id();
    string get_title();
    string get_message();

private:
    string title;
    string message;
    int id;
    string image_address;
};




#endif