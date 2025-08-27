#ifndef Professor_HPP
#define Professor_HPP

#include <string>
#include <vector>
#include "User.hpp"
#include "PresentedCourse.hpp"

class PresentedCourse;

using namespace std;

class Professor : public User
{
public:
    Professor(string sid_, string name_, string major_id_, string position_, string password_);
    ~Professor();
    Professor(const Professor &other);
    Professor &operator=(const Professor &other);
    bool check_time_interference(string time);
    void add_new_presented_course(PresentedCourse *presented_course);
    string get_position();
    string get_presented_courses_names();
    bool is_teaching_this_course(int course_id);
    void send_new_ta_form(string message, string course_name);

private:
    string position;
    vector<PresentedCourse *> presented_courses;
};

#endif