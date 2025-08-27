#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

const int IN_LINE_TRAVEL_TIME = 1;
const int CHANGE_LINE_TIME = 2;

struct line
{
    int number;
    vector<int> stations;
};

struct station
{
    int line;
    int number;
};

void extract_inputs(int &number_lines, vector<line> &lines_list, station &start, station &destination)
{

    cin >> number_lines;
    for (int i = 0; i < number_lines; ++i)
    {
        line new_line;
        cin >> new_line.number;
        for (int j = 0; j < new_line.number; ++j)
        {
            int station_number;
            cin >> station_number;
            new_line.stations.push_back(station_number);
        }
        lines_list.push_back(new_line);
    }
    cin >> start.line;
    cin >> start.number;

    cin >> destination.line;
    cin >> destination.number;
}

int find_quickest_time(const vector<line> &lines_list, station current, station &destination, int current_time = 0,
                       vector<station> visited_stations = {})
{

    if ((current.line == destination.line) && (current.number == destination.number))
    {
        return current_time;
    }
    else if (lines_list[current.line - 1].stations[current.number - 1] == destination.line 
             && lines_list[destination.line - 1].stations[destination.number - 1] == current.line)
    {
        return current_time;
    }

    int shortest_time = INT_MAX;

    visited_stations.push_back(current);

    for (int nextStation_index : {current.number - 1 - 1, current.number - 1 + 1})
    {
        if ((nextStation_index >= 0) && (nextStation_index < lines_list[current.line - 1].number))
        {
            station next_station;
            next_station.line = current.line;
            next_station.number = nextStation_index + 1;
            auto already_visited = find_if(visited_stations.begin(), visited_stations.end(), [&next_station](const station &s)
                                           { return s.line == next_station.line && s.number == next_station.number; });

            if (already_visited == visited_stations.end())
            {
                shortest_time = min(shortest_time, find_quickest_time(lines_list, next_station, destination,
                                                                      current_time + IN_LINE_TRAVEL_TIME, visited_stations));
            }
        }
    }

    int crossed_line = lines_list[current.line - 1].stations[current.number - 1];
    if (crossed_line != 0)
    {
        station next_station;
        next_station.line = crossed_line;
        for (int i = 0; i < lines_list[crossed_line - 1].number; ++i)
        {
            if (lines_list[crossed_line - 1].stations[i] == current.line)
            {
                next_station.number = i + 1;
                break;
            }
        }
        auto already_visited = find_if(visited_stations.begin(), visited_stations.end(), [&next_station](const station &s)
                                       { return s.line == next_station.line && s.number == next_station.number; });

        if (already_visited == visited_stations.end())
        {
            shortest_time = min(shortest_time, find_quickest_time(lines_list, next_station, destination,
                                                                  current_time + CHANGE_LINE_TIME, visited_stations));
        }
    }

    return shortest_time;
}

int main()
{

    int number_lines;
    vector<line> lines_list;
    station start, destination;
    int travel_time = 0;

    extract_inputs(number_lines, lines_list, start, destination);
    travel_time = find_quickest_time(lines_list, start, destination);

    cout << travel_time << endl;

    return 0;
}