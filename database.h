#ifndef DATABASE_H
#define DATABASE_H

#define HOURS_PER_DAY 24
#define MINUTES_PER_HOUR 60
#define MINUTES_PER_DAY (HOURS_PER_DAY * MINUTES_PER_HOUR)
#define TIME_FIELDS 2
#define FLIGHTS_COUNT 3

#define MODE_MANUAL 1
#define MODE_TEST 2

typedef struct {
    int hours;
    int minutes;
} Time;
typedef struct {
    int flight_number;
    Time departure;
    Time arrival;
    int destination_code;
    int aircraft_code;
    double distance;
} Flight;
void clear_buffer(void);
Time input_time(const char* prompt);
Flight input_flight(int index);
void fill_test_flights(Flight* f1, Flight* f2, Flight* f3);
double calc_duration_hours(Time dep, Time arr);
double calc_speed(const Flight* f, double duration_hours);
void print_flight(const Flight* f, double duration_hours, double speed);
void print_all_flights(const Flight* f1, const Flight* f2, const Flight* f3);
const Flight* find_fastest_flight(const Flight* f1, const Flight* f2, const Flight* f3);
#endif