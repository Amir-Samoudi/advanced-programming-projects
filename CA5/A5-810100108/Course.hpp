#ifndef Course_HPP
#define Course_HPP

#include <string>
#include <vector>

using namespace std;

class Course {
public:
    Course(string cid_, string name_, int credit_, int prerequisite_, vector<string> majors_id_);
    string get_id();
    string get_name();
    int get_prerequisite();
    bool check_major_conformity(string major_id);
    bool is_allowed_major_id(string student_major_id);
    
private:
    string cid;
    string name;
    int credit;
    int prerequisite;
    vector<string> majors_id;
};



#endif