// Глава 4, упр. 3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Функция записи строк в файл
void wwod (char *path, char *regim) {
	FILE *f;
	char buf[81];

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Ошибка открытия файла\n");
		return;
	}

	printf("\n Введите строку: \n");
	while (1) {
		printf("-> ");
		if(fgets(buf, sizeof(buf), stdin) == NULL) break;

		//Убираем символ Enter ('\n'), который захватывает fgets
		size_t len = strlen(buf);
		if (len > 0 && buf[len -1] == '\n') {
			buf[len -1] == '\0';
		}
		if (strlen(buf) == 0) {
			break;
		}
		fprintf(f, "%s\n", buf);
	}
	fclose(f);
}

//Функция вывода содердимого файла
void wiwod(char *path, char *regim) {
	FILE *f;
	char buf[81];

	f = fopen(path, regim);
	if (f == NULL) {
		printf("Файл не найден или пуст. \n");
		return;
	}
	while (fgets(buf, sizeof(buf), f) != NULL) {
		printf("%s", buf);
	}
	fclose(f);
}

//Функция сортировки
void sortirovka(char *path) {
	FILE *f, *fr, *fd; // f-исходный, fr-результирующий, fd-временный
	int i, k, imin, kol, j;

	char min[81], buf[81], fam[81];

	//1. Считаем количество строк в исходном файле
	f = fopen(path, "r");
	if (f == NULL) {
		printf("Файл не найден\n");
		return;
	}

	kol = 0;
	while (fgets(buf, sizeof(buf), f) != NULL) {
		kol++;
	}
	fclose(f);

	k = kol;
	printf("Количество строк в файле: %d\n", kol);

	fr = fopen("res", "w");

	//2. Внешний цикл сортировки
	for (i = 1; i <= kol; i++) {
		f = fopen(path, "r"); //Открываем исходный файл заново на каждом шаге
		fgets(min, sizeof(min), f);
		imin = 1;

		//3. Поиск минимальной строки
		for (i = 2; j <= k; j++) {
			fgets(fam, sizeof(fam), f);
			//Если текущая строка меньше минмальной (по алфавиту)
			if(strcmp(fam, min) < 0) {
				strcpy(min, fam); //Запоминаем новую меньшую строку
				imin = j;
			}

		}

		//4.Запись минимальной строки в результирующий файл
		fputs(min, fr);

		//5. Перезапись исходного файла без минимальной строки
		fd = fopen("dop", "w"); //Временный файл
		rewind(f);

		//Перезаписываем всё, что было до минимальной строки
		for (j = 1; j < imin; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);
		}

		//Пропускаем (читаем, но не пишем) минимальную строку
		fgets(buf, sizeof (buf), f);

		//Переписываем всё, что было ПОСЛЕ минимальной строки
		for (j = 1; j < imin; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);
		}
		fclose(f);
		fclose(fd);

		//6.Обновление исходного файла
		remove(path); //удаляем старый исходный файл
		rename("dop", path);
	       	k--;	
	}
	fclose(fr);

	//7.Финальная замена
	remove(path); //Удаляем пустой/оставшийся исходный файл
	rename("res", path); // Переименовыаем результат в исходной имя
	printf("Сортировка завершина");
}

int main() {
	char ch,path[50] = "test.txt";
	do {
		printf("\n === МЕНЮ ===\n");
		printf("0. Задать имя файла (сейчас: %s)\n", path);	
		printf("1. Ввод данных в файл\n");
		printf("2. Вывод данных из файла\n");
		printf("3.Сортировка данных\n");	
		printf("4.Выход\n");
		printf("Выбор: ");

		//Считываем символ и очищаем буфер от Enter
		scanf(" %c", &ch);
		while (getchar() != '\n');

		switch (ch) {
			case '0':
				printf("Введите имя файла: ");
				scanf("%s", path);
				while (getchar() != '\n');
				break;
			case '1':
				wwod(path, "w");
				break;
			case '2':
				wiwod(path, "r");
				break;
			case '3':
				sortirovka(path);
				break;
			case '4':
				printf("Выход...\n");
				break;
			default:
				printf("Неверный выбор:\n");
		}
	}while (ch != '4');
	return 0;
}	

