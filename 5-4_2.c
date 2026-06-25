
/*
学籍番号　　221205015
氏名　　　　伊藤　優希
五人分の成績を学籍番号とともに成績順に表示して、txtファイルで出力するプログラム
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

	struct SeisekiData seiseki1,seiseki2,seiseki3,seiseki4,seiseki5;
	seiseki1.kokugo = 90,seiseki1.sugaku = 60,seiseki1.rika = 80,seiseki1.shakai = 60;
	seiseki1.total = seiseki1.kokugo + seiseki1.sugaku + seiseki1.rika + seiseki1.shakai;

	seiseki2.kokugo = 100,seiseki2.sugaku = 25,seiseki2.rika = 80,seiseki2.shakai = 60;
	seiseki2.total = seiseki2.kokugo + seiseki2.sugaku + seiseki2.rika + seiseki2.shakai;

	seiseki3.kokugo = 65,seiseki3.sugaku = 55,seiseki3.rika = 80,seiseki3.shakai = 80;
	seiseki3.total = seiseki3.kokugo + seiseki3.sugaku + seiseki3.rika + seiseki3.shakai;

	seiseki4.kokugo = 45,seiseki4.sugaku = 80,seiseki4.rika = 60,seiseki4.shakai = 100;
	seiseki4.total = seiseki4.kokugo + seiseki4.sugaku + seiseki4.rika + seiseki4.shakai;

	seiseki5.kokugo = 100,seiseki5.sugaku = 100,seiseki5.rika = 100,seiseki5.shakai = 100;
	seiseki5.total = seiseki5.kokugo + seiseki5.sugaku + seiseki5.rika + seiseki5.shakai;

	int AllTotlal = seiseki1.total; seiseki2.total + seiseki3.total + seiseki4.total + seiseki5.total;
	int totalset[5] = { seiseki1.total,seiseki2.total,seiseki3.total,seiseki4.total,seiseki5.total };
	int Numtotalset[5] = { seiseki1.total,seiseki2.total,seiseki3.total,seiseki4.total,seiseki5.total };
	
	qsort(totalset, 5, sizeof(int), compare_int);

	FILE* fp;

	fp = fopen("5-4-result.txt", "w");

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
			fprintf(fp,"�w�Дԍ�%d = %3d", gakusekibangou, totalset[k]);
			fprintf(fp,"\n");
		}
		fclose(fp);
	}
	else {
		printf("fopen�����s���܂���");
	}
	return 0;
}