#include "PresentedCourse.hpp"

using namespace std;

PresentedCourse::PresentedCourse(Professor* professor_, Course* course_, int id_, string time_, 
                    string exam_date_, int capacity_, int class_number_)
{
    if (!course_->check_major_conformity(professor_->get_major_id()))
		throw invalid_argument(PERMISSION_DENIED);
    else if (professor_->check_time_interference(time_))
		throw invalid_argument(PERMISSION_DENIED);
    else {
        professor = professor_;
        course = course_;
        id = id_;
        time = time_;
        exam_date = exam_date_;
        capacity = capacity_;
        class_number = class_number_;
        professor->add_new_presented_course(this);
        channel_post_id = 1;
    }
}

PresentedCourse::PresentedCourse(const PresentedCourse& other)
    : course(other.course), professor(other.professor), id(other.id), time(other.time), 
      exam_date(other.exam_date), capacity(other.capacity), class_number(other.class_number) {
    professor->add_new_presented_course(this);
}

PresentedCourse& PresentedCourse::operator=(const PresentedCourse& other) {
    if (this == &other) {
        return *this;
    }
    course = other.course;
    professor = other.professor;
    id = other.id;
    time = other.time;
    exam_date = other.exam_date;
    capacity = other.capacity;
    class_number = other.class_number;
    professor->add_new_presented_course(this);

    return *this;
}

bool PresentedCourse::check_time_interference(string given_time)
{
    string day_1, day_2;
    int start_time_1, finish_time_1, start_time_2, finish_time_2;
    extract_time_params(time, day_1, start_time_1, finish_time_1);
    extract_time_params(given_time, day_2, start_time_2, finish_time_2);
    if (day_1 == day_2){
        if (start_time_1 <= start_time_2 && finish_time_1 > start_time_2 || 
            start_time_2 <= start_time_1 && finish_time_2 > start_time_1 )
        {
            return true;
        }
        else {
            return false;
        } 
    }
    else {
        return false;
    }
}

bool PresentedCourse::check_exam_date_interference(string given_date)
{
    int day_1, month_1, year_1;
    int day_2, month_2, year_2;
    extract_date_params(exam_date, year_1, month_1, day_1);
    extract_date_params(given_date, year_2, month_2, day_2);
    if (day_1 == day_2 && month_1 == month_2 && year_1 == year_2)
        return true;
    else
        return false;
}


void PresentedCourse::extract_time_params(string time, string& day, int& start_time, int& finish_time)
{
    size_t colonPos = time.find(':');
    day = time.substr(0, colonPos);
    string time_range = time.substr(colonPos + 1);

    size_t dashPos = time_range.find('-');

    string start_str = time_range.substr(0, dashPos);
    string finish_str = time_range.substr(dashPos + 1);

    start_time = stoi(start_str);
    finish_time = stoi(finish_str);

}

void PresentedCourse::extract_date_params(string& date, int& year, int& month, int& day) {
    size_t firstSlash = date.find(DATE_DELIMITER);
    size_t secondSlash = date.find(DATE_DELIMITER, firstSlash + 1);
    year = stoi(date.substr(0, firstSlash));
    month = stoi(date.substr(firstSlash + 1, secondSlash - firstSlash - 1));
    day = stoi(date.substr(secondSlash + 1));
}

string PresentedCourse::get_full_course_description()
{
    return to_string(id) + " " + course->get_name() + " " + to_string(capacity) + " " +
            professor->get_name() + " " + time + " " + exam_date + " " + to_string(class_number) + '\n';
}

string PresentedCourse::get_partial_course_description()
{
    return to_string(id) + " " + course->get_name() + " " + to_string(capacity) + " " + professor->get_name() + '\n';
}

int PresentedCourse::get_id()
{
    return id;
}

int PresentedCourse::get_required_semester()
{
    return course->get_prerequisite();
}

bool PresentedCourse::is_allowed_major_id(string student_major_id)
{
    return course->is_allowed_major_id(student_major_id);
}

