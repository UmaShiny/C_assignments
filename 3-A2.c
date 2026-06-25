/*
各ｎに対して、連続で表が出る確率が20％を越える回数を表示させるプログラム

学籍番号：221205015
氏名　　：伊藤優希
作成日　：2022年10月22日

最後の、最大のｍを表示させるプログラムを組む際に、なぜかｍの値が少しずつずれていて
原因の発覚までに時間を要してしまった。また、前回から引き続く形で書いている関係で
結局ソースコードが長くなってしまったため、是非次回の課題では分かりやすく短いコードを書けるようになりたいと強く感じた。
*/


#include <stdio.h>
#include <math.h>

int main(void) {


	char CoinCombination[32] = { -1,0 };	//第一ビットのみ－１として、それ以外は０で初期化。
	int Percentager[16] = { 0 };	//各確率（ｎおける表が連続で出る各確率）に使用、全ての要素に対して０で初期化。
	CoinCombination[31] = 0x00;		//配列の末尾をヌル文字（0x00）で初期化。
	Percentager[15] = 0x00;		//nullで初期化。
	int ChargePercentager[16] = { 0 };	//確率を格納し、２０％以上で最大のｍを見つける際に使用する配列、０で初期化。
	int ChainPercentege = 0;	//確率の加算に使用する識別子、０で初期化。
	int n = 0;	//入力を受けるｎは０で初期化
	double NumberOfTimes = 0;	//生成するビット列の総数を決める識別子は０として初期化。
	int MaxZeroCount = 0;		//表の数を数える識別子は０として初期化。
	int SavingRecentMaxZeroCount = 0;	//表の連続最大数を保存する識別子は０として初期化。（m）
	int i = 0;
	int k = 0;
	double Probability = 0;	//連鎖で表が出る確率を格納する識別子、０で初期化。

	for (n = 3; 3 <= n && n <= 10; n++) {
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
			for (k = n; k >= i; k--) {
				ChainPercentege = ChainPercentege + Percentager[k];	//順次加算
			}
			Probability = (ChainPercentege / pow(2, n)) * 100;	//連鎖確率の計算
			ChargePercentager[i] = Probability;	//ChargePercentagerに確率を格納することで、後に総当たりで最大のｍを探す際に使用する。
			ChainPercentege = 0;	//次回に備えて初期化。
			Percentager[i] = 0;		//次回に備えて初期化。
		}
		for (i = 0; i <= n; i++) {	//総当たりで２０％以下の最大ｍを探す制御構造。
			if (ChargePercentager[i] - 20 < 0) {	//初めて２０との差で負の数になった時、そのインデックスより１小さいインデックスをｍとして取り出す。
				printf("%2d, %d\n", n, i - 1);
				break;	//あるｎについてifブロック内で目的が達成するので、ここでbreakし、次回のｎへと移行。
			}
		}
	}
	return 0;
}

/*
 3, 2
 4, 2
 5, 3
 6, 3
 7, 3
 8, 3
 9, 4
10, 4
*/