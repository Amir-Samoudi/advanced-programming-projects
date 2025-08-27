#ifndef PresentedCourse_HPP
#define PresentedCourse_HPP

#include <string>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include "Course.hpp"
#include "Professor.hpp"
#include "Student.hpp"
#include "ChannelPost.hpp"

class Professor;
class Student;

using namespace std;

class PresentedCourse {
public:
    PresentedCourse(Professor* professor_, Course* course_, int id_, string time_, 
                    string exam_date_, int capacity_, int class_number_);
    PresentedCourse(const PresentedCourse& other);
    PresentedCourse& operator=(const PresentedCourse& other);
    bool check_time_interference(string time);
    bool check_exam_date_interference(string exam_date);
    string get_full_course_description();
    string get_partial_course_description();
    int get_id();
    int get_required_semester();
    bool is_allowed_major_id(string student_major_id);
    string get_time();
    string get_exam_date();
    string get_course_name();
    void enroll_new_student(Student* student);
    void delete_enrolled_student(Student* student);
    void send_post_in_channel(string args, string user_id, string user_name);
    string get_channel_info();
    string get_post_info(int post_id);

private:
    Course* course;
    Professor* professor;
    int id;
    string time;
    string exam_date;
    int capacity;
    int class_number;
    vector<Student* > enrolled_students;
    vector<Student* > TA_list;
    vector<ChannelPost*> channel_posts;
    int channel_post_id;
    void extract_time_params(string time, string& day, int& start_time, int& finish_time);
    void extract_date_params(string& date, int& year, int& month, int& day);
    void extract_title_message_address(string input, string &title, string &message, string &image_address);
    void send_notification(string user_id);
    string get_all_posts_info();
    ChannelPost* find_post_by_id(int post_id);
};

#endif