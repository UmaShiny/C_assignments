/*
プログラム名：ｎ個の数字を加算してｓになるような重複のない組み合わせを求めるプログラミング

作成者　：伊藤優希
学籍番号：２２１２０５０１５
作成日　：2022年12月22日

for文を重ねるのはなんだか嫌だったので、どうにかしてfor文を使わないソースになるような
工夫に努めた。また、ｎ個の変数を用意しない代わりに、多くの異なる変数を宣言しているのが
ジレンマになってしまっているのが反省点ではあるが、今回は無事作成できたことに満足している。

*/

#include <stdio.h>

int main(void) {

	int num = 0, repeat_n = 0, s = 0, k = 0, count = 0;
	int base_s = 0, pre_s = 0;
	int goal_s = 0, total = 0, MAXSUM = 0;

	printf("計算する数字の数を入力してください\n>>>");
	scanf("%d", &repeat_n);

	printf("計算結果となる数字を入力してください\n>>>");
	scanf("%d", &goal_s);

	for (int f = repeat_n; 0 < f; f--) {
		MAXSUM = MAXSUM + 10 - f;
	}//先に最大の加算数を計算

	for (int j = repeat_n - 1; 0 < j; j--) {
		base_s = base_s + j;
	}//ｎ個の変数の組み合わせの初期値の和
	pre_s = base_s;

	while (s != MAXSUM) {
		for (num = 0; num <= (10 - repeat_n + count); num++) {
			s = pre_s + num;//はじめの和に対して足していく
			if (s == goal_s) {//合計のsになったらtotalがインクリメントしていく
				total++;
			}
			if (num == (10 - repeat_n + count)) {
				pre_s = base_s + (repeat_n)*(k + 1);//pre_sはｎ個の変数が初期値からそれぞれ１ずつ増えて行くときの処理
				num = -1;
				count++;
				k++;
			}
			if (s == MAXSUM) {
				break;//もし、理論上の最大加算数(n = 3 なら7 8 9 の並びで２４のこと)に到達してしまったら、そこでforを抜ける。すると自動的にwhileも抜けられる。
			}
		}
	}
	printf("%d通り見つかりました\n", total);//加算していったtotalを表示して終了
	return 0;
}