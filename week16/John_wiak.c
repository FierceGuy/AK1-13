
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define POLYGON_DAT "polygon.dat"

typedef struct {
    double x;
    double y;
} vec2;

void add_point();
void remove_points();
void dump_points();
void calculate_perimeter();

void menu() {
    int o = 0;

    do {
        fprintf(stdout,
                "Доступные действия:\n"
                "0 - Выход\n"
                "1 - Добавить точку\n"
                "2 - Удалить все точки\n"
                "3 - Вывести все точки\n"
                "4 - Вычислить периметр\n"
                "Ваш выбор: ");

        if (fscanf(stdin, "%d", &o) != 1) {
            fprintf(stderr, "Ошибка ввода!");
            exit(1);
        }

        switch (o) {
            case 1: add_point(); break;
            case 2: remove_points(); break;
            case 3: dump_points(); break;
            case 4: calculate_perimeter(); break;
            case 0: break;
            default:
                fprintf(stderr, "Неверный пункт меню!\n");
        }

    } while (o != 0);
}

void add_point() {
    FILE *out = fopen(POLYGON_DAT, "ab");

    if (out == NULL) {
        fprintf(stderr, "Ошибка открытия файла!");
        exit(2);
    }

    fprintf(stdout, "Ввод координат точки:\n");

    vec2 v;

    fprintf(stdout, ".x: ");
    if (fscanf(stdin, "%lf", &v.x) != 1) {
        fprintf(stderr, "Ошибка ввода координаты x!");
        fclose(out);
        exit(3);
    }

    fprintf(stdout, ".y: ");
    if (fscanf(stdin, "%lf", &v.y) != 1) {
        fprintf(stderr, "Ошибка ввода координаты y!");
        fclose(out);
        exit(4);
    }

    if (fwrite(&v, sizeof(vec2), 1, out) != 1) {
        fprintf(stderr, "Ошибка записи точки в файл!");
        fclose(out);
        exit(5);
    }

    fclose(out);
}

void remove_points() {
    if (remove(POLYGON_DAT) != 0) {
        fprintf(stderr, "Ошибка удаления файла!\n");
    } else {
        fprintf(stdout, "Все точки удалены!\n");
    }
}

void dump_points() {
    FILE *in = fopen(POLYGON_DAT, "rb");

    if (in == NULL) {
        fprintf(stderr, "Ошибка открытия файла для чтения!\n");
        return;
    }

    fprintf(stdout, "Координаты точек:\n");

    vec2 v;

    while (fread(&v, sizeof(vec2), 1, in) == 1) {
        fprintf(stdout, "(%.6f; %.6f)\n", v.x, v.y);
    }

    fclose(in);
}

void calculate_perimeter() {
    FILE *in = fopen(POLYGON_DAT, "rb");

    if (in == NULL) {
        fprintf(stderr, "Ошибка открытия файла!\n");
        return;
    }

    vec2 first, prev, current;
    double perimeter = 0;
    int count = 0;

    
    if (fread(&first, sizeof(vec2), 1, in) != 1) {
        fprintf(stderr, "Нет точек в файле!\n");
        fclose(in);
        return;
    }

    prev = first;
    count++;

    
    while (fread(&current, sizeof(vec2), 1, in) == 1) {

        double dx = current.x - prev.x;
        double dy = current.y - prev.y;

        perimeter += sqrt(dx * dx + dy * dy);

        prev = current;
        count++;
    }

    fclose(in);

    if (count < 3) {
        fprintf(stderr, "Для многоугольника нужно минимум 3 точки!\n");
        return;
    }

    
    double dx = first.x - prev.x;
    double dy = first.y - prev.y;

    perimeter += sqrt(dx * dx + dy * dy);

    fprintf(stdout, "Периметр многоугольника: %.6f\n", perimeter);
}

int main() {
    menu();
    return 0;
}
