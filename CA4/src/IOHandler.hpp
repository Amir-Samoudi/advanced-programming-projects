#ifndef IOHANDLER_HPP
#define IOHANDLER_HPP

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "CarWash.hpp"

class IOHandler {
public:
    IOHandler(int argc, char *argv[]);
    void run();

private:
    CarWash *carwash;
    std::string stages_file_path;
    std::string workers_file_path;
    void read_input_file_paths(int argc, char *argv[]);
    void read_stages_file();
    void read_workers_file();
    std::vector<std::string> parse_line(std::string line);
    std::vector<int> read_car_stages();
    std::string handle_pass_time(int time_to_pass);
};

#endif
