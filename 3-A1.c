/*
表がその回数以上連続ででる確率とその回数を並列で表示させるプログラム

学籍番号：221205015
氏名　　：伊藤優希
作成日　：2022年10月22日

識別子が多くなってしまったので、組む過程で非常に煩わしいと感じたが、
それでも、第三者が見た時に分かりやすいようなソースコードを目指した。
しかし、今回の課題でc言語のfor文に抵抗がなくなり、親しみが持てて良かったと感じている。
*/


#include <stdio.h>
#include <math.h>

int main(void) {


	char CoinCombination[32] = { -1,0 };	//第一ビットのみ－１として、それ以外は０で初期化。
	int Percentager[16] = { 0 };	//各確率（ｎおける表が連続で出る各確率）に使用、全ての要素に対して０で初期化。
	CoinCombination[31] = 0x00;		//配列の末尾をヌル文字（0x00）で初期化。
	Percentager[15] = 0x00;		//nullで初期化。
	int ChainPercentege = 0;	//確率の加算に使用する識別子、０で初期化。
	int n = 0;	//入力を受けるｎは０で初期化
	double NumberOfTimes = 0;	//生成するビット列の総数を決める識別子は０として初期化。
	int MaxZeroCount = 0;		//表の数を数える識別子は０として初期化。
	int SavingRecentMaxZeroCount = 0;	//表の連続最大数を保存する識別子は０として初期化。
	int i = 0;
	int k = 0;
	double Probability = 0;	//連鎖で表が出る確率を格納する識別子、０で初期化。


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
	for (i = 0; i <= n; i++) {	//二重のfor文では、iが増えていくことで、インデックスがiからｋまでの確率を加算することができる。
		for (k = n; k >= i; k--) {	//また、それを連続表最大数のパターン分行う。（ｎ＝４なら、０，１，２，３，４のパターンについて）
			ChainPercentege = ChainPercentege + Percentager[k];
		}
		Probability = (ChainPercentege / pow(2, n)) * 100;	//確率を計算する。分母は全裏表パターン、分子は加算された確率
		printf("%2d, %.2lf%%\n", i, Probability);
		ChainPercentege = 0;	//初期化しなければ次回パターンの計算の時に分子として引き継がれてしまう。
	}
	return 0;
}

/*
 0, 100.00%
 1, 93.75%
 2, 50.00%
 3, 18.75%
 4, 6.25%
*/