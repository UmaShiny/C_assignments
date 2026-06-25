/*
数字と文字列、その文字列が格納されているアドレスをコンマ区切りで表示するプログラム

作成者氏名		伊藤優希
学籍番号　		221205015
作成日　		2022年11月24日

メモリを意識してプログラミングを書いたことが無かったので
とても新鮮だった。

*/
#include <stdio.h>

int main(void) {
	int k;
	char* mojiretu = "Meijo";

	for (k = 0; k <= 10; k++) {
		printf("%d,%c,%p\n", k + 1, *(mojiretu + k),mojiretu + k);
		if (*(mojiretu + (k + 1)) == 0x00) {
			break;
		}
	}
	return 0;
}