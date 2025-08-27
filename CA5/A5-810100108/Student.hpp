#ifndef Student_HPP
#define Student_HPP

#include <string>
#include <vector>
#include "User.hpp"
#include "PresentedCourse.hpp"

class PresentedCourse;

using namespace std;

class Student : public User
{
public:
    Student(string sid_, string name_, string major_id_, int semester_, string password_);
    ~Student();
    Student(const Student &other);
    Student &operator=(const Student &other);
    int get_semester();
    bool check_course_time_interference(string course_time);
    bool check_course_exam_date_interference(string course_time);
    void enroll_new_course(PresentedCourse *course);
    void delete_enrolled_course(int course_id);
    string get_enrolled_courses();
    string get_enrolled_courses_names();
    bool is_teacher_assistant(int course_id);
    bool is_enrolled_in_course(int course_id);

private:
    int semester;
    vector<PresentedCourse *> enrolled_courses;
    vector<PresentedCourse *> TA_courses;
};

#endif