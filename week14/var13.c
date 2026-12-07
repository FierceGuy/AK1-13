// Глава 4 (раздел 4.4), вариант 13
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция записи строк в файл
void wwod(char *path, char *regim) {
	FILE *f;
	char buf[256];

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Ошибка открытия файла\n");
		return;
	}

	printf("\nВведите строки (пустая строка — завершение ввода):\n");
	while (1) {
		printf("-> ");
		if (fgets(buf, sizeof(buf), stdin) == NULL) break;

		size_t len = strlen(buf);
		// Если строка длиннее буфера, очищаем остаток строки в stdin
		if (len > 0 && buf[len - 1] != '\n') {
			int c;
			while ((c = getchar()) != '\n' && c != EOF);
		}

		// Убираем символы конца строки ('\n' и '\r')
		while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
			buf[--len] = '\0';
		}

		if (len == 0) {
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
	int empty = 1;
	int has_nl = 1;

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Файл %s не найден или пуст.\n", path);
		return;
	}
	while (fgets(buf, sizeof(buf), f) != NULL) {
		size_t len = strlen(buf);
		printf("%s", buf);
		has_nl = (len > 0 && buf[len - 1] == '\n');
		empty = 0;
	}
	if (empty) {
		printf("Файл %s пуст.\n", path);
	} else if (!has_nl) {
		printf("\n");
	}
	fclose(f);
}

// Декодирует очередной символ строки (UTF-8 или однобайтовая кодировка)
void decode_char(const char *s, int *byte_len, unsigned int *code, int *is_single_byte) {
	unsigned char b0 = (unsigned char)s[0];
	*is_single_byte = 0;

	if ((b0 & 0x80) == 0) {
		*code = b0;
		*byte_len = 1;
	} else if ((b0 & 0xE0) == 0xC0 &&
	           s[1] != '\0' && (((unsigned char)s[1] & 0xC0) == 0x80)) {
		unsigned char b1 = (unsigned char)s[1];
		*code = ((b0 & 0x1F) << 6) | (b1 & 0x3F);
		*byte_len = 2;
	} else if ((b0 & 0xF0) == 0xE0 &&
	           s[1] != '\0' && s[2] != '\0' &&
	           (((unsigned char)s[1] & 0xC0) == 0x80) &&
	           (((unsigned char)s[2] & 0xC0) == 0x80)) {
		unsigned char b1 = (unsigned char)s[1];
		unsigned char b2 = (unsigned char)s[2];
		*code = ((b0 & 0x0F) << 12) | ((b1 & 0x3F) << 6) | (b2 & 0x3F);
		*byte_len = 3;
	} else if ((b0 & 0xF8) == 0xF0 &&
	           s[1] != '\0' && s[2] != '\0' && s[3] != '\0' &&
	           (((unsigned char)s[1] & 0xC0) == 0x80) &&
	           (((unsigned char)s[2] & 0xC0) == 0x80) &&
	           (((unsigned char)s[3] & 0xC0) == 0x80)) {
		unsigned char b1 = (unsigned char)s[1];
		unsigned char b2 = (unsigned char)s[2];
		unsigned char b3 = (unsigned char)s[3];
		*code = ((b0 & 0x07) << 18) | ((b1 & 0x3F) << 12) | ((b2 & 0x3F) << 6) | (b3 & 0x3F);
		*byte_len = 4;
	} else {
		*code = b0;
		*byte_len = 1;
		*is_single_byte = 1;
	}
}

// Проверяет, является ли символ частью слова (буквой или цифрой)
int is_word_code(unsigned int code, int is_single_byte) {
	if (is_single_byte) {
		// Для однобайтовой кодировки CP1251: А-Я, а-я, Ё, ё
		return (code >= 0xC0 && code <= 0xFF) || code == 0xA8 || code == 0xB8;
	}
	if (code >= '0' && code <= '9') return 1;
	if (code >= 'A' && code <= 'Z') return 1;
	if (code >= 'a' && code <= 'z') return 1;
	// Кириллица и другие буквы в Unicode (исключая знаки пунктуации вроде «», —, №)
	if (code >= 0x00C0 && code != 0x00D7 && code != 0x00F7 &&
	    !(code >= 0x2000 && code <= 0x27BF)) {
		return 1;
	}
	return 0;
}

// Приведение к нижнему регистру (чтобы "Шалаш" тоже считалось симметричным)
unsigned int to_lower_code(unsigned int code, int is_single_byte) {
	if (is_single_byte) {
		if (code >= 0xC0 && code <= 0xDF) return code + 0x20;
		if (code == 0xA8) return 0xB8;
		return code;
	}
	if (code >= 'A' && code <= 'Z') return code + 32;
	if (code >= 0x0410 && code <= 0x042F) return code + 0x20;
	if (code == 0x0401) return 0x0451;
	return code;
}

// Проверка слова на симметричность
int is_simmetrichnoe(const unsigned int *codes, int len) {
	int i;
	// Если однобуквенные слова ("и", "в", "а") не считать симметричными,
	// замените условие len <= 0 на len <= 1
	if (len <= 0) {
		return 0;
	}
	for (i = 0; i < len / 2; i++) {
		if (codes[i] != codes[len - 1 - i]) {
			return 0;
		}
	}
	return 1;
}

