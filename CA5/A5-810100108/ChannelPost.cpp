#include "ChannelPost.hpp"

ChannelPost::ChannelPost(string title_, string message_, int id_, string image_address_, string author_name_) 
            : Post(title_, message_, id_, image_address_)
{
    author_name = author_name_;
}

string ChannelPost::get_author_name()
{
    return author_name;
}