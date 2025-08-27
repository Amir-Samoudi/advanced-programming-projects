#ifndef IOHandler_HPP
#define IOHandler_HPP

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "UTMS.hpp"

using namespace std;

class IOHandler
{
public:
    IOHandler(int argc, char *argv[]);
    ~IOHandler();
    void run();

private:
    UTMS *utms;
    vector<string> file_paths;
    void read_input_file_paths(int argc, char *argv[]);
    void read_majors_file();
    void read_students_file();
    void read_courses_file();
    void read_professors_file();
    vector<string> parse_line(string line, char parser);
};

#endif