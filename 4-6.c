/*
任意の入力から割り算をして、商と余りを計算するプログラム

作成者氏名		伊藤優希
学籍番号　		221205015
作成日　		2022年11月24日

pythonとちがって、Cのユーザー定義関数は苦手なのですが
頑張って整理したり、ユーザー定義関数に関する情報を調べて作成することができた。
拡張性が確保されるようなコードが書けるようになりたい。

*/
#include <stdio.h>

int Quotient(int a, int b) {
	int c;
	c = a / b;
	return c;
}
int Remainder(int a, int b) {
	int c;
	c = a % b;
	return c;
}

int main(void) {
	int k;
	int j;
	int Dividend;
	int Divisor;
	printf("被除数を入力>>");
	scanf("%d",&Dividend);
	printf("\n除数を入力>>");
	scanf("%d", &Divisor);
	k = Quotient(Dividend, Divisor);
	j = Remainder(Dividend, Divisor);
	printf("\n%d / %d = %d 余り %d", Dividend, Divisor, k, j);
	return 0;
}