#include "Worker.hpp"
#include "Constants.hpp"
#include <string>

using namespace std;

Worker::Worker(int id, int time_to_finish)
{
    this->id = id;
    this->time_to_finish = time_to_finish;
    this->status = IDLE;
}

int Worker::get_id()
{
    return id;
}

int Worker::get_time_to_finish()
{
    return time_to_finish;
}

string Worker::get_status()
{
    return status;
}

int Worker::get_working_car_id()
{
    return working_car_id;
}

string Worker::report_status()
{
    if (status == IDLE)
        return status + '\n';
    else
        return status + ": " + to_string(working_car_id) + '\n';
}

void Worker::change_status(string status, int current_time, int car_id)
{
    this->status = status;
    this->start_time = current_time;
    this->working_car_id = car_id;
}

bool Worker::check_worker_is_done(int current_time)
{
    if (status == IDLE)
        return false;
    if ((current_time - start_time) == time_to_finish)
    {
        status = IDLE;
        return true;
    }
    return false;
}