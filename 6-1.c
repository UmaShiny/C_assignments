/*
学籍番号	221205015
氏名		伊藤 優希
作成日		2022年12月9日

srand()とrand()を用いて任意の種で任意長の疑似乱数列を作成したあと、その最大値・最小値・RAND_MAXを表示するプログラム

*/


#include <stdio.h>
#include <stdlib.h>

int main(void) {

	int RDM_num = 0;//ランダムな数値が格納される変数

	int seed = 0;//種を格納する変数
	int repetition;//繰り返す数を格納する変数
	int comp[4] = { 0 };//最大数・最小数を格納するためのメモリ

	printf("Please type seed for generating random integer.\n ...");
	scanf("%d", &seed);//種の入力待ち
	printf("Please type times for repetition.\n ...");
	scanf("%d", &repetition);//繰り返し解す入力待ち

	srand(seed);

	for (int k = 0; k < repetition; k++) {
		RDM_num = rand();
		if (k == 0) {
			comp[1] = RDM_num;//一番はじめの値を最小数としてはじめに定義・格納
		}

		if (RDM_num > comp[0]) {
			comp[0] = RDM_num;//今ある数値より大きかったら上書き
		}
		else if (RDM_num < comp[1]) {
			comp[1] = RDM_num;//今ある数値より小さかったら上書き
		}
	}

	printf("\n    MIN|     MAX|   RAND_MAX\n");
	printf("%7d| %7d| %10d", comp[1], comp[0], RAND_MAX);//最小数、最大数、RAND_MAXの順に表示

	return 0;
}

/*
Please type seed for generating random integer.
 ...4
Please type times for repetition.
 ...1000000

	MIN|     MAX|   RAND_MAX
	  0|   32767|      32767
*/