
/*
学籍番号　　221205015
氏名　　　　伊藤　優希
五人分の二学期の成績を学籍番号とともに成績順に表示して、txtファイルで出力するプログラム
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int compare_int(const void* a, const void* b)
{
	return *(int*)b - *(int*)a;
}

struct SeisekiData
{
	int kokugo;
	int sugaku;
	int rika;
	int shakai;
	int total;
};

int main(void)
{
	int gakusekibangou = 0;
	
	struct SeisekiData seiseki1, seiseki2, seiseki3, seiseki4, seiseki5, seisekiA1, seisekiA2, 
		seisekiA3, seisekiA4, seisekiA5, seisekiB1, seisekiB2, seisekiB3, seisekiB4,seisekiB5;

	seisekiA1.kokugo = 90, seisekiA1.sugaku = 60, seisekiA1.rika = 80, seisekiA1.shakai = 60;
	seisekiB1.kokugo = 70, seisekiB1.sugaku = 60, seisekiB1.rika = 70, seisekiB1.shakai = 95;

	seisekiA1.total = seisekiA1.kokugo + seisekiA1.sugaku + seisekiA1.rika + seisekiA1.shakai;
	seisekiB1.total = seisekiB1.kokugo + seisekiB1.sugaku + seisekiB1.rika + seisekiB1.shakai;

	seisekiA2.kokugo = 100, seisekiA2.sugaku = 25, seisekiA2.rika = 80, seisekiA2.shakai = 60;
	seisekiB2.kokugo = 80, seisekiB2.sugaku = 50, seisekiB2.rika = 70, seisekiB2.shakai = 80;

	seisekiA2.total = seisekiA2.kokugo + seisekiA2.sugaku + seisekiA2.rika + seisekiA2.shakai;
	seisekiB2.total = seisekiB2.kokugo + seisekiB2.sugaku + seisekiB2.rika + seisekiB2.shakai;

	seisekiA3.kokugo = 65, seisekiA3.sugaku = 55, seisekiA3.rika = 80, seisekiA3.shakai = 80;
	seisekiB3.kokugo = 80, seisekiB3.sugaku = 45, seisekiB3.rika = 75, seisekiB3.shakai = 90;

	seisekiA3.total = seisekiA3.kokugo + seisekiA3.sugaku + seisekiA3.rika + seisekiA3.shakai;
	seisekiB3.total = seisekiB3.kokugo + seisekiB3.sugaku + seisekiB3.rika + seisekiB3.shakai;

	seisekiA4.kokugo = 45, seisekiA4.sugaku = 80, seisekiA4.rika = 60, seisekiA4.shakai = 100;
	seisekiB4.kokugo = 45, seisekiB4.sugaku = 80, seisekiB4.rika = 60, seisekiB4.shakai = 50;

	seisekiA4.total = seisekiA4.kokugo + seisekiA4.sugaku + seisekiA4.rika + seisekiA4.shakai;
	seisekiB4.total = seisekiB4.kokugo + seisekiB4.sugaku + seisekiB4.rika + seisekiB4.shakai;

	seisekiA5.kokugo = 100, seisekiA5.sugaku = 100, seisekiA5.rika = 100, seisekiA5.shakai = 100;
	seisekiB5.kokugo = 90, seisekiB5.sugaku = 80, seisekiB5.rika = 80, seisekiB5.shakai = 80;

	seisekiA5.total = seisekiA5.kokugo + seisekiA5.sugaku + seisekiA5.rika + seisekiA5.shakai;
	seisekiB5.total = seisekiB5.kokugo + seisekiB5.sugaku + seisekiB5.rika + seisekiB5.shakai;

	seiseki1.total = seisekiA1.total + seisekiB1.total;
	seiseki2.total = seisekiA2.total + seisekiB2.total;
	seiseki3.total = seisekiA3.total + seisekiB3.total;
	seiseki4.total = seisekiA4.total + seisekiB4.total;
	seiseki5.total = seisekiA5.total + seisekiB5.total;
	
	int totalset[5] = { seiseki1.total,seiseki2.total,seiseki3.total,seiseki4.total,seiseki5.total };
	int Numtotalset[5] = { seiseki1.total,seiseki2.total,seiseki3.total,seiseki4.total,seiseki5.total };

	qsort(totalset, 5, sizeof(int), compare_int);

	FILE* fp;

	fp = fopen("5-A1-result.txt", "w");

	if (fp != NULL) {
		for (int k = 0; k < 5; k++)
		{
			for (int j = 0; j < 5; j++)
			{
				if (totalset[k] != Numtotalset[j])
				{
					continue;
				}
				else
				{
					gakusekibangou = j + 1;
				}
			}
			fprintf(fp, "�w�Дԍ� %d = %3d", gakusekibangou, totalset[k]);
			fprintf(fp, "\n");
		}
		fclose(fp);
	}
	else {
		printf("fopen�����s���܂���");
	}
	return 0;
}