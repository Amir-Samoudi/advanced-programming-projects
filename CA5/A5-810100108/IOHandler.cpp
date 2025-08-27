#include "IOHandler.hpp"
#include "constants.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "UTMS.hpp"

using namespace std;

IOHandler::IOHandler(int argc, char *argv[])
{
    read_input_file_paths(argc, argv);
    utms = new UTMS();
    read_majors_file();
    read_students_file();
    read_courses_file();
    read_professors_file();
}

IOHandler::~IOHandler()
{
    delete utms;
}

void IOHandler::read_input_file_paths(int argc, char *argv[])
{
    if (argc == PASSED_FOUR_ARG)
    {
        for (int i = 1; i < 5; i++)
        {
            file_paths.push_back(argv[i]);
        }
    }
    else
    {
        cerr << NOT_ENOUGH_PATH;
    }
}

void IOHandler::read_majors_file()
{
    ifstream file(this->file_paths[0]);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line, CSV_DELIMETER);
        utms->add_new_major(parsed_words);
    }
}

void IOHandler::read_students_file()
{
    ifstream file(this->file_paths[1]);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line, CSV_DELIMETER);
        utms->add_new_student(parsed_words);
    }
}

void IOHandler::read_courses_file()
{
    ifstream file(this->file_paths[2]);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line, CSV_DELIMETER);
        utms->add_new_course(parsed_words);
    }
}

void IOHandler::read_professors_file()
{
    ifstream file(this->file_paths[3]);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line, CSV_DELIMETER);
        utms->add_new_professor(parsed_words);
    }
}

vector<string> IOHandler::parse_line(string line, char parser)
{
    vector<string> result;
    string separating_word;
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] == parser)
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

void IOHandler::run()
{
    string new_command;
    while (getline(cin, new_command))
    {
        string command_output;

        string method;
        try
        {
            size_t space_pos = new_command.find(' ');
            if (space_pos == string::npos)
            {
                throw invalid_argument(BAD_REQUEST);
            }
            method = new_command.substr(0, space_pos);
            new_command = new_command.substr(space_pos + 1);
            if (method == GET)
            {
                command_output = utms->get_request_handler(new_command);
            }
            else if (method == PUT)
            {
                command_output = utms->put_request_handler(new_command);
            }
            else if (method == DELETE)
            {
                command_output = utms->delete_request_handler(new_command);
            }
            else if (method == POST)
            {
                command_output = utms->post_request_handler(new_command);
            }
            else
            {
                throw invalid_argument(BAD_REQUEST);
            }
        }
        catch (const exception &e)
        {
            command_output = e.what();
        }
        cout << command_output;
    }
}
