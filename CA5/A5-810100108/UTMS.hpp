#ifndef UTMS_HPP
#define UTMS_HPP

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iterator>
#include "constants.hpp"
#include "Major.hpp"
#include "Course.hpp"
#include "User.hpp"
#include "Student.hpp"
#include "Professor.hpp"
#include "Notification.hpp"

using namespace std;

class UTMS
{
public:
    UTMS();
    ~UTMS();
    UTMS(const UTMS &other);
    UTMS &operator=(const UTMS &other);
    void add_new_major(vector<string> parsed_words);
    void add_new_student(vector<string> parsed_words);
    void add_new_course(vector<string> parsed_words);
    void add_new_professor(vector<string> parsed_words);
    string get_request_handler(string new_command);
    string put_request_handler(string new_command);
    string post_request_handler(string new_command);
    string delete_request_handler(string new_command);


private:
    int presented_course_id;
    vector<PresentedCourse *> presented_courses;
    vector<Major *> majors;
    vector<Course *> courses;
    vector<Student *> students;
    vector<Professor *> professors;

    User *system_user;
    User *logged_in_user;
    void clear_data();
    vector<string> parse_line(string line, char delimeter);
    vector<string> split_args_to_tokens(string args);

    Student *find_student_by_id(const vector<Student *> &students, string id);
    Professor *find_professor_by_id(const vector<Professor *> &professors, string id);
    Course *find_course_by_id(const vector<Course *> &courses, string id);
    PresentedCourse *find_presented_course_by_id(const vector<PresentedCourse *> &presented_courses, int id);
    Major *find_major_by_id(string major_id);
    void login_handler(const vector<string> &tokens);
    string extract_one_parameter(const vector<string> &tokens, string key);
    void logout_handler();
    void create_course(vector<string> &tokens);
    string get_presented_courses(const vector<string>& tokens);
    void send_new_post(string args);
    void delete_post(const vector<string> &tokens);
    void enroll_course(const vector<string>& tokens);
    void delete_enrolled_course(const vector<string> &tokens);
    string get_enrolled_courses();
    string get_personal_page_info(const vector<string> &tokens);
    string get_post_info(const vector<string> &tokens);
    void handle_new_connection(const vector<string> &tokens);
    void send_notification(vector<string> connections, string id, string name, string message);
    string get_notifications();
    void set_profile_photo(const vector<string> &tokens);
    void send_course_post(string args);
    string get_channel_info(const vector<string> &tokens);
    string get_channel_post_info(const vector<string> &tokens);
    bool is_valid_id(string id);
    bool check_student_professor_logged_in();
    void send_ta_form(string args);
    string extract_parameter_in_quot(const string& input, string keyword);



    
};

#endif