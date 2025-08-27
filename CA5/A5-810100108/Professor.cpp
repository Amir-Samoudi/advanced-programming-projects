#include "Professor.hpp"

Professor::Professor(string pid_, string name_, string major_id_, string position_, string password_)
    : User(PROFESSOR, pid_, name_, major_id_, password_)
{
    position = position_;
}

Professor::~Professor()
{
    for (PresentedCourse *course : presented_courses)
    {
        delete course;
    }
    presented_courses.clear();
}

Professor::Professor(const Professor &other)
    : User(other), position(other.position)
{
    for (PresentedCourse *course : other.presented_courses)
    {
        presented_courses.push_back(new PresentedCourse(*course));
    }
}

Professor &Professor::operator=(const Professor &other)
{
    if (this == &other)
    {
        return *this;
    }

    User::operator=(other);

    for (PresentedCourse *course : presented_courses)
    {
        delete course;
    }
    presented_courses.clear();

    position = other.position;

    for (PresentedCourse *course : other.presented_courses)
    {
        presented_courses.push_back(new PresentedCourse(*course));
    }

    return *this;
}

bool Professor::check_time_interference(string time)
{
    for (auto presented_course : presented_courses)
    {
        if (presented_course->check_time_interference(time))
            return true;
    }
    return false;
}

void Professor::add_new_presented_course(PresentedCourse *presented_course)
{
    presented_courses.push_back(presented_course);
}

string Professor::get_position()
{
    return position;
}

string Professor::get_presented_courses_names()
{
    string presented_courses_names;
    for (int i = 0; i < presented_courses.size(); i++)
    {
        presented_courses_names += presented_courses[i]->get_course_name();
        if (i != presented_courses.size() - 1)
            presented_courses_names += COMMA;
    }
    return presented_courses_names;
}

bool Professor::is_teaching_this_course(int course_id)
{
    for (auto course : presented_courses){
        if (course->get_id() == course_id)
            return true;
    }
    return false;
}

void Professor::send_new_ta_form(string message, string course_name)
{
    string image_address = NO_IMAGE;
    string title = "TA form for " + course_name +" course";
    if (message == EMPTY_STRING)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    posts.push_back(new Post(title, message, post_id, image_address));
    post_id++;
}


