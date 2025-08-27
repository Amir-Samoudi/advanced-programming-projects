#ifndef WORKER_HPP
#define WORKER_HPP

#include <string>

class Worker
{
public:
    Worker(int id, int time_to_finish);
    int get_id();
    int get_time_to_finish();
    int get_working_car_id();
    std::string get_status();
    void change_status(std::string status, int current_time, int car_id);
    std::string report_status();
    bool check_worker_is_done(int current_time);

private:
    int id;
    int time_to_finish;
    std::string status;
    int start_time;
    int working_car_id;
};

#endif
