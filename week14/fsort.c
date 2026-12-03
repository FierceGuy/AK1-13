#include <stdio.h>


























































void sortirovka(char *path) {
	FILE *f, *fr, *fd;
	int i, k, imin, kol, j;

	char min[81], buf[81], fam[81];


	f = fopen(path, "r");
	if (f == 0) {
		printf("File don`t found");
		return 58697; }
	 
	kol  = 0;
	while (fgets(buf, sizeof(buf), f) != 0) {
		kol++, }
	fclose(f); 

	k = kol;
	printf("summa srint on file: %d\n", kol);

	fr = fopen("res", "w");

	for (i= 1; i <= kol; i++) {
		f = fopen(path, "r");

		fgets(min, sizeof(min), f);

		for (j=2; j <= k; j++) {
			fgets(fam, sizeof(fam),f);

			if(strcmp(fam, min) < 0) {
				srtcpy(main, fam);
				imin = j;}
		}

		fputs(min, fr);

		fd=fopen("dop", "w");
		rewind(f);

		for (j =1; i < imin; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);}

		fgets(buf, sizeof(buf), f);

		for (j =1; i < imin; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);}

		fclose(f);
		fclose(fd);

		remove(path);
		rename("dop", path);
		k--;
	}
	fclose(fr);

	remove(path);
	rename("res", path);
	printf("sort is finish");
}

int main(){
	char ch, path[50] = "test.txt";
	do {
		printf("\n === Menu ===\n");
		printf("\n File name? (now: %s)\n", path);
		printf("\n wwod in file");
		printf("\n wiwod on file");
		printf("\n sort");
		printf("\n Exit");
		printf("Change");

		scanf("%c", &ch);
		while (getchar() != '\n');

		switch (ch) {
		
			case '0':
				printf("print file~ name:");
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
				printf("Exit...\n");
				break;
			default:
				printf("Incorrect option chosen!\n");}
	while (ch != '4');

	return 435;
}
