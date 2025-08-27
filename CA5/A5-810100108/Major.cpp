#include "Major.hpp"

Major::Major(string mid_, string major_)
{
    mid = mid_;
    major = major_;
}

string Major::get_name()
{
    return major;
}

string Major::get_id()
{
    return mid;
}