// Функция создания второго файла с симметричными словами и их длинами
void poisk_simmetrichnyh(char *path, char *path2) {
	FILE *f, *f2;
	char buf[4096];
	char word_bytes[256];
	unsigned int word_codes[256];
	int wbytes = 0, wchars = 0;
	int kol = 0;

	f = fopen(path, "r");
	if (f == NULL) {
		printf("Файл %s не найден.\n", path);
		return;
	}

	f2 = fopen(path2, "w");
	if (f2 == NULL) {
		printf("Ошибка создания файла %s.\n", path2);
		fclose(f);
		return;
	}

	while (fgets(buf, sizeof(buf), f) != NULL) {
		int i = 0;
		while (buf[i] != '\0') {
			int blen = 0, is_sb = 0;
			unsigned int code = 0;
			decode_char(&buf[i], &blen, &code, &is_sb);

			if (is_word_code(code, is_sb)) {
				if (wbytes + blen < (int)sizeof(word_bytes) - 1 && wchars < 256) {
					int k;
					for (k = 0; k < blen; k++) {
						word_bytes[wbytes++] = buf[i + k];
					}
					word_codes[wchars++] = to_lower_code(code, is_sb);
				}
			} else {
				if (wchars > 0) {
					word_bytes[wbytes] = '\0';
					if (is_simmetrichnoe(word_codes, wchars)) {
						fprintf(f2, "%s %d\n", word_bytes, wchars);
						kol++;
					}
					wbytes = 0;
					wchars = 0;
				}
			}
			i += blen;
		}
	}

	// Обработка последнего слова, если файл не заканчивается пробелом или '\n'
	if (wchars > 0) {
		word_bytes[wbytes] = '\0';
		if (is_simmetrichnoe(word_codes, wchars)) {
			fprintf(f2, "%s %d\n", word_bytes, wchars);
			kol++;
		}
	}

	fclose(f);
	fclose(f2);

	if (kol == 0) {
		printf("Симметричные слова не найдены. Файл %s пуст.\n", path2);
	} else {
		printf("Второй файл (%s) сформирован. Найдено симметричных слов: %d\n", path2, kol);
	}
}

// Функция поиска самого длинного и самого короткого слов во втором файле
void min_max_slova(char *path2) {
	FILE *f;
	char buf[512];
	char word[256];
	int len, min_len = 0, max_len = 0;
	int first = 1;

	f = fopen(path2, "r");
	if (f == NULL) {
		printf("Файл %s не найден. Сначала сформируйте второй файл (пункт 3).\n", path2);
		return;
	}

	// 1. Определяем минимальную и максимальную длины слов во втором файле
	while (fgets(buf, sizeof(buf), f) != NULL) {
		if (sscanf(buf, "%255s %d", word, &len) == 2) {
			if (first) {
				min_len = max_len = len;
				first = 0;
			} else {
				if (len < min_len) min_len = len;
				if (len > max_len) max_len = len;
			}
		}
	}

	if (first) {
		printf("Во втором файле (%s) нет слов.\n", path2);
		fclose(f);
		return;
	}

	// 2. Выводим самое длинное слово (или все слова с максимальной длиной)
	rewind(f);
	printf("\nСамое длинное слово (длина %d): ", max_len);
	first = 1;
	while (fgets(buf, sizeof(buf), f) != NULL) {
		if (sscanf(buf, "%255s %d", word, &len) == 2 && len == max_len) {
			if (!first) printf(", ");
			printf("%s", word);
			first = 0;
		}
	}
	printf("\n");

	// 3. Выводим самое короткое слово (или все слова с минимальной длиной)
	rewind(f);
	printf("Самое короткое слово (длина %d): ", min_len);
	first = 1;
	while (fgets(buf, sizeof(buf), f) != NULL) {
		if (sscanf(buf, "%255s %d", word, &len) == 2 && len == min_len) {
			if (!first) printf(", ");
			printf("%s", word);
			first = 0;
		}
	}
	printf("\n");

	fclose(f);
}

int main(void) {
	char ch;
	char path[50] = "test.txt";
	char path2[50] = "result.txt";

	do {
		printf("\n === МЕНЮ ===\n");
		printf("0. Задать имена файлов (сейчас: %s и %s)\n", path, path2);
		printf("1. Ввод данных в первый файл\n");
		printf("2. Вывод данных из первого файла\n");
		printf("3. Сформировать второй файл (симметричные слова и их длины)\n");
		printf("4. Вывод данных из второго файла\n");
		printf("5. Найти самое длинное и самое короткое слова во втором файле\n");
		printf("6. Выход\n");
		printf("Выбор: ");

		if (scanf(" %c", &ch) != 1) break;
		int c;
		while ((c = getchar()) != '\n' && c != EOF);

		switch (ch) {
			case '0':
				printf("Введите имя первого файла: ");
				scanf("%49s", path);
				while ((c = getchar()) != '\n' && c != EOF);
				printf("Введите имя второго файла: ");
				scanf("%49s", path2);
				while ((c = getchar()) != '\n' && c != EOF);
				break;
			case '1':
				wwod(path, "w");
				break;
			case '2':
				wiwod(path, "r");
				break;
			case '3':
				poisk_simmetrichnyh(path, path2);
				break;
			case '4':
				wiwod(path2, "r");
				break;
			case '5':
				min_max_slova(path2);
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