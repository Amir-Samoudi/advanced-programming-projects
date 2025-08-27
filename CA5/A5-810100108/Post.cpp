#include "Post.hpp"

Post::Post(string title_, string message_, int id_, string image_address_ = NO_IMAGE)
{
    title = title_;
    message = message_;
    id = id_;
    image_address = image_address_;
}

int Post::get_id()
{
    return id;
}

string Post::get_title()
{
    return title;
}

string Post::get_message()
{
    return message;
}

