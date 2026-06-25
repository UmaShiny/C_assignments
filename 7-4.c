  /*
トランプカードをシンボル形式で表示するプログラム

氏名　　　伊藤優希
学籍番号　221205015
作成日　　2023年1月10日

メンバには、構造体の情報をひとまとまりにする箱の中身というように感じていたが、
今回の課題で、経験とともにそれを強く実感した。
ゲームなどでも、体力や魔力などといったキャラクター構造体とかで活かせそうだと感じた。

*/

#include <stdio.h>

int main(void) {

	int suit_changer = 0;//スートが数字(スートが数字で格納されること)で区別される
	int card_num = 0;//カード番号がそのまま格納される

	typedef struct card //card構造体の定義
	{
		int id;
		int suit_code;
		int rank;
		char symbol[10];
	}//各メンバの定義
	CARD;//CARDとしてリネーム、再定義

	CARD card[52] = { 0 };//構造体配列を初期化

	//iとkを0として、for文は開始される
	for (int i = 0, k = 0; i < 52; i++) {

		//順次カード番号を更新
		card_num = (i % 13) + 1;

		//i(シンボルを表示した回数)が13の倍数ならkに1を加算する
		if (i % 13 == 0) {
			k++;//加算処理
			switch (k)//kの値によって処理が異なる
			{
			case 1:
				suit_changer = 0x53;//S:ASCII
				break;

			case 2:
				suit_changer = 0x48;//H:ASCII
				printf("\n");
				break;

			case 3:
				suit_changer = 0x44;//D:ASCII
				printf("\n");
				break;

			case 4:
				suit_changer = 0x43;//C:ASCII
				printf("\n");
				break;

			default:
				printf("defaultしました");
				break;
			}//default以外では、スートの切り替わりとは行が末端から頭に戻ることを意味しているため、改行子を出力する
		}

		//流れてきたあるiに対して、構造体配列の各メンバへ次のように定義する
		card[i].id = i;
		card[i].suit_code = suit_changer;
		card[i].rank = card_num;//(0～12)+1が順次格納
		card[i].symbol[0] = suit_changer;
		card[i].symbol[1] = (i % 13) + 1;

		//出力フェーズ
		switch (card_num) 
		{
		case 1:
			card[i].symbol[1] = 0x41;//A:ASCII
			printf("%c%c ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 11:
			card[i].symbol[1] = 0x4a;//J:ASCII
			printf("%c%c ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 12:
			card[i].symbol[1] = 0x51;//Q:ASCII
			printf("%c%c ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 13:
			card[i].symbol[1] = 0x4b;//K:ASCII
			printf("%c%c ", card[i].symbol[0], card[i].symbol[1]);
			break;

		default:
			printf("%c%d ", card[i].symbol[0], card[i].symbol[1]);
			//数字が文字表示しなくていいデータはdefaultで処理

		}
	}
	return 0;
}