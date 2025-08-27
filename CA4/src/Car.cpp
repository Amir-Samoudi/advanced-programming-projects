#include "Car.hpp"
#include "Constants.hpp"
#include <vector>
#include <string>

using namespace std;

Car::Car(int id, vector<int> stages)
{
    this->id = id;
    this->stages = stages;
    this->current_stage_index = 0;
    this->status = IN_LINE;
}

void Car::change_status(string status)
{
    this->status = status;
}

int Car::get_id()
{
    return id;
}

string Car::get_status()
{
    return status;
}

int Car::get_current_stage()
{
    return stages[current_stage_index];
}

bool Car::is_done()
{
    if (current_stage_index == stages.size() - 1)
        return true;
    else
        return false;
}

int Car::go_next_stage()
{
    current_stage_index++;
    return stages[current_stage_index];
}