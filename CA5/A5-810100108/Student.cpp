#include "Student.hpp"

Student::Student(string sid_, string name_, string major_id_, int semester_, string password_)
    : User(STUDENT, sid_, name_, major_id_, password_)
{
    semester = semester_;
    
}

Student::~Student()
{
    for (PresentedCourse *course : enrolled_courses)
    {
        delete course;
    }
    enrolled_courses.clear();
}

Student::Student(const Student &other)
    : User(other), semester(other.semester)
{
    for (PresentedCourse *course : other.enrolled_courses)
    {
        enrolled_courses.push_back(new PresentedCourse(*course));
    }
}

Student &Student::operator=(const Student &other)
{
    if (this == &other)
    {
        return *this;
    }

    User::operator=(other);

    for (PresentedCourse *course : enrolled_courses)
    {
        delete course;
    }
    enrolled_courses.clear();

    semester = other.semester;

    for (PresentedCourse *course : other.enrolled_courses)
    {
        enrolled_courses.push_back(new PresentedCourse(*course));
    }

    return *this;
}

int Student::get_semester()
{
    return semester;
}

bool Student::check_course_time_interference(string course_time)
{
    for (auto enrolled_course : enrolled_courses)
    {
        if (enrolled_course->check_time_interference(course_time))
            return true;
    }
    return false;
}

bool Student::check_course_exam_date_interference(string course_time)
{
    for (auto enrolled_course : enrolled_courses)
    {
        if (enrolled_course->check_exam_date_interference(course_time))
            return true;
    }
    return false;
}

void Student::enroll_new_course(PresentedCourse *course)
{
    enrolled_courses.push_back(course);
}

void Student::delete_enrolled_course(int course_id)
{
    for (auto it = enrolled_courses.begin(); it != enrolled_courses.end();)
    {
        if ((*it)->get_id() == course_id)
        {
            it = enrolled_courses.erase(it);
            return;
        }
        else
        {
            ++it;
        }
    }
    throw invalid_argument(NOT_FOUND);
}

string Student::get_enrolled_courses()
{
    string enrolled_courses_report = EMPTY_STRING;
    if (enrolled_courses.size() == 0)
    {
        throw invalid_argument(EMPTY);
    }
    for (auto enrolled_course : enrolled_courses)
    {
        enrolled_courses_report += enrolled_course->get_full_course_description();
    }
    return enrolled_courses_report;
}

string Student::get_enrolled_courses_names()
{
    string enrolled_courses_names;
    for (int i = 0; i < enrolled_courses.size(); i++)
    {
        enrolled_courses_names += enrolled_courses[i]->get_course_name();
        if (i != enrolled_courses.size() - 1)
            enrolled_courses_names += COMMA;
    }
    return enrolled_courses_names;
}


bool Student::is_teacher_assistant(int course_id)
{
    for (auto course : TA_courses){
        if (course->get_id() == course_id)
            return true;
    }
    return false;
}

bool Student::is_enrolled_in_course(int course_id)
{
    for (auto course : enrolled_courses){
        if (course->get_id() == course_id)
            return true;
    }
    return false;
}
