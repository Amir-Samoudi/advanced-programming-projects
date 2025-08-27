#include "WashStage.hpp"
#include "Constants.hpp"
#include "Worker.hpp"
#include "Car.hpp"
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

WashStage::WashStage(int id, int price, vector<Worker*> workers)
{
    this->id = id;
    this->price = price;
    this->workers = workers;
    this->income = 0;
    this->num_washed_cars = 0;
    this->queue_cars = {};
    this->being_washed_cars = {};
}

void WashStage::add_new_worker(int id, int time_to_finish)
{
    Worker *new_worker = new Worker(id, time_to_finish);
    if (new_worker == nullptr)
        return;
    workers.push_back(new_worker);
}

int WashStage::get_id()
{
    return id;
}

Worker *WashStage::find_free_worker()
{
    Worker *free_worker = NOT_FOUND;
    for (auto worker : workers)
    {
        if (worker->get_status() == IDLE)
        {
            if (free_worker == NOT_FOUND)
                free_worker = worker;
            else if (worker->get_time_to_finish() < free_worker->get_time_to_finish())
                free_worker = worker;
            else if (worker->get_time_to_finish() == free_worker->get_time_to_finish())
            {
                if (worker->get_id() < free_worker->get_id())
                    free_worker = worker;
            }
        }
    }
    return free_worker;
}

string WashStage::handle_car_arrival(Car *car, int current_time)
{
    string status;
    Worker *free_worker = find_free_worker();
    if (free_worker != NOT_FOUND)
    {
        status = IN_SERVICE;
        free_worker->change_status(WORKING, current_time, car->get_id());
        being_washed_cars.push_back(car);
    }
    else
    {
        status = IN_LINE;
        queue_cars.push_back(car);
    }
    car->change_status(status);
    return status;
}

Worker *WashStage::handle_get_worker_status(int worker_id)
{
    for (auto worker : workers)
    {
        if (worker->get_id() == worker_id)
        {
            return worker;
        }
    }
    return NOT_FOUND;
}
string WashStage::stage_report()
{
    string report = NUMBER_OF_WASHED_CARS + ": " + to_string(num_washed_cars) + '\n' + NUMBER_OF_CARS_IN_QUEUE + ": " + to_string(queue_cars.size()) + '\n' + NUMBER_OF_CARS_BEING_WASHED + ": " + to_string(being_washed_cars.size()) + '\n' + INCOME + ": " + to_string(income) + '\n';
    return report;
}

Car *WashStage::find_car_from_list_by_id(int car_id, vector<Car *> car_list)
{
    for (auto car : car_list)
    {
        if (car->get_id() == car_id)
        {
            return car;
        }
    }
    return NOT_FOUND;
}

void WashStage::remove_car_from_wash_list(Car *car)
{
    being_washed_cars.erase(remove(being_washed_cars.begin(), being_washed_cars.end(), car), being_washed_cars.end());
}

void WashStage::remove_car_from_queue(Car *car)
{
    queue_cars.erase(remove(queue_cars.begin(), queue_cars.end(), car), queue_cars.end());
}

void WashStage::handle_pass_one_time(int current_time, vector<Car *> &cars_to_change_stage)
{
    for (auto worker : workers)
    {
        if (worker->check_worker_is_done(current_time))
        {
            income += price;
            num_washed_cars++;
            int finished_car_id = worker->get_working_car_id();
            Car *finished_car = find_car_from_list_by_id(finished_car_id, being_washed_cars);
            remove_car_from_wash_list(finished_car);
            cars_to_change_stage.push_back(finished_car);
        }
    }
    check_in_queue_cars(current_time, cars_to_change_stage);
}

void WashStage::check_in_queue_cars(int current_time, vector<Car *> &cars_to_change_stage)
{
    while (queue_cars.size() > 0)
    {
        Worker *free_worker = find_free_worker();
        if (free_worker != NOT_FOUND)
        {
            Car *car = queue_cars[0];
            free_worker->change_status(WORKING, current_time, car->get_id());
            being_washed_cars.push_back(car);
            remove_car_from_queue(car);
            cars_to_change_stage.push_back(car);
        }
        else
        {
            break;
        }
    }
}