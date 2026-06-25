/*
7－4で得られたシンボルをランダムに表示するプログラム

氏名　　　伊藤優希
学籍番号　221205015
作成日　　2023年1月10日

シンボルを表示させるのに、switch文を用いた。
その理由は、分岐原因の変数が整数で、有限個だったからである。
この場合、if文よりもswitch文の方が適切かと考えた。
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//card構造体を定義
typedef struct card
{
	int id;
	int suit_code;
	int rank;
	char symbol[10];
}//各メンバを定義
CARD;//CARDとしてリネーム、再定義

void shuffle(CARD array[], int size) {//フィッシャー–イェーツのシャッフルを利用
	int i, j;
	CARD tmp;

	i = size - 1;

	while (i > 0) {

		srand((unsigned)time(NULL));//時間によるシード変更(1秒間隔)がwhile内で実行

		//入れ替え先の配列番号を確定
		j = rand() % (i + 1);

		//入れ替え開始
		tmp = array[j];
		array[j] = array[i];
		array[i] = tmp;
		//入れ替え終了

		i--;
		//iはデクリメントして0未満になるまで実行
	}
}

int main(void) {

	int suit_changer = 0;//スートを格納
	int card_num = 0;//数字を格納


	CARD card[52] = { 0 };//構造体配列を初期化

	for (int i = 0, k = 0; i < 52; i++) {
		card_num = (i % 13) + 1;
		if (i % 13 == 0) {
			k++;
			switch (k)
			{
			case 1:
				suit_changer = 0x53;//S:ASCII
				break;
			case 2:
				suit_changer = 0x48;//H:ASCII
				break;
			case 3:
				suit_changer = 0x44;//D:ASCII
				break;
			case 4:
				suit_changer = 0x43;//C:ASCII
				break;
			default:
				printf("defaultしました");
				break;
			}
		}
		//スートの数字化処理
		card[i].id = i;
		card[i].suit_code = suit_changer;
		card[i].rank = card_num;//( 0 ～ 12 ) + 1 が順次格納
		card[i].symbol[0] = suit_changer;
		card[i].symbol[1] = (i % 13) + 1;
	}

	shuffle(card, 52);//整理された構造体配列がシャッフルされて、ランダムな表示準備が完了

	for (int i = 0; i < 52; i++) {
		if (i % 13 == 0) {
			printf("\n");
			//13列まで表示が終われば改行子を出力
		}
		switch (card[i].rank)
		{
		case 1:
			card[i].symbol[1] = 0x41;//A
			printf("%c%c  ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 11:
			card[i].symbol[1] = 0x4a;//J
			printf("%c%c  ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 12:
			card[i].symbol[1] = 0x51;//Q
			printf("%c%c  ", card[i].symbol[0], card[i].symbol[1]);
			break;

		case 13:
			card[i].symbol[1] = 0x4b;//K
			printf("%c%c  ", card[i].symbol[0], card[i].symbol[1]);
			break;


		case 10:
			printf("%c%2d ", card[i].symbol[0], card[i].symbol[1]);
			break;

		default:
			printf("%c%d  ", card[i].symbol[0], card[i].symbol[1]);
			break;
		}//通常の処理(7-4と同じ)で出力処理
	}
	return 0;
}