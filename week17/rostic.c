#include <stdio.h>

struct Tovar { char name[50]; int norm, fact; } t;

void view() {
    FILE *f = fopen("shop.bin", "rb");
    for (int k = 0; k < 3; k++) {
        rewind(f);
        printf("\n--- %s ---\n", k == 0 ? "ВСЕ ТОВАРЫ" : k == 1 ? "ДОСТАТОЧНЫЙ ЗАПАС" : "МЕНЬШЕ НОРМЫ");
        while (fread(&t, sizeof(t), 1, f))
            if (k == 0 || (k == 1 && t.fact >= t.norm) || (k == 2 && t.fact < t.norm))
                printf("%s: норма=%d, факт=%d\n", t.name, t.norm, t.fact);
    }
    fclose(f);
}

int main() {
    FILE *f = fopen("shop.bin", "wb");
    int n, c, i;

    // 1. Запись исходных данных в файл
    printf("Кол-во начальных товаров: "); scanf("%d", &n);
    while (n--) {
        printf("Название, норматив, факт: ");
        scanf("%s %d %d", t.name, &t.norm, &t.fact);
        fwrite(&t, sizeof(t), 1, f);
    }
    fclose(f);

    // Меню операций
    while (1) {
        printf("\n1-Добавить 2-Коррекция 3-Просмотр/Отчет 0-Выход: ");
        scanf("%d", &c);
        if (!c) break;

        if (c == 1) { // Добавление в конец файла
            f = fopen("shop.bin", "ab");
            printf("Название, норматив, факт: ");
            scanf("%s %d %d", t.name, &t.norm, &t.fact);
            fwrite(&t, sizeof(t), 1, f);
            fclose(f);
        } 
        else if (c == 2) { // Коррекция фактического количества по номеру (с 0)
            f = fopen("shop.bin", "r+b");
            printf("Индекс записи (с 0): "); scanf("%d", &i);
            fseek(f, i * sizeof(t), SEEK_SET);
            fread(&t, sizeof(t), 1, f);
            printf("Новое факт. кол-во для %s: ", t.name);
            scanf("%d", &t.fact);
            fseek(f, i * sizeof(t), SEEK_SET);
            fwrite(&t, sizeof(t), 1, f);
            fclose(f);
        } 
        else if (c == 3) view();
    }
    return 0;
}
