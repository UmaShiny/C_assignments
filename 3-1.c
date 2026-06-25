/*
通し番号とパターンを表示するプログラム

学籍番号：221205015
氏名　　：伊藤優希
作成日　：2022年10月22日

はじめは全く方法が思いつかず、論理シフトと二進数の１との加算で対処しようとしたが諦めた。
結局、王道ではあるが見かけ上だけの二進数の加算で同様の結果を得ることにしたが、論理演算子にも慣れ、有効に使ってみたいと感じた。
また、計算結果が見やすくなるように、キャスト演算子を用いた。

*/


#include <stdio.h>
#include <math.h>

int main(void) {
	char CoinCombination[32] = { -1,0 };
	CoinCombination[31] = 0x00;
	int n = 0;
	double NumberOfTimes = 0;
	int i = 1;



	printf("what time >>...");
	scanf("%d", &n);

	NumberOfTimes = pow(2, n);	//２＾ｎ回数分繰り返すための計算

	for (; NumberOfTimes > 0; NumberOfTimes--) {	//２＾ｎ回分のビット列を表示するためにデクリメントを使用。
		printf("%4d, ", i++);	//フィールド指定子によって、ｎ＝１０まで対応した表になる通し番号を作成。
		CoinCombination[0] = CoinCombination[0] + 1;
		for (int m = 0; m < n; m++) {	//第ｍビットが２になったら、第（ｍ＋１）ビットに１が足され、第ｍビットが０に戻る。
			if (CoinCombination[m] == 2) {
				CoinCombination[m + 1] = CoinCombination[m + 1] + 1;
				CoinCombination[m] = 0;
			}
		}
		for (int k = 0; k < n; k++) {	//第一ビットから順に表示していき、はじめに入力した数値分まで繰り返す。
			if (CoinCombination[k] == 0) {
				printf("表");
			}
			else if (CoinCombination[k] == 1) {
				printf("裏");
			}
		}
		printf("\n");
	}
	return 0;
}
/*

   1, 表表表表
   2, 裏表表表
   3, 表裏表表
   4, 裏裏表表
   5, 表表裏表
   6, 裏表裏表
   7, 表裏裏表
   8, 裏裏裏表
   9, 表表表裏
  10, 裏表表裏
  11, 表裏表裏
  12, 裏裏表裏
  13, 表表裏裏
  14, 裏表裏裏
  15, 表裏裏裏
  16, 裏裏裏裏

*/