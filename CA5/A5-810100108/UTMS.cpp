#include "UTMS.hpp"

using namespace std;

UTMS::UTMS()
{
    system_user = new User(SYSTEM_USER, SYSTEM_USER_ID, SYSTEM_USER_NAME, SYSTEM_USER_PASS);
    logged_in_user = NULL;
    presented_course_id = 1;
}

UTMS::~UTMS()
{
    clear_data();
    delete system_user;
}

UTMS::UTMS(const UTMS &other)
    : presented_course_id(other.presented_course_id),
      system_user(new User(*other.system_user)),
      logged_in_user(other.logged_in_user ? new User(*other.logged_in_user) : nullptr)
{

    for (auto &course : other.presented_courses)
        presented_courses.push_back(new PresentedCourse(*course));

    for (auto &major : other.majors)
        majors.push_back(new Major(*major));

    for (auto &course : other.courses)
        courses.push_back(new Course(*course));

    for (auto &student : other.students)
        students.push_back(new Student(*student));

    for (auto &professor : other.professors)
        professors.push_back(new Professor(*professor));
}

UTMS &UTMS::operator=(const UTMS &other)
{
    if (this == &other)
        return *this;

    clear_data();

    presented_course_id = other.presented_course_id;
    system_user = new User(*other.system_user);
    logged_in_user = other.logged_in_user ? new User(*other.logged_in_user) : nullptr;

    for (auto &course : other.presented_courses)
        presented_courses.push_back(new PresentedCourse(*course));

    for (auto &major : other.majors)
        majors.push_back(new Major(*major));

    for (auto &course : other.courses)
        courses.push_back(new Course(*course));

    for (auto &student : other.students)
        students.push_back(new Student(*student));

    for (auto &professor : other.professors)
        professors.push_back(new Professor(*professor));

    return *this;
}

void UTMS::clear_data()
{
    presented_courses.clear();
    majors.clear();
    courses.clear();
    students.clear();
    professors.clear();
}

void UTMS::add_new_major(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_MAJOR_PARAMS)
    {
        string mid = parsed_words[0];
        string major_name = parsed_words[1];
        majors.push_back(new Major(mid, major_name));
    }
    else
        cerr << INVALID_CSV_DATA;
}

void UTMS::add_new_course(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_COURSE_PARAMS)
    {
        string cid = parsed_words[0];
        string name = parsed_words[1];
        int credit = stoi(parsed_words[2]);
        int prerequisite = stoi(parsed_words[3]);
        vector<string> majors_id = parse_line(parsed_words[4], SEMICOLON_DELIMETER);
        courses.push_back(new Course(cid, name, credit, prerequisite, majors_id));
    }
    else
        cerr << INVALID_CSV_DATA;
}

void UTMS::add_new_student(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_STUDENT_PARAMS)
    {
        string sid = parsed_words[0];
        string name = parsed_words[1];
        string major_id = parsed_words[2];
        int semester = stoi(parsed_words[3]);
        string password = parsed_words[4];

        students.push_back(new Student(sid, name, major_id, semester, password));
        system_user->add_new_connection(sid);
    }
    else
        cerr << INVALID_CSV_DATA;
}

void UTMS::add_new_professor(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_PROFESSOR_PARAMS)
    {
        string pid = parsed_words[0];
        string name = parsed_words[1];
        string major_id = parsed_words[2];
        string position = parsed_words[3];
        string password = parsed_words[4];

        professors.push_back(new Professor(pid, name, major_id, position, password));
        system_user->add_new_connection(pid);
    }
    else
        cerr << INVALID_CSV_DATA;
}

vector<string> UTMS::parse_line(string line, char delimeter)
{
    vector<string> result;
    string separating_word;
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] == delimeter)
        {
            result.push_back(separating_word);
            separating_word = "";
        }
        else
        {
            separating_word += line[i];
        }
    }
    if (separating_word.size())
        result.push_back(separating_word);
    return result;
}

