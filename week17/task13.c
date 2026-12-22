#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    double price;
    char available[16]; // "есть" или "нет"
} dish;
    if (fgets(buf, (int)size, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
        else clear_buf();
    } else {

void clear_buf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void read_line(char *buf, size_t size) {
        buf[0] = '\0';
    }
}

void read_dish(dish *a) {
    do {
        printf("Название блюда: ");
        read_line(a->name, sizeof(a->name));
    } while (a->name[0] == '\0');

    do {
        printf("Цена: ");
        if (scanf("%lf", &a->price) == 1 && a->price >= 0.0) {
            clear_buf();
            break;
        }
        printf("Ошибка! Введите неотрицательное число.\n");
        clear_buf();
    } while (1);

    int av;
    do {
        printf("Наличие (1 - есть, 0 - нет): ");
        if (scanf("%d", &av) == 1 && (av == 0 || av == 1)) {
            clear_buf();
            break;
        }
        printf("Ошибка! Введите 1 или 0.\n");
        clear_buf();
    } while (1);

    strcpy(a->available, av ? "есть" : "нет");
}

void menu(void) {
    printf("\n--- МЕНЮ ---\n"
           "1. INIT (Создание/открытие файла)\n"
           "2. WWOD (Ввод / добавление в конец)\n"
           "3. WIWOD (Просмотр всего файла)\n"
           "4. SEARCH (Наличие и цена блюда)\n"
           "5. AVAILABLE (Все блюда в наличии)\n"
           "6. KORREK (Коррекция записи)\n"
           "7. WIXOD (Выход)\n");
}

void init(FILE **f) {
    char path[100];
    int mode;

    if (*f != NULL) { fclose(*f); *f = NULL; }

    printf("Имя файла (например, menu.dat): ");
    read_line(path, sizeof(path));
    if (path[0] == '\0') return;

    printf("1 - новый файл (w+b)\n2 - существующий (r+b)\nРежим: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        clear_buf();
        printf("Неверный режим!\n");
        return;
    }
    clear_buf();

    *f = fopen(path, mode == 1 ? "w+b" : "r+b");
    printf(*f ? "Файл '%s' открыт!\n" : "Ошибка открытия '%s'!\n", path);
}

void wwod(FILE **f) {
    if (*f == NULL) { printf("Сначала откройте файл (пункт 1)!\n"); return; }

    fseek(*f, 0, SEEK_END);
    int otv = 0;
    do {
        dish a = {0};
        printf("\n");
        read_dish(&a);
        fwrite(&a, sizeof(dish), 1, *f);
        fflush(*f);

        printf("Добавить ещё? (1 - да, 0 - нет): ");
        if (scanf("%d", &otv) != 1) otv = 0;
        clear_buf();
    } while (otv == 1);
}

void wiwod(FILE **f) {
    if (*f == NULL) { printf("Сначала откройте файл (пункт 1)!\n"); return; }

    dish a;
    int k = 0;
    rewind(*f);
    while (fread(&a, sizeof(dish), 1, *f) == 1) {
        printf("\n#%d: %s | Цена: %.2f | Наличие: %s\n", ++k, a.name, a.price, a.available);
    }
    if (k == 0) printf("\nФайл пуст!\n");
}

void find_dish(FILE **f) {
    if (*f == NULL) { printf("Сначала откройте файл (пункт 1)!\n"); return; }

    char target[50];
    printf("Название блюда для поиска: ");
    read_line(target, sizeof(target));

    dish a;
    int found = 0;
    rewind(*f);
    while (fread(&a, sizeof(dish), 1, *f) == 1) {
        if (strcmp(a.name, target) == 0) {
            found = 1;
            printf("\n%s — %s, цена: %.2f\n", a.name, a.available, a.price);
        }
    }
    if (!found) printf("Блюдо \"%s\" не найдено!\n", target);
}

void show_available(FILE **f) {
    if (*f == NULL) { printf("Сначала откройте файл (пункт 1)!\n"); return; }

    dish a;
    int k = 0;
    rewind(*f);
    printf("\n--- Блюда в наличии ---\n");
    while (fread(&a, sizeof(dish), 1, *f) == 1) {
        if (strcmp(a.available, "есть") == 0)
            printf("%d. %s — %.2f\n", ++k, a.name, a.price);
    }
    if (k == 0) printf("Блюд в наличии нет.\n");
}

void korrek(FILE **f) {
    if (*f == NULL) { printf("Сначала откройте файл (пункт 1)!\n"); return; }

    char target[50];
    printf("Название блюда для коррекции: ");
    read_line(target, sizeof(target));

    dish a;
    long n = (long)sizeof(dish);
    int found = 0;
    rewind(*f);
    while (fread(&a, sizeof(dish), 1, *f) == 1) {
        if (strcmp(a.name, target) == 0) {
            found = 1;
            printf("\nТекущее: %s | %.2f | %s\nВведите новые данные:\n",
                   a.name, a.price, a.available);
            read_dish(&a);

            fseek(*f, -n, SEEK_CUR);
            fwrite(&a, sizeof(dish), 1, *f);
            fflush(*f);
            printf("Запись обновлена!\n");
            break;
        }
    }
    if (!found) printf("Блюдо \"%s\" не найдено!\n", target);
}

int main(void) {
    char ch;
    FILE *f = NULL;

    do {
        menu();
        printf("Выбор: ");
        if (scanf(" %c", &ch) != 1) break;
        clear_buf();

        switch (ch) {
            case '1': init(&f); break;
            case '2': wwod(&f); break;
            case '3': wiwod(&f); break;
            case '4': find_dish(&f); break;
            case '5': show_available(&f); break;
            case '6': korrek(&f); break;
            case '7': break;
            default: printf("Неверный пункт меню!\n");
        }
    } while (ch != '7');

    if (f != NULL) fclose(f);
    return 0;
}