string PresentedCourse::get_time()
{
    return time;
}
string PresentedCourse::get_exam_date()
{
    return exam_date;
}

string PresentedCourse::get_course_name()
{
    return course->get_name();
}

void PresentedCourse::enroll_new_student(Student* student)
{
    enrolled_students.push_back(student);
}

void PresentedCourse::delete_enrolled_student(Student* student)
{
    for (auto it = enrolled_students.begin(); it != enrolled_students.end();)
    {
        if ((*it)->get_id() == student->get_id())
        {
            it = enrolled_students.erase(it);
            return;
        }
        else
        {
            ++it;
        }
    }
    throw invalid_argument(NOT_FOUND);
}

void PresentedCourse::send_post_in_channel(string args, string user_id, string user_name)
{
    string title, message, image_address;
    extract_title_message_address(args, title, message, image_address);
    if (title == EMPTY_STRING || message == EMPTY_STRING)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    channel_posts.push_back(new ChannelPost(title, message, channel_post_id, image_address, user_name));
    channel_post_id++;
    send_notification(user_id);
}


void PresentedCourse::send_notification(string user_id)
{
    string course_id = to_string(id);
    string course_name = course->get_name();
    if (professor->get_id() != user_id){
        professor->add_new_notification(course_id, course_name, NEW_COURSE_POST);
    }
    for (auto ta : TA_list){
        if (ta->get_id() != user_id){
            ta->add_new_notification(course_id, course_name, NEW_COURSE_POST);
        }
    }
    for (auto student : enrolled_students){
        student->add_new_notification(course_id, course_name, NEW_COURSE_POST);
    }

}

string PresentedCourse::get_channel_info()
{
    string header = to_string(id) + ' ' + course->get_name() + ' ' + to_string(capacity) + ' ' + professor->get_name()
                    + ' ' + time + ' ' + exam_date + ' ' + to_string(class_number) + '\n';
    string posts_info = get_all_posts_info();
    return header + posts_info;
}

string PresentedCourse::get_all_posts_info()
{
    string post_info;
    for (int i = channel_posts.size() - 1; i >= 0; i--)
    {
        post_info += to_string(channel_posts[i]->get_id()) + ' ' + channel_posts[i]->get_author_name() + ' '
                     + '\"' + channel_posts[i]->get_title()+ '\"' + '\n';
    }
    return post_info;
}

string PresentedCourse::get_post_info(int post_id)
{
    string header = to_string(id) + ' ' + course->get_name() + ' ' + to_string(capacity) + ' ' + professor->get_name()
                    + ' ' + time + ' ' + exam_date + ' ' + to_string(class_number) + '\n';

    ChannelPost *matched_post = find_post_by_id(post_id);
    if (matched_post == NULL)
    {
        throw invalid_argument(NOT_FOUND);
    }
    string post_info = to_string(matched_post->get_id()) + ' ' + matched_post->get_author_name() + ' '
                     + '\"' + matched_post->get_title()+ "\" " +  '\"' + matched_post->get_message()+ '\"' + '\n';
    return header + post_info;
}

ChannelPost* PresentedCourse::find_post_by_id(int post_id)
{
    for (auto post : channel_posts)
    {
        if (post->get_id() == post_id)
            return post;
    }
    return NULL;
}


void PresentedCourse::extract_title_message_address(string input, string &title, string &message, string &image_address)
{
    title = EMPTY_STRING;
    message = EMPTY_STRING;
    image_address = NO_IMAGE;
    std::regex pattern(R"((title|message)\s*\"([^\"]*?)\"|image\s*([^\" ]+))", std::regex::icase);

    sregex_iterator it(input.begin(), input.end(), pattern);
    sregex_iterator end;

    while (it != end)
    {
        string type = (*it)[1].str();
        string content = (*it)[2].str();
        string address = (*it)[3].str();

        if (type == TITLE)
        {
            title = content;
        }
        else if (type == MESSAGE)
        {
            message = content;
        }
        else if (address != EMPTY_STRING)
        {
            image_address = address;
        }
        ++it;
    }
}