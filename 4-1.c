/*
数字と文字列をコンマで区切って表示するプログラム

作成者氏名		伊藤優希
学籍番号　		221205015
作成日　		2022年11月24日

ポインタは何を操作しているのかが分からなくなっていくので
もっと慣れていきたい。

*/

#include <stdio.h>

int main(void) {
	int k;
	char *mojiretu = "Meijo";
	
	for (k = 0;k <= 10; k++) {
		printf("%d,%c\n", k + 1,*(mojiretu + k));
		if (*(mojiretu + (k + 1)) == 0x00) {
			break;
		}
	}
	return 0;
}