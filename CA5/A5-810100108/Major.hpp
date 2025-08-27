#ifndef Major_HPP
#define Major_HPP

#include <string>
#include <vector>

using namespace std;

class Major
{
public:
    Major(string mid_, string major_);
    string get_id();
    string get_name();

private:
    string mid;
    string major;
};

#endif