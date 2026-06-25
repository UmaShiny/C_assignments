/*
1から52までを任意で折り返しながら表示させるプログラム
作成者		伊藤優希
学籍番号	221205015
作成日		2023年1月13日
*/


#include <stdio.h>

int main(void) {

	int row = 0;//折り返す行の初期化

	printf("表示する列を入力して下さい\n>>>...");
	scanf("%d", &row);//折り返す行の表示

	for (int i = 1; i < 53; i++) {
		if ((i - 1) % row == 0) {
			printf("\n");//改行子の表示
		}
		printf("%2d ", i);//数値の表示
	}

	return 0;
}