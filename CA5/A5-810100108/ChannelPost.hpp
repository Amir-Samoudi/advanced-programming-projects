#ifndef ChannelPost_HPP
#define ChannelPost_HPP

#include "Post.hpp"

class ChannelPost : public Post
{
public:
    ChannelPost(string title_, string message_, int id_, string image_address_, string author_name_);
    string get_author_name();

private:
    string author_name;
};

#endif