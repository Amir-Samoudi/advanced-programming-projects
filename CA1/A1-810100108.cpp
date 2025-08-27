#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

struct presented_course{
    string course_name;
    int uints;
    vector<string> prerequisites;
};

struct passed_course{
    string course_name;
    int units;
    double grade;
};

vector<string> parse_words_seperated_by_comma(string concated_words){

    vector<string> seperated_list;
    string word;
    
    stringstream stringstream(concated_words);
    while (getline(stringstream, word, ',')) {
        seperated_list.push_back(word);
    }

    return seperated_list;
}

void extract_presented_courses(vector<presented_course> &courses_list){

    int number_of_courses;
    string prerequisites_concated;
    vector<string> prerequisites_list;
    
    cin >> number_of_courses;

    for (int i = 0; i < number_of_courses; ++i){
        presented_course course;
        cin >> course.course_name;

        cin >> course.uints;

        cin >> prerequisites_concated;
        prerequisites_list = parse_words_seperated_by_comma(prerequisites_concated);
        for (string &name : prerequisites_list){
            course.prerequisites.push_back(name);
        }

        courses_list.push_back(course);
    }
}

void extract_passed_courses(vector<passed_course> &courses_list){

    int number_of_courses;

    cin >> number_of_courses;

    for (int i = 0; i < number_of_courses; ++i){
        passed_course course;

        cin >> course.course_name;

        cin >> course.units;

        cin >> course.grade;
       
        courses_list.push_back(course);
    }
}

void extract_requested_courses(vector<string> &courses_list){

    int number_of_courses;
    string course_name;

    cin >> number_of_courses;

    for (int i = 0; i < number_of_courses; ++i){
        cin >> course_name;
        courses_list.push_back(course_name);
    }

}

int number_of_selected_units(const vector<string> &requested_courses_list, const vector<presented_course> &presented_courses_list){

    int number_selected_units = 0;

    for (int i = 0; i < requested_courses_list.size(); ++i){
        for (int j =0; j < presented_courses_list.size(); ++j){
            if (requested_courses_list[i] == presented_courses_list[j].course_name){
                number_selected_units += presented_courses_list[j].uints;
                break;
            }
        }
    }
    return number_selected_units;
}

double gpa_calculator(const vector<passed_course> &passed_courses_list){

    double gpa;
    int number_units = 0;

    for (int i =0; i < passed_courses_list.size(); i++){
        number_units += passed_courses_list[i].units;
        gpa += passed_courses_list[i].grade * passed_courses_list[i].units;
    }
    gpa = gpa / number_units;

    return gpa;
}

int minimum_units_validation(int number_selected_units){
    // Return 1 when validation fails and 0 when there is no problem.
    int validation = 0;
    const int MIN_NUM_UNITS = 12;

    if (number_selected_units < MIN_NUM_UNITS)
        validation = 1;

    return validation;
}

int maximum_units_validation(double gpa, int number_selected_units){
    // Return 1 when validation fails and 0 when there is no problem.
    int validation = 0;

    if ( gpa >= 17){
        if (number_selected_units > 24)
            validation = 1;
    }
    else if (gpa >= 12){
        if (number_selected_units > 20)
            validation = 1;
    }
    else{
        if (number_selected_units > 14)
            validation = 1;
    }
    return validation;
}

int check_one_course_presented(string course_name, const vector<presented_course> &presented_courses_list){
    // Return 1 if selected course isn't presented and 0 when it is presented.
    int presented = 1;

    for (int i = 0; i < presented_courses_list.size(); ++i){
        if (course_name == presented_courses_list[i].course_name){
            presented = 0;
            break;
        } 
    }
    return presented;
}

int check_all_courses_presented(const vector<string> &requested_courses_list, const vector<presented_course> &presented_courses_list){
    // Return 0 if all courses are presented and 0 when there is a course which isn't presented. 
    int presented = 0;
    for (int i = 0; i < requested_courses_list.size(); ++i){
        if (check_one_course_presented(requested_courses_list[i], presented_courses_list) == 1){
            presented = 1;
            break;
        }
    }
    return presented;
}

