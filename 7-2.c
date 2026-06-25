/*
先頭をずらして、52で折り返して表示させるプログラム

作成者		伊藤優希
学籍番号	221205015
作成日		2023年1月13日
*/


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {

	int rdm = 0;
	int row = 0;
	int num = 0;

	printf("表示する列を入力して下さい\n>>>...");
	scanf("%d", &row);

	srand((unsigned)time(NULL));//現在時刻を種としてランダムな値を生成
	rdm = rand() % 52;//除算で余りを取得

	printf("\n表示初期値>> (%2d)\n",rdm);

	for (int i = 1; i < 53; i++) {

		num = rdm + i;
		if ((i - 1) % row == 0) {
			printf("\n");//折り返しで表示
		}
		if ( num > 52) {
			printf("%2d ", num - 52);//52をオーバーしたら、52で差を表示
		}
		else {
			printf("%2d ",num);//52までを表示
		}
	}

	return 0;
}