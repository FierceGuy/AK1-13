#include <stdio.h>
#include <ctype.h>

int main() {
    FILE *f1 = fopen("file1.txt", "w");
    if (!f1) return 1;
    fputs("Привет, мир! Тест 123 test@mail.ru #tag.", f1);
    fclose(f1);

    f1 = fopen("file1.txt", "r");
    FILE *f2 = fopen("file2.txt", "w");
    if (!f1 || !f2) return 1;

    char w[1024];
    while (fscanf(f1, "%1023s", w) == 1) {
        int count = 0;
        for (int i = 0; w[i]; i++) {
            unsigned char c = (unsigned char)w[i];
            if (c < 128 && !isalnum(c)) count++;
        }
        if (count) fprintf(f2, "%s - %d\n", w, count);
    }

    fclose(f1);
    fclose(f2);
    return 0;
}
