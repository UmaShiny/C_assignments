/*
通し番号と,連続で表となる確率を表示するプログラム

学籍番号：221205015
氏名　　：伊藤優希
作成日　：2022年10月22日

最初と二つ目の課題で苦労した分、非常に楽に通過できた。
しかし、for文にいまだ慣れないため、本課題を通して早く慣れたいと感じた。
％の表示の方法を\%と勘違いしていたので、こうした勘違いを早くなくしていけるようにしていきたい。
*/


#include <stdio.h>
#include <math.h>

int main(void) {


	char CoinCombination[32] = { -1,0 };	//第一ビットのみ－１として、それ以外は０で初期化。
	int Percentager[2048] = { 0 };
	CoinCombination[31] = 0x00;		//配列の末尾をヌル文字（0x00）で初期化。
	Percentager[2047] = 0x00;
	int n = 0;	//入力を受けるｎは０で初期化
	int NumberOfTimes = 0;	//生成するビット列の総数を決める識別子は０として初期化。
	int MaxZeroCount = 0;		//表の数を数える識別子は０として初期化。
	int SavingRecentMaxZeroCount = 0;	//表の連続最大数を保存する識別子は０として初期化。
	int i = 1;
	double Probability = 0;


	printf("What Time >>...");
	scanf("%d", &n);

	NumberOfTimes = pow(2, n);	//２＾ｎ回数分繰り返すための計算

	for (; NumberOfTimes > 0; NumberOfTimes--) {	//２＾ｎ回分のビット列を表示するためにデクリメントを使用。
		CoinCombination[0] = CoinCombination[0] + 1;	//第一ビットでの１の加算で全ビット列を生成をする。
		for (int m = 0; m < n; m++) {	//第ｍビットが２になったら、第（ｍ＋１）ビットに１が足され、第ｍビットが０に戻る。
			if (CoinCombination[m] == 2) {
				CoinCombination[m + 1] = CoinCombination[m + 1] + 1;
				CoinCombination[m] = 0;
			}
		}	//成形段階終了：ビット列が完成して、表示フェーズへと移行、２＾ｎ回繰り返す。
		for (int k = 0; k < n; k++) {	//第一ビットから順に表示していき、はじめに入力した数値分まで繰り返す。
			if (CoinCombination[k] == 0) {	//ビットが０の時の処理構造を示す。
				MaxZeroCount++;	//０が続く際に、MaxZeroCountはインクリメントで増加。
				if (MaxZeroCount > SavingRecentMaxZeroCount) {	//もし、０を通過した回数が初期化値よりも大きい、前回保存された値よりも大きい、引き続き増加している場合、
					SavingRecentMaxZeroCount = MaxZeroCount;	//SavingRecentMaxZeroCountにMaxZeroCountを代入する
				}	//引き続き増加するか、最後のビットが０であるかのどちらかであるため、ここではMaxZeroCountの初期化は行わない。
			}
			else if (CoinCombination[k] == 1) {	//ビットが１の時の処理構造を示す。
				if (MaxZeroCount > SavingRecentMaxZeroCount) {	//もし、１が出力された時点で０を通過した回数が初期化値あるいは前回保存された値よりも大きい場合、
					SavingRecentMaxZeroCount = MaxZeroCount;	//SavingRecentMaxZeroCountにMaxZeroCountを代入する。
				}MaxZeroCount = 0;	//同else if内において、MaxZeroCountを初期化(=0)することで次回の０列の準備。
			}
		}
		Percentager[SavingRecentMaxZeroCount] = Percentager[SavingRecentMaxZeroCount] + 1;
		SavingRecentMaxZeroCount = 0;	//次回のビット列の処理に備えるための初期化。
		MaxZeroCount = 0;	//仮に最後のビットが０だった場合に限って、ここでMaxZeroCountを初期化することで次のビット列の処理に備える。
	}
	for (i = 0; i <= n; i++) {
		Probability = (Percentager[i] / pow(2,n)) * 100;
		printf("%2d, %.2lf%%\n", i, Probability);
	}
	return 0;
}

/*

 0, 6.25%
 1, 43.75%
 2, 31.25%
 3, 12.50%
 4, 6.25%

*/