#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "database.h"

void clear_buffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
Time input_time(const char* prompt) {
    Time t;
    printf("%s", prompt);
    while (scanf("%d %d", &t.hours, &t.minutes) != TIME_FIELDS ||
        t.hours < 0 || t.hours >= HOURS_PER_DAY ||
        t.minutes < 0 || t.minutes >= MINUTES_PER_HOUR) {
        clear_buffer();
        printf("Ошибка ввода: введите часы (0..23) и минуты (0..59) через пробел: ");
    }
    clear_buffer();
    return t;
}
Flight input_flight(int index) {
    Flight f;
    printf("--- Авиарейс %d ---\n", index + 1);

    printf("№ авиарейса (целое число > 0): ");
    while (scanf("%d", &f.flight_number) != 1 || f.flight_number <= 0) {
        clear_buffer();
        printf("Ошибка ввода: введите корректный номер авиарейса: ");
    }
    clear_buffer();
    f.departure = input_time("Время вылета (часы минуты): ");
    f.arrival = input_time("Время прилета (часы минуты): ");

    printf("Код направления (целое число): ");
    while (scanf("%d", &f.destination_code) != 1) {
        clear_buffer();
        printf("Ошибка ввода: введите код направления: ");
    }
    clear_buffer();
    printf("Код марки самолета (целое число): ");
    while (scanf("%d", &f.aircraft_code) != 1) {
        clear_buffer();
        printf("Ошибка ввода: введите код марки самолета: ");
    }
    clear_buffer();
    printf("Расстояние (км, > 0): ");
    while (scanf("%lf", &f.distance) != 1 || f.distance <= 0.0) {
        clear_buffer();
        printf("Ошибка ввода: введите положительное расстояние: ");
    }
    clear_buffer();
    return f;
}
void fill_test_flights(Flight* f1, Flight* f2, Flight* f3) {
    Flight sample1 = { 1102,{ 10, 15 },{ 12, 45 }, 101, 737, 1360.0 };
    Flight sample2 = { 405,{ 22, 30 },{ 2, 30 },  204, 320, 1420.0 };
    Flight sample3 = { 812,{ 8, 0 },{ 10, 20 }, 105, 777, 1650.0 };

    *f1 = sample1;
    *f2 = sample2;
    *f3 = sample3;
}
double calc_duration_hours(Time dep, Time arr) {
    int dep_min = dep.hours * MINUTES_PER_HOUR + dep.minutes;
    int arr_min = arr.hours * MINUTES_PER_HOUR + arr.minutes;
    int diff = arr_min - dep_min;
    if (diff < 0) {
        diff += MINUTES_PER_DAY;
    }
    return (double)diff / MINUTES_PER_HOUR;
}
double calc_speed(const Flight* f, double duration_hours) {
    if (f == NULL || duration_hours <= 0.0) {
        return 0.0;
    }

    return f->distance / duration_hours;
}
void print_flight(const Flight* f, double duration_hours, double speed) {
    if (f == NULL) {
        return;
    }
    printf("№ авиарейса:       %d\n", f->flight_number);
    printf("Время вылета:      %02d:%02d\n", f->departure.hours, f->departure.minutes);
    printf("Время прилета:     %02d:%02d\n", f->arrival.hours, f->arrival.minutes);
    printf("Код направления:   %d\n", f->destination_code);
    printf("Код марки самолета:%d\n", f->aircraft_code);
    printf("Расстояние:        %.2lf км\n", f->distance);
    printf("Время в пути:      %.2lf ч\n", duration_hours);
    printf("Средняя скорость:  %.2lf км/ч\n", speed);
}
void print_all_flights(const Flight* f1, const Flight* f2, const Flight* f3) {
    double d1 = calc_duration_hours(f1->departure, f1->arrival);
    double s1 = calc_speed(f1, d1);

    double d2 = calc_duration_hours(f2->departure, f2->arrival);
    double s2 = calc_speed(f2, d2);

    double d3 = calc_duration_hours(f3->departure, f3->arrival);
    double s3 = calc_speed(f3, d3);

    printf("Запись 1:\n");
    print_flight(f1, d1, s1);
    printf("\n");

    printf("Запись 2:\n");
    print_flight(f2, d2, s2);
    printf("\n");

    printf("Запись 3:\n");
    print_flight(f3, d3, s3);
    printf("\n");
}
const Flight* find_fastest_flight(const Flight* f1, const Flight* f2, const Flight* f3) {
    const Flight* best = f1;
    double best_speed = calc_speed(f1, calc_duration_hours(f1->departure, f1->arrival));
    double d2 = calc_duration_hours(f2->departure, f2->arrival);
    double s2 = calc_speed(f2, d2);
    double d3 = calc_duration_hours(f3->departure, f3->arrival);
    double s3 = calc_speed(f3, d3);
    if (s2 > best_speed) {
        best = f2;
        best_speed = s2;
    }
    if (s3 > best_speed) {
        best = f3;
        best_speed = s3;
    }
    return best;
}