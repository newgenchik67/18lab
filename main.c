#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "database.h"

int main(void) {
    Flight f1;
    Flight f2;
    Flight f3;
    const Flight* fastest;
    double duration;
    double speed;
    int mode;
    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");
    printf("Анализ авиарейсов: поиск рейса с максимальной скоростью\n\n");
    printf("Выберите режим ввода:\n");
    printf("%d - ручной ввод (%d записей)\n", MODE_MANUAL, FLIGHTS_COUNT);
    printf("%d - тестовые данные (%d записи)\n", MODE_TEST, FLIGHTS_COUNT);
    printf("Ваш выбор: ");
    while (scanf("%d", &mode) != 1 || (mode != MODE_MANUAL && mode != MODE_TEST)) {
        clear_buffer();
        printf("Ошибка ввода: введите %d или %d: ", MODE_MANUAL, MODE_TEST);
    }
    clear_buffer();
    printf("\n");
    if (mode == MODE_MANUAL) {
        f1 = input_flight(0);
        printf("\n");
        f2 = input_flight(1);
        printf("\n");
        f3 = input_flight(2);
        printf("\n");
    }
    else {
        fill_test_flights(&f1, &f2, &f3);
        printf("Загружены тестовые записи:\n\n");
        print_all_flights(&f1, &f2, &f3);
    }
    fastest = find_fastest_flight(&f1, &f2, &f3);
    duration = calc_duration_hours(fastest->departure, fastest->arrival);
    speed = calc_speed(fastest, duration);
    printf("=== Авиарейс с максимальной скоростью ===\n");
    print_flight(fastest, duration, speed);
    return 0;
}