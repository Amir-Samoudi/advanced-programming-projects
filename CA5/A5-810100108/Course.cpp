#include "Course.hpp"

Course::Course(string cid_, string name_, int credit_, int prerequisite_, vector<string> majors_id_){
    cid = cid_;
    name = name_;
    credit = credit_;
    prerequisite = prerequisite_;
    majors_id = majors_id_;
}

string Course::get_id(){
    return cid;
}

string Course::get_name(){
    return name;
}

int Course::get_prerequisite(){
    return prerequisite;
}



bool Course::check_major_conformity(string major_id){
    for (auto id : majors_id){
        if (major_id == id)
            return true;
    }
    return false;
}

bool Course::is_allowed_major_id(string student_major_id){
    for (auto major_id : majors_id){
        if (major_id == student_major_id)
            return true;
    }
    return false;
}