int check_one_course_prerequisites(string course_name, 
            vector<presented_course> &presented_courses_list,vector<passed_course> &passed_courses_list){
    
    // Return 0 when prerequisites for one course are met and 1 when atleast one of them are not met.
    int pass_prerequisites = 1;
    const int PASS_GRADE = 10;

    for (int i = 0; i < presented_courses_list.size(); ++i){
        if (course_name == presented_courses_list[i].course_name){

            for ( string &prerequisite : presented_courses_list[i].prerequisites){
                pass_prerequisites = 1;
                for (int j =0; j < passed_courses_list.size(); ++j){
                    if (passed_courses_list[j].course_name == prerequisite && passed_courses_list[j].grade >= PASS_GRADE){
                        pass_prerequisites = 0;
                        break;
                    }
                }
                if (pass_prerequisites == 1)
                    break;
            }
            break;
        }
    }
    return pass_prerequisites;
}

int check_all_courses_prerequisites(const vector<string> &requested_courses_list,
            vector<presented_course> &presented_courses_list,vector<passed_course> &passed_courses_list){

    // Return 0 when prerequisites for all courses are met and 1 when atleast one of them are not met.
    int pass_prerequisites = 0;
    for (int i = 0; i < requested_courses_list.size(); ++i){

        if (check_one_course_prerequisites(requested_courses_list[i], presented_courses_list, passed_courses_list) == 1){
            pass_prerequisites = 1;
            break;
        }
    }
    return pass_prerequisites;
}

int check_already_taken_course(const vector<string> &requested_courses_list, const vector<passed_course> &passed_courses_list){
    // Return 1 when atleast one course was already taken and 0 when there is no problem.
    int repeated_course = 0;
    const int PASS_GRADE = 10;

    for (int i = 0; i < requested_courses_list.size(); ++i){

        for (int j = 0; j < passed_courses_list.size(); ++j){
            if (requested_courses_list[i] == passed_courses_list[j].course_name && passed_courses_list[j].grade >= PASS_GRADE){
                repeated_course = 1;
                break;
            }
        }
        if (repeated_course == 1){
            break;
        }
    }
    return repeated_course;
}

void check_all_conditions(vector<presented_course> &presented_courses_list,
        vector<passed_course> &passed_courses_list,
        vector<string> &requested_courses_list){

    int number_selected_units;
    double gpa;

    number_selected_units = number_of_selected_units(requested_courses_list, presented_courses_list);
    gpa = gpa_calculator(passed_courses_list);

    if (check_all_courses_presented(requested_courses_list, presented_courses_list) == 1){
        cout << "Course Not Offered!" << endl;
    }
    else if (minimum_units_validation(number_selected_units) == 1){
        cout << "Minimum Units Validation Failed!" << endl;
    }
    else if (maximum_units_validation(gpa,number_selected_units) == 1){
        cout << "Maximum Units Validation Failed!" << endl;
    }
    else if (check_already_taken_course(requested_courses_list,passed_courses_list) == 1){
        cout << "Course Already Taken!" << endl;
    }
    else if (check_all_courses_prerequisites(requested_courses_list,presented_courses_list,passed_courses_list) == 1){
        cout << "Prerequisites Not Met!" << endl;
    }
    else{
        cout << "OK!" << endl;
    }
}

int main(){

    vector<presented_course> presented_courses_list;
    vector<passed_course> passed_courses_list;
    vector<string> requested_courses_list;

    extract_presented_courses(presented_courses_list);
    extract_passed_courses(passed_courses_list);
    extract_requested_courses(requested_courses_list);
    check_all_conditions(presented_courses_list,passed_courses_list,requested_courses_list);

    return 0;
}