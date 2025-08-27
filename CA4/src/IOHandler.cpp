#include "IOHandler.hpp"
#include "Constants.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "CarWash.hpp"

using namespace std;

IOHandler::IOHandler(int argc, char *argv[])
{
    read_input_file_paths(argc, argv);
    carwash = new CarWash();
    read_stages_file();
    read_workers_file();
}

void IOHandler::read_input_file_paths(int argc, char *argv[])
{
    if (argc == PASSED_TWO_ARG)
    {
        stages_file_path = argv[1];
        workers_file_path = argv[2];
    }
    else
    {
        cerr << NOT_ENOUGH_PATH;
    }
}

void IOHandler::read_stages_file()
{
    ifstream file(this->stages_file_path);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line);
        carwash->add_new_wash_stage(parsed_words);
    }
}

void IOHandler::read_workers_file()
{
    ifstream file(this->workers_file_path);
    if (!file.is_open())
    {
        cerr << OPEN_FILE_FAILED;
    }
    string header;
    getline(file, header);
    string line;
    while (getline(file, line))
    {
        vector<string> parsed_words = parse_line(line);
        carwash->add_new_worker(parsed_words);
    }
}

vector<string> IOHandler::parse_line(string line)
{
    vector<string> result;
    string separating_word;
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] == CSV_PARSER)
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

string IOHandler::handle_pass_time(int time_to_pass)
{
    string report = "";
    for (int i = 0; i < time_to_pass; ++i)
    {
        report += carwash->handle_pass_one_time();
    }
    return report;
}

void IOHandler::run()
{
    string cmd;
    while (cin >> cmd)
    {
        string report;
        if (cmd == CAR_ARRIVAL)
        {
            vector<int> car_stages = read_car_stages();
            report = carwash->handle_car_arrival(car_stages);
        }
        else if (cmd == GET_CAR_STATUS)
        {
            int car_id;
            cin >> car_id;
            report = carwash->handle_get_car_status(car_id);
        }
        else if (cmd == GET_WORKER_STATUS)
        {
            int worker_id;
            cin >> worker_id;
            report = carwash->handle_get_worker_status(worker_id);
        }
        else if (cmd == GET_STAGE_STATUS)
        {
            int stage_id;
            cin >> stage_id;
            report = carwash->handle_get_stage_status(stage_id);
        }
        else if (cmd == PASS_TIME)
        {
            int time_to_pass;
            cin >> time_to_pass;
            report = handle_pass_time(time_to_pass);
        }
        cout << report;
    }
}

vector<int> IOHandler::read_car_stages()
{
    vector<int> car_stages;
    string line;
    getline(cin >> ws, line);
    istringstream iss(line);
    int num;
    while (iss >> num)
    {
        car_stages.push_back(num);
    }
    return car_stages;
}