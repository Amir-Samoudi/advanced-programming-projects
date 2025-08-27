#ifndef CARWASH_HPP
#define CARWASH_HPP

#include <vector>
#include <string>
#include "WashStage.hpp"
#include "Car.hpp"
#include "Constants.hpp"

class CarWash {
public:
    CarWash(std::vector<WashStage *> wash_stages = {}, std::vector<Car *> cars = {}, int available_car_id = FIRST_CAR_ID, int current_time = START_TIME);
    void add_new_worker(std::vector<std::string> parsed_words);
    void add_new_wash_stage(std::vector<std::string> parsed_words);
    std::string handle_car_arrival(std::vector<int> car_stages);
    std::string handle_get_car_status(int car_id);
    std::string handle_get_worker_status(int worker_id);
    std::string handle_get_stage_status(int stage_id);
    std::string handle_pass_one_time();

private:
    std::vector<WashStage *> wash_stages;
    std::vector<Car *> cars;
    int available_car_id;
    int current_time;
    WashStage* find_wash_stage_by_id(int stage_id);
    Car* find_car_by_id(int car_id);
    void sort_car_list_by_id(std::vector<Car*>& car_list);
    std::string report_car_arrival(std::string status, int car_id, int stage_id);
    std::string change_car_stage(Car* car);
};

#endif