string UTMS::get_request_handler(string new_command)
{
    size_t question_mark_pos = new_command.find(QUESTION_MARK);
    if (question_mark_pos == string::npos)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    string command_name = new_command.substr(0, question_mark_pos - 1);
    string args = new_command.substr(question_mark_pos + 1);
    vector<string> tokens;
    tokens = split_args_to_tokens(args);
    
    if (command_name == COURSES)
    {
        return get_presented_courses(tokens);
    }
    else if (command_name == MY_COURSES)
    {
        return get_enrolled_courses();
    }
    else if (command_name == PERSONAL_PAGE)
    {
        string page_info = get_personal_page_info(tokens);
        return page_info;
    }
    else if (command_name == POST_COMMAND)
    {
        string post_info = get_post_info(tokens);
        return post_info;
    }
    else if (command_name == NOTIFICATION)
    {
        string Notifications_info = get_notifications();
        return Notifications_info;
    }
    else if (command_name == COURSE_CHANNEL)
    {
        string channel_info = get_channel_info(tokens);
        return channel_info;
    }
    else if (command_name == COURSE_POST)
    {
        string post_info = get_channel_post_info(tokens);
        return post_info;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
}

string UTMS::put_request_handler(string new_command)
{
    size_t question_mark_pos = new_command.find(QUESTION_MARK);
    if (question_mark_pos == string::npos)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    string command_name = new_command.substr(0, question_mark_pos - 1);
    string args = new_command.substr(question_mark_pos + 1);
    vector<string> tokens;
    tokens = split_args_to_tokens(args);

    if (command_name == MY_COURSES)
    {
        enroll_course(tokens);
        return OK;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
}

string UTMS::post_request_handler(string new_command)
{
    size_t question_mark_pos = new_command.find(QUESTION_MARK);
    if (question_mark_pos == string::npos)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    string command_name = new_command.substr(0, question_mark_pos - 1);
    string args = new_command.substr(question_mark_pos + 1);
    vector<string> tokens;
    tokens = split_args_to_tokens(args);

    if (command_name == LOGIN)
    {
        login_handler(tokens);
        return OK;
    }
    else if (command_name == LOGOUT)
    {
        logout_handler();
        return OK;
    }
    else if (command_name == COURSE_OFFER)
    {
        create_course(tokens);
        return OK;
    }
    else if (command_name == POST_COMMAND)
    {
        send_new_post(args);
        return OK;
    }
    else if (command_name == CONNECT)
    {
        handle_new_connection(tokens);
        return OK;
    }
    else if (command_name == PROFILE_PHOTO)
    {
        set_profile_photo(tokens);
        return OK;
    }
    else if (command_name == COURSE_POST)
    {
        send_course_post(args);
        return OK;
    }
    else if (command_name == TA_FORM)
    {
        send_ta_form(args);
        return OK;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
}

string UTMS::delete_request_handler(string new_command)
{
    size_t question_mark_pos = new_command.find(QUESTION_MARK);
    if (question_mark_pos == string::npos)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    string command_name = new_command.substr(0, question_mark_pos - 1);
    string args = new_command.substr(question_mark_pos + 1);
    vector<string> tokens;
    tokens = split_args_to_tokens(args);
    if (command_name == POST_COMMAND)
    {
        delete_post(tokens);
        return OK;
    }
    else if (command_name == MY_COURSES)
    {
        delete_enrolled_course(tokens);
        return OK;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
}

void UTMS::login_handler(const vector<string> &tokens)
{
    string id = extract_one_parameter(tokens, ID);
    string password = extract_one_parameter(tokens, PASSWORD);
    Student *matched_student = find_student_by_id(students, id);
    Professor *matched_professor = find_professor_by_id(professors, id);

    if (id == SYSTEM_USER_ID && password == SYSTEM_USER_PASS)
    {
        logged_in_user = system_user;
    }
    else
    {
        if (id == EMPTY_STRING || password == EMPTY_STRING)
        {
            throw invalid_argument(BAD_REQUEST);
        }
        else if (matched_student == NULL && matched_professor == NULL)
        {
            throw invalid_argument(NOT_FOUND);
        }
        else if (logged_in_user != NULL)
        {
            throw invalid_argument(PERMISSION_DENIED);
        }
        else if ((matched_student != NULL && matched_student->get_password() != password) ||
                 (matched_professor != NULL && matched_professor->get_password() != password))
        {
            throw invalid_argument(PERMISSION_DENIED);
        }
        else
        {
            if (matched_student != NULL)
            {
                logged_in_user = matched_student;
            }
            else if (matched_professor != NULL)
            {
                logged_in_user = matched_professor;
            }
        }
    }
}
void UTMS::logout_handler()
{
    if (logged_in_user != NULL)
        logged_in_user = NULL;
    else
        throw invalid_argument(PERMISSION_DENIED);
}

vector<string> UTMS::split_args_to_tokens(string args)
{
    istringstream iss(args);
    vector<string> tokens;
    copy(istream_iterator<string>(iss), istream_iterator<string>(), back_inserter(tokens));
    return tokens;
}

Student *UTMS::find_student_by_id(const vector<Student *> &students, string id)
{
    for (auto student : students)
    {
        if (student->get_id() == id)
            return student;
    }
    return NULL;
}

Professor *UTMS::find_professor_by_id(const vector<Professor *> &professors, string id)
{
    for (auto professor : professors)
    {
        if (professor->get_id() == id)
            return professor;
    }
    return NULL;
}

void UTMS::create_course(vector<string> &tokens)
{
    string course_id = extract_one_parameter(tokens, COURSE_ID);
    string professor_id = extract_one_parameter(tokens, PROFESSOR_ID);
    string time = extract_one_parameter(tokens, TIME);
    string exam_date = extract_one_parameter(tokens, EXAM_DATE);
    string capacity_str = extract_one_parameter(tokens, CAPACITY);
    string class_number_str = extract_one_parameter(tokens, CLASS_NUMBER);
    Student *matched_student = find_student_by_id(students, professor_id);
    Professor *matched_professor = find_professor_by_id(professors, professor_id);
    Course *matched_course = find_course_by_id(courses, course_id);
    if (logged_in_user == NULL || logged_in_user->get_user_type() != SYSTEM_USER)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    else if (!is_valid_id(course_id) || !is_valid_id(professor_id)
             || !is_valid_id(class_number_str) || !is_valid_id(capacity_str))
    {
        throw invalid_argument(BAD_REQUEST);
    }
    else if (matched_student != NULL || professor_id == SYSTEM_USER_ID)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    else if (matched_professor == NULL || matched_course == NULL)
    {
        throw invalid_argument(NOT_FOUND);
    }
    else
    {
        int capacity = stoi(capacity_str);
        int class_number = stoi(class_number_str);
        presented_courses.push_back(new PresentedCourse(matched_professor, matched_course, presented_course_id, time,
                                                        exam_date, capacity, class_number));
        presented_course_id++;
        // Notification
        vector<string> connections = logged_in_user->get_connected_users();
        string id = matched_professor->get_id();
        string name = matched_professor->get_name();
        send_notification(connections, id, name, NEW_COURSE_OFFERING);
    }
}

Course *UTMS::find_course_by_id(const vector<Course *> &courses, string id)
{
    for (auto course : courses)
    {
        if (course->get_id() == id)
            return course;
    }
    return NULL;
}

PresentedCourse *UTMS::find_presented_course_by_id(const vector<PresentedCourse *> &presented_courses, int id)
{
    for (auto presented_course : presented_courses)
    {
        if (presented_course->get_id() == id)
            return presented_course;
    }
    return NULL;
}

string UTMS::get_presented_courses(const vector<string>& tokens)
{
    string report = EMPTY_STRING;
    string course_id_str = extract_one_parameter(tokens, ID);
    
    if (course_id_str == EMPTY_STRING)
    {
        if (presented_courses.size() == 0)
        {
            throw invalid_argument(EMPTY);
        }
        for (auto presented_course : presented_courses)
        {
            report += presented_course->get_partial_course_description();
        }
    }
    else
    {
        int course_id = stoi(course_id_str);
        PresentedCourse *selected_course = find_presented_course_by_id(presented_courses, course_id);
        if (course_id <= 0)
        {
            throw invalid_argument(BAD_REQUEST);
        }
        else if (selected_course == NULL)
        {
            throw invalid_argument(NOT_FOUND);
        }
        else
        {
            report = selected_course->get_full_course_description();
        }
    }
    return report;
}

void UTMS::send_new_post(string args)
{
    if (logged_in_user == NULL)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    vector<string> tokens;
    tokens = split_args_to_tokens(args);
    string title = extract_parameter_in_quot(args, TITLE);
    string message = extract_parameter_in_quot(args, MESSAGE);
    string image_address = extract_one_parameter(tokens, IMAGE);
    logged_in_user->send_new_post(title, message, image_address);

    vector<string> connections = logged_in_user->get_connected_users();
    string id = logged_in_user->get_id();
    string name = logged_in_user->get_name();
    send_notification(connections, id, name, NEW_POST);
}

void UTMS::delete_post(const vector<string>& tokens)
{
    if (logged_in_user == NULL)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    int post_id = 0;

    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (tokens[i] == ID && i + 1 < tokens.size())
        {
            post_id = stoi(tokens[i + 1]);
        }
    }
    logged_in_user->delete_post(post_id);
}

bool UTMS::is_valid_id(string id)
{
    if (id == EMPTY_STRING)
        return false;
    else {
        if (stoi(id) <= 0)
            return false;
        else
            return true;
    }
}


void UTMS::enroll_course(const vector<string>& tokens)
{
    if (logged_in_user == NULL || logged_in_user->get_user_type() != STUDENT)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
    string course_id_str = extract_one_parameter(tokens, ID);    
    if (!is_valid_id(course_id_str))
    {
        throw invalid_argument(BAD_REQUEST);
    }
    int course_id = stoi(course_id_str);

    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    if (matched_course == NULL)
    {
        throw invalid_argument(NOT_FOUND);
    }
    if (logged_in_student->get_semester() < matched_course->get_required_semester())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string student_major_id = logged_in_student->get_major_id();
    if (!matched_course->is_allowed_major_id(student_major_id))
    {
        throw invalid_argument(PERMISSION_DENIED);
    }

    string course_time = matched_course->get_time();
    string course_exam_date = matched_course->get_exam_date();

    if (logged_in_student->check_course_time_interference(course_time) ||
        logged_in_student->check_course_exam_date_interference(course_exam_date))
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    logged_in_student->enroll_new_course(matched_course);
    matched_course->enroll_new_student(logged_in_student);
    vector<string> connections = logged_in_student->get_connected_users();
    string id = logged_in_student->get_id();
    string name = logged_in_student->get_name();
    send_notification(connections, id, name, GET_COURSE);
}

void UTMS::delete_enrolled_course(const vector<string> &tokens)
{
    if (logged_in_user == NULL || logged_in_user->get_user_type() != STUDENT)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
    int course_id;
    string course_id_str = extract_one_parameter(tokens, ID);
    if (course_id_str == EMPTY_STRING)
        throw invalid_argument(BAD_REQUEST);
    else
        course_id = stoi(course_id_str);

    if (course_id <= 0)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    logged_in_student->delete_enrolled_course(course_id);
    matched_course->delete_enrolled_student(logged_in_student);
    vector<string> connections = logged_in_student->get_connected_users();
    string id = logged_in_student->get_id();
    string name = logged_in_student->get_name();
    send_notification(connections, id, name, DELETE_COURSE);
}

string UTMS::get_enrolled_courses()
{
    if (logged_in_user == NULL || logged_in_user->get_user_type() != STUDENT)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
    return logged_in_student->get_enrolled_courses();
}

string UTMS::get_personal_page_info(const vector<string> &tokens)
{
    string page_info;
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string user_id = extract_one_parameter(tokens, ID);
    if (user_id == EMPTY_STRING || (std::stoi(user_id)) < 0)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    Student *matched_student = find_student_by_id(students, user_id);
    Professor *matched_professor = find_professor_by_id(professors, user_id);
    if (user_id == SYSTEM_USER_ID)
    {
        string name = UT_ACCOUNT;
        string posts_info = system_user->get_posts_info();
        page_info = name + '\n' + posts_info;
    }
    else if (matched_student != NULL)
    {
        string name = matched_student->get_name();
        string major_id = matched_student->get_major_id();
        Major *matched_major = find_major_by_id(major_id);
        string major_name = matched_major->get_name();
        int semester = matched_student->get_semester();
        string enrolled_courses_names = matched_student->get_enrolled_courses_names();
        string posts_info = matched_student->get_posts_info();
        page_info = name + ' ' + major_name + ' ' + to_string(semester) + ' ' + enrolled_courses_names + '\n' + posts_info;
    }
    else if (matched_professor != NULL)
    {
        string name = matched_professor->get_name();
        string major_id = matched_professor->get_major_id();
        Major *matched_major = find_major_by_id(major_id);
        string major_name = matched_major->get_name();
        string position = matched_professor->get_position();
        string presented_courses_names = matched_professor->get_presented_courses_names();
        string posts_info = matched_professor->get_posts_info();
        page_info = name + ' ' + major_name + ' ' + position + ' ' + presented_courses_names + '\n' + posts_info;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
    return page_info;
}

string UTMS::extract_one_parameter(const vector<string> &tokens, string key)
{
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (tokens[i] == key && i + 1 < tokens.size())
        {
            return tokens[i + 1];
        }
    }
    return EMPTY_STRING;
}

Major *UTMS::find_major_by_id(string major_id)
{
    for (auto major : majors)
    {
        if (major->get_id() == major_id)
            return major;
    }
    return NULL;
}

string UTMS::get_post_info(const vector<string> &tokens)
{
    string post_info;
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string user_id = extract_one_parameter(tokens, ID);
    string post_id = extract_one_parameter(tokens, POST_ID);

    if (user_id == EMPTY_STRING || post_id == EMPTY_STRING || (std::stoi(user_id)) < 0 || (std::stoi(post_id)) <= 0)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    Student *matched_student = find_student_by_id(students, user_id);
    Professor *matched_professor = find_professor_by_id(professors, user_id);
    if (user_id == SYSTEM_USER_ID)
    {
        string name = UT_ACCOUNT;
        string post = system_user->get_post_info(post_id);
        post_info = name + '\n' + post;
    }
    else if (matched_student != NULL)
    {
        string name = matched_student->get_name();
        string major_id = matched_student->get_major_id();
        Major *matched_major = find_major_by_id(major_id);
        string major_name = matched_major->get_name();
        int semester = matched_student->get_semester();
        string enrolled_courses_names = matched_student->get_enrolled_courses_names();
        string post = matched_student->get_post_info(post_id);
        post_info = name + ' ' + major_name + ' ' + to_string(semester) + ' ' + enrolled_courses_names + '\n' + post;
    }
    else if (matched_professor != NULL)
    {
        string name = matched_professor->get_name();
        string major_id = matched_professor->get_major_id();
        Major *matched_major = find_major_by_id(major_id);
        string major_name = matched_major->get_name();
        string position = matched_professor->get_position();
        string presented_courses_names = matched_professor->get_presented_courses_names();
        string post = matched_professor->get_post_info(post_id);
        post_info = name + ' ' + major_name + ' ' + position + ' ' + presented_courses_names + '\n' + post;
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
    return post_info;
}

void UTMS::handle_new_connection(const vector<string> &tokens)
{
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string logged_in_user_id = logged_in_user->get_id();
    string user_id = extract_one_parameter(tokens, ID);
    if (user_id == EMPTY_STRING || (std::stoi(user_id)) <= 0)
    {
        throw invalid_argument(BAD_REQUEST);
    }

    if (logged_in_user_id == user_id)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    Student *matched_student = find_student_by_id(students, user_id);
    Professor *matched_professor = find_professor_by_id(professors, user_id);

    if (matched_student != NULL)
    {
        matched_student->add_new_connection(logged_in_user_id);
        logged_in_user->add_new_connection(user_id);
    }
    else if (matched_professor != NULL)
    {
        matched_professor->add_new_connection(logged_in_user_id);
        logged_in_user->add_new_connection(user_id);
    }
    else
    {
        throw invalid_argument(NOT_FOUND);
    }
}

void UTMS::send_notification(vector<string> connections, string id, string name, string message)
{
    for (auto user_id : connections)
    {
        Student *matched_student = find_student_by_id(students, user_id);
        Professor *matched_professor = find_professor_by_id(professors, user_id);
        if (matched_student != NULL)
        {
            matched_student->add_new_notification(id, name, message);
        }
        else if (matched_professor != NULL)
        {
            matched_professor->add_new_notification(id, name, message);
        }
        else
        {
            throw invalid_argument(NOT_FOUND);
        }
    }
}

string UTMS::get_notifications()
{
    string notifications_info;
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    notifications_info = logged_in_user->get_notifications();
    return notifications_info;
}


void UTMS::set_profile_photo(const vector<string> &tokens)
{
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string photo_address = extract_one_parameter(tokens, PHOTO);
    if (photo_address == EMPTY_STRING)
    {
        throw invalid_argument(BAD_REQUEST);
    }
    logged_in_user->set_profile_photo(photo_address);
}

void UTMS::send_course_post(string args)
{
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    vector<string> tokens;
    tokens = split_args_to_tokens(args);
    string course_id_str = extract_one_parameter(tokens, ID);
    if (!is_valid_id(course_id_str)){
        throw invalid_argument(BAD_REQUEST);
    }
    int course_id = stoi(course_id_str);
    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    if (matched_course == NULL){
        throw invalid_argument(NOT_FOUND);
    }
    if (logged_in_user->get_user_type() == STUDENT){
        Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
        if (!logged_in_student->is_teacher_assistant(course_id)){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    else if (logged_in_user->get_user_type() == PROFESSOR){
        Professor *logged_in_professor = dynamic_cast<Professor *>(logged_in_user);
        if (!logged_in_professor->is_teaching_this_course(course_id)){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    string user_id = logged_in_user->get_id();
    string user_name = logged_in_user->get_name();
    matched_course->send_post_in_channel(args, user_id, user_name);
    
}

bool UTMS::check_student_professor_logged_in()
{
    if (logged_in_user == NULL || logged_in_user->get_user_type() == SYSTEM_USER)
        return false;
    else
        return true;

}

string UTMS::get_channel_info(const vector<string> &tokens)
{
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string course_id_str = extract_one_parameter(tokens, ID);
    if (!is_valid_id(course_id_str)){
        throw invalid_argument(BAD_REQUEST);
    }
    int course_id = stoi(course_id_str);
    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    if (matched_course == NULL){
        throw invalid_argument(NOT_FOUND);
    }
    if (logged_in_user->get_user_type() == STUDENT){
        Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
        if (!(logged_in_student->is_teacher_assistant(course_id) || logged_in_student->is_enrolled_in_course(course_id))){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    else if (logged_in_user->get_user_type() == PROFESSOR){
        Professor *logged_in_professor = dynamic_cast<Professor *>(logged_in_user);
        if (!logged_in_professor->is_teaching_this_course(course_id)){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    return matched_course->get_channel_info();

}


string UTMS::get_channel_post_info(const vector<string> &tokens)
{
    if (!check_student_professor_logged_in())
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    string course_id_str = extract_one_parameter(tokens, ID);
    string post_id_str = extract_one_parameter(tokens, POST_ID);
    if (!is_valid_id(course_id_str) || !is_valid_id(post_id_str)){
        throw invalid_argument(BAD_REQUEST);
    }
    int course_id = stoi(course_id_str);
    int post_id = stoi(post_id_str);
    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    if (matched_course == NULL){
        throw invalid_argument(NOT_FOUND);
    }
    if (logged_in_user->get_user_type() == STUDENT){
        Student *logged_in_student = dynamic_cast<Student *>(logged_in_user);
        if (!(logged_in_student->is_teacher_assistant(course_id) || logged_in_student->is_enrolled_in_course(course_id))){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    else if (logged_in_user->get_user_type() == PROFESSOR){
        Professor *logged_in_professor = dynamic_cast<Professor *>(logged_in_user);
        if (!logged_in_professor->is_teaching_this_course(course_id)){
            throw invalid_argument(PERMISSION_DENIED);
        }
    }
    return matched_course->get_post_info(post_id);
}

void UTMS::send_ta_form(string args)
{
    if (logged_in_user == NULL || logged_in_user->get_user_type() != PROFESSOR)
    {
        throw invalid_argument(PERMISSION_DENIED);
    }
    vector<string> tokens;
    tokens = split_args_to_tokens(args);
    string course_id_str = extract_one_parameter(tokens, COURSE_ID);
    if (!is_valid_id(course_id_str)){
        throw invalid_argument(BAD_REQUEST);
    }
    int course_id = stoi(course_id_str);
    PresentedCourse *matched_course = find_presented_course_by_id(presented_courses, course_id);
    if (matched_course == NULL){
        throw invalid_argument(NOT_FOUND);
    }

    Professor *logged_in_professor = dynamic_cast<Professor *>(logged_in_user);
    if (!logged_in_professor->is_teaching_this_course(course_id)){
        throw invalid_argument(PERMISSION_DENIED);
    }
    string message = extract_parameter_in_quot(args, MESSAGE);
    string course_name = matched_course->get_course_name();
    logged_in_professor->send_new_ta_form(message, course_name);
    //Notification
    vector<string> connections = logged_in_professor->get_connected_users();
    string id = logged_in_professor->get_id();
    string name = logged_in_professor->get_name();
    send_notification(connections, id, name, NEW_FORM);

}

string UTMS::extract_parameter_in_quot(const string& input, string keyword) {
    size_t pos = input.find(keyword);    
    if (pos == string::npos) {
        return EMPTY_STRING;
    }

    pos += keyword.length();
    while (pos < input.length() && input[pos] == ' ') {
        ++pos;
    }
    if (pos < input.length() && input[pos] == '"') {
        size_t startPos = pos;

        size_t endPos = input.find('"', pos + 1);
        if (endPos == string::npos) {

            return EMPTY_STRING;
        }
        endPos++;
        return input.substr(startPos, endPos - startPos);
    }
    return EMPTY_STRING;
}
