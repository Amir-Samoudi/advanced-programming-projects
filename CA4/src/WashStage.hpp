#ifndef WASHSTAGE_HPP
#define WASHSTAGE_HPP

#include "Worker.hpp"
#include "Car.hpp"
#include <vector>
#include <string>
#include <algorithm>


class WashStage
{
public:
    WashStage(int id, int price, std::vector<Worker *> workers = {});
    void add_new_worker(int id, int time_to_finish);
    int get_id();
    std::string handle_car_arrival(Car *car, int current_time);
    Worker* handle_get_worker_status(int worker_id);
    void handle_pass_one_time(int current_time, std::vector<Car*> &cars_to_change_stage);
    std::string stage_report();

private:
    int id;
    int price;
    int num_washed_cars;
    int income;
    std::vector<Worker*> workers;
    std::vector<Car*> queue_cars;
    std::vector<Car*> being_washed_cars;
    Worker* find_free_worker();
    Car* find_car_from_list_by_id(int car_id, std::vector<Car*> car_list);
    void remove_car_from_wash_list(Car* car);
    void remove_car_from_queue(Car* car);

    void check_in_queue_cars(int current_time, std::vector<Car*> &cars_to_change_stage);
};

#endif