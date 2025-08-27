#ifndef CAR_HPP
#define CAR_HPP

#include <vector>
#include <string>

class Car
{
public:
    Car(int id, std::vector<int> stages);
    void change_status(std::string status);
    int get_id();
    std::string get_status();
    int get_current_stage();
    bool is_done();
    int go_next_stage();

private:
    int id;
    std::vector<int> stages;
    int current_stage_index;
    std::string status;
};

#endif