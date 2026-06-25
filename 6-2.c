/*
学籍番号	221205015
氏名		伊藤 優希
作成日		2022年12月9日

srand()とrand()を用いて任意の種で任意長の疑似乱数列を作成したあと、その最大値・最小値・RAND_MAX・実行時間を表示するプログラム

*/


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {

	int RDM_num = 0;

	int seed = 0;
	int repetition;
	int comp[4] = { 0 };

	clock_t start_clock, end_clock; //計測はじめを示す変数と計測終わりを示す変数を宣言


	printf("Please type seed for generating random integer.\n ...");
	scanf("%d", &seed);
	printf("Please type times for repetition.\n ...");
	scanf("%d", &repetition);

	srand(seed);

	start_clock = clock();//計測はじめ
	;
	for (int k = 0; k < repetition; k++) {
		RDM_num = rand();
		if (k == 0) {
			comp[1] = RDM_num;
		}
		if (RDM_num > comp[0]) {
			comp[0] = RDM_num;
		}
		else if (RDM_num < comp[1]) {
			comp[1] = RDM_num;
		}
	}
	end_clock = clock();//計測終わり

	printf("\n    MIN|     MAX|   RAND_MAX\n");
	printf("%7d| %7d| %10d\n\n", comp[1], comp[0], RAND_MAX);
	printf("実行時間＝%f(sec)", (double)(end_clock - start_clock) / CLOCKS_PER_SEC);//floatに、（計測終わりー計測はじめ）の時間差から定数のCLOCKS_PER_SECで割ることで処理時間を表示

	return 0;
}

/*
Please type seed for generating random integer.
 ...4
Please type times for repetition.
 ...1000000

	MIN|     MAX|   RAND_MAX
	  0|   32767|      32767

実行時間＝0.041000(sec)
*/