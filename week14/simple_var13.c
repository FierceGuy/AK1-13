// Глава 4 (раздел 4.4), вариант 13
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция записи строк в файл
void wwod(char *path, char *regim) {
	FILE *f;
	char buf[256];
	int len;

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Ошибка открытия файла\n");
		return;
	}

	printf("\nВведите строки (пустая строка - завершение):\n");
	while (1) {
		printf("-> ");
		if (fgets(buf, sizeof(buf), stdin) == NULL) {
			break;
		}

		// Убираем символ Enter ('\n'), который захватывает fgets
		len = strlen(buf);
		if (len > 0 && buf[len - 1] == '\n') {
			buf[len - 1] = '\0';
		}

		if (strlen(buf) == 0) {
			break;
		}
		fprintf(f, "%s\n", buf);
	}
	fclose(f);
}

// Функция вывода содержимого файла
void wiwod(char *path, char *regim) {
	FILE *f;
	char buf[256];

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Файл не найден или пуст.\n");
		return;
	}
	while (fgets(buf, sizeof(buf), f) != NULL) {
		printf("%s", buf);
	}
	fclose(f);
}

// Функция проверки слова на симметричность (1 - да, 0 - нет)
int simmetrichnoe(char *slovo) {
	int i, len;
	len = strlen(slovo);

	if (len == 0) {
		return 0;
	}

	// Если слова из 1 буквы не нужно считать симметричными,
	// можно добавить: if (len == 1) return 0;
	for (i = 0; i < len / 2; i++) {
		if (slovo[i] != slovo[len - 1 - i]) {
			return 0;
		}
	}
	return 1;
}

// Создание второго файла из симметричных слов с указанием их длины
void sozdat_vtoroy_fayl(char *path, char *path2) {
	FILE *f, *f2;
	char buf[256];
	char *slovo;
	int len, kol = 0;

	f = fopen(path, "r");
	if (f == NULL) {
		printf("Исходный файл не найден\n");
		return;
	}

	f2 = fopen(path2, "w");
	if (f2 == NULL) {
		printf("Ошибка создания второго файла\n");
		fclose(f);
		return;
	}

	// Читаем первый файл построчно и разбиваем строки на слова
	while (fgets(buf, sizeof(buf), f) != NULL) {
		slovo = strtok(buf, " ,.!?;:\t\n\r-\"()");
		while (slovo != NULL) {
			if (simmetrichnoe(slovo) == 1) {
				len = strlen(slovo);
				fprintf(f2, "%s %d\n", slovo, len);
				kol++;
			}
			slovo = strtok(NULL, " ,.!?;:\t\n\r-\"()");
		}
	}

	fclose(f);
	fclose(f2);
	printf("Второй файл создан. Найдено симметричных слов: %d\n", kol);
}

// Поиск самого длинного и самого короткого слова во втором файле
void poisk_min_max(char *path2) {
	FILE *f;
	char slovo[256];
	char max_slovo[256], min_slovo[256];
	int len, max_len, min_len;
	int first = 1;

	f = fopen(path2, "r");
	if (f == NULL) {
		printf("Второй файл не найден. Сначала создайте его (пункт 3).\n");
		return;
	}

	while (fscanf(f, "%s %d", slovo, &len) == 2) {
		if (first == 1) {
			min_len = len;
			max_len = len;
			strcpy(min_slovo, slovo);
			strcpy(max_slovo, slovo);
			first = 0;
		} else {
			if (len > max_len) {
				max_len = len;
				strcpy(max_slovo, slovo);
			}
			if (len < min_len) {
				min_len = len;
				strcpy(min_slovo, slovo);
			}
		}
	}
	fclose(f);

	if (first == 1) {
		printf("Во втором файле нет слов.\n");
	} else {
		printf("Самое длинное слово: %s (длина: %d)\n", max_slovo, max_len);
		printf("Самое короткое слово: %s (длина: %d)\n", min_slovo, min_len);
	}
}

int main() {
	char ch;
	char path[50] = "test.txt";
	char path2[50] = "result.txt";

	do {
		printf("\n === МЕНЮ ===\n");
		printf("0. Задать имена файлов (сейчас: %s и %s)\n", path, path2);
		printf("1. Ввод данных в первый файл\n");
		printf("2. Вывод данных из первого файла\n");
		printf("3. Сформировать второй файл (симметричные слова)\n");
		printf("4. Вывод данных из второго файла\n");
		printf("5. Найти самое длинное и короткое слова во втором файле\n");
		printf("6. Выход\n");
		printf("Выбор: ");

		scanf(" %c", &ch);
		while (getchar() != '\n');

		switch (ch) {
			case '0':
				printf("Введите имя первого файла: ");
				scanf("%s", path);
				while (getchar() != '\n');
				printf("Введите имя второго файла: ");
				scanf("%s", path2);
				while (getchar() != '\n');
				break;
			case '1':
				wwod(path, "w");
				break;
			case '2':
				wiwod(path, "r");
				break;
			case '3':
				sozdat_vtoroy_fayl(path, path2);
				break;
			case '4':
				wiwod(path2, "r");
				break;
			case '5':
				poisk_min_max(path2);
				break;
			case '6':
				printf("Выход...\n");
				break;
			default:
				printf("Неверный выбор.\n");
		}
	} while (ch != '6');

	return 0;
}