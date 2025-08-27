#include "CarWash.hpp"
#include "WashStage.hpp"
#include "Car.hpp"
#include "Constants.hpp"
#include <vector>
#include <string>

using namespace std;

CarWash::CarWash(vector<WashStage *> wash_stages, vector<Car *> cars, int available_car_id, int current_time)
{
    this->wash_stages = wash_stages;
    this->cars = cars;
    this->available_car_id = available_car_id;
    this->current_time = current_time;
}

WashStage *CarWash::find_wash_stage_by_id(int stage_id)
{
    for (auto stage : wash_stages)
    {
        if (stage->get_id() == stage_id)
        {
            return stage;
        }
    }
    return NOT_FOUND;
}

Car *CarWash::find_car_by_id(int car_id)
{
    for (auto car : cars)
    {
        if (car->get_id() == car_id)
        {
            return car;
        }
    }
    return NOT_FOUND;
}

void CarWash::add_new_worker(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_WORKER_PARAMS)
    {
        int id = stoi(parsed_words[0]);
        int stage_id = stoi(parsed_words[1]);
        int time_to_finish = stoi(parsed_words[2]);
        WashStage *worker_stage = find_wash_stage_by_id(stage_id);
        worker_stage->add_new_worker(id, time_to_finish);
    }
}

void CarWash::add_new_wash_stage(vector<string> parsed_words)
{
    if (parsed_words.size() == ADD_STAGE_PARAMS)
    {
        int id = stoi(parsed_words[0]);
        int price = stoi(parsed_words[1]);
        WashStage *new_wash_stage = new WashStage(id, price);
        if (new_wash_stage == NOT_FOUND)
            return;
        wash_stages.push_back(new_wash_stage);
    }
}

string CarWash::report_car_arrival(string status, int car_id, int stage_id)
{
    string dest_status = (status == IN_SERVICE) ? STAGE : QUEUE;
    return to_string(current_time) + " Car " + to_string(car_id) + ": Arrived -> " + dest_status + ' ' + to_string(stage_id) + '\n';
}

string CarWash::handle_car_arrival(vector<int> car_stages)
{
    Car *car;
    WashStage *entry_stage = find_wash_stage_by_id(car_stages[0]);
    int car_id = available_car_id;
    available_car_id++;
    car = new Car(car_id, car_stages);
    string status = entry_stage->handle_car_arrival(car, current_time);
    cars.push_back(car);
    int stage_id = entry_stage->get_id();
    return report_car_arrival(status, car_id, stage_id);
}

string CarWash::handle_get_car_status(int car_id)
{
    string report = "";
    Car *target_car = find_car_by_id(car_id);
    if (target_car == NOT_FOUND)
    {
        return NOT_FOUND_STATEMENT;
    }
    return target_car->get_status() + ": " + to_string(target_car->get_current_stage()) + '\n';
}

string CarWash::handle_get_worker_status(int worker_id)
{
    Worker *target_worker;
    for (auto wash_stage : wash_stages)
    {
        target_worker = wash_stage->handle_get_worker_status(worker_id);
        if (target_worker != NOT_FOUND)
        {
            return target_worker->report_status();
        }
    }
    return NOT_FOUND_STATEMENT;
}

string CarWash::handle_get_stage_status(int stage_id)
{
    WashStage *target_stage = find_wash_stage_by_id(stage_id);
    if (target_stage == NOT_FOUND)
        return NOT_FOUND_STATEMENT;
    return target_stage->stage_report();
}

string CarWash::handle_pass_one_time()
{
    string report = "";
    current_time++;
    vector<Car *> cars_to_change_stage;
    for (auto wash_stage : wash_stages)
    {
        wash_stage->handle_pass_one_time(current_time, cars_to_change_stage);
    }
    sort_car_list_by_id(cars_to_change_stage);
    for (auto car : cars_to_change_stage)
    {
        report += change_car_stage(car);
    }
    return report;
}

void CarWash::sort_car_list_by_id(vector<Car*>& car_list)
{
    for (int i = 0; i < car_list.size(); i++)
        for (int j = i + 1; j < car_list.size(); j++)
            if (car_list[j]->get_id() < car_list[i]->get_id())
            {
                Car *temp = car_list[j];
                car_list[j] = car_list[i];
                car_list[i] = temp;
            }
}


string CarWash::change_car_stage(Car *car)
{
    string report = to_string(current_time) + " Car " + to_string(car->get_id());
    if (car->get_status() == IN_LINE)
    {
        car->change_status(IN_SERVICE);
        report += ": " + QUEUE + ' ' + to_string(car->get_current_stage()) + " -> " + "Stage " + to_string(car->get_current_stage()) + '\n';
    }
    else if (car->get_status() == IN_SERVICE)
    {
        if (car->is_done())
        {
            car->change_status(DONE);
            report += ": " + STAGE + ' ' + to_string(car->get_current_stage()) + " -> " + DONE + '\n';
        }
        else
        {
            int previous_stage = car->get_current_stage();
            int next_stage_id = car->go_next_stage();
            WashStage *entry_stage = find_wash_stage_by_id(next_stage_id);
            string new_status = entry_stage->handle_car_arrival(car, current_time);
            if (new_status == IN_SERVICE)
                report +=": " + STAGE + ' ' + to_string(previous_stage) + " -> " + STAGE + ' ' + to_string(car->get_current_stage()) + '\n';
            else
                report += ": Stage " + to_string(previous_stage) + " -> " + QUEUE + ' ' + to_string(car->get_current_stage()) + '\n';
        }
    }
    return report;
}
