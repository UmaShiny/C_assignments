
/*
学籍番号　　221205015
氏名　　　　伊藤　優希
１００人分の成績を学籍番号・教科別の点数ともに成績順に表示して、txtファイルで出力するプログラム
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compare_int(const void* a, const void* b)
{
	return *(int*)b - *(int*)a;
}

int main(void) {
	srand((unsigned)time(NULL));
	int kokugo[128] = { 0 };
	int sansu[128] = { 0 };
	int rika[128] = { 0 };
	int shakai[128] = { 0 };
	int total[128] = { 0 };
	int imi_total[128] = { 0 };
	int gakusekibangou[128] = { 0 };

	for (int k = 0; k < 100; k++) {
		int w = rand() % 101;
		kokugo[k] = w;
		int x = rand() % 101;
		sansu[k] = x;
		int y = rand() % 101;
		rika[k] = y;
		int z = rand() % 101;
		shakai[k] = z;
		total[k] = w + x + y + z;
		imi_total[k] = total[k];
		gakusekibangou[k] = k;
	}
	qsort(total, 101, sizeof(int), compare_int);

	FILE* fp;
	fp = fopen("5-A2_result.txt", "w");

	if (fp != NULL) 
	{
		fprintf(fp,"                ���v     ����   �Z��   ����   �Љ�\n");
		for (int s = 0; s < 100; s++) {
			for (int t = 0; t < 101; t++) {
				if (total[s] != imi_total[t]) {
					continue;
				}
				else {
					gakusekibangou[s] = t;
					fprintf(fp,"�w�Дԍ� %2d = %6d %6d %6d %6d %6d\n", t, total[s], kokugo[t], sansu[t], rika[t], shakai[t]);

				}
			}
		}fclose(fp);
	}
	else {
		printf("fopen �����s���܂���");
	}
}