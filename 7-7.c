/*
役を任意回数分繰り返して結果を出力するプログラム
作成者		伊藤優希
学籍番号	221205015
作成日		2023年1月13日

本当は、手が毎回似ないような結果になるようなプログラムを一度作成したが、
あまりにも時間が掛かり過ぎるため、作り直した。
結局、現在時刻からランダムに手を作る方が時間が掛からなかったので良いことを学習した。

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct card
{
	int id;
	int suit_code;
	int rank;
	char symbol[10];
}
CARD;//構造体定義

void shuffle(CARD struct1[], int size) {
	int i, j;
	CARD tmp;

	i = size - 1;

	while (i > 0) {

		srand((unsigned)time(NULL));

		j = rand() % (i + 1);

		tmp = struct1[j];
		struct1[j] = struct1[i];
		struct1[i] = tmp;

		i--;
	}
}//フィッシャー–イェーツのシャッフルアルゴリズムを利用したシャッフル関数を定義

int comp_rank(const void* a, const void* b) {
	struct card* A = (struct card*)a;
	struct card* B = (struct card*)b;
	return A->rank - B->rank;
}//ランクをソートする関数定義

int comp_suit(const* a, const* b) {
	struct card* A = (struct card*)a;
	struct card* B = (struct card*)b;
	return A->suit_code - B->suit_code;
}//スートをソートする関数定義



int main(void) {

	long count;

	//繰り返す回数を入力するフェーズ
	printf("何回繰り返しますか");
	scanf("%ld", &count);
	//入力するフェーズ終了

	int suit_changer = 0;
	int card_num = 0;
	int RDM_cd = 0;

	typedef float count_type;

	count_type NP = 0, OP = 0, TP = 0, TC = 0, FC = 0, FH = 0, FL = 0, ST = 0, STF = 0, RSTF = 0;

	typedef int flag;

	flag a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0;//役決定のフラグ

	CARD acco_array[8] = { 0 };
	CARD card[52] = { 0 };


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
		card[i].id = i;
		card[i].suit_code = suit_changer;
		card[i].rank = card_num;//( 0 ～ 12 ) + 1 が順次格納
		card[i].symbol[0] = suit_changer;
		card[i].symbol[1] = (i % 13) + 1;
	}//５２個のトランプ生成
	
	
	while(count > 0){

		count--;

		shuffle(card, 52);//シャッフルアルゴリズムを利用

		for (int i = 0; i < 5; i++) {

			acco_array[i] = card[i];//qsortに利用するための配列変更

			switch (card[i].rank)
			{
			case 1:
				card[i].symbol[1] = 0x41;//A
				break;

			case 11:
				card[i].symbol[1] = 0x4a;//J
				break;

			case 12:
				card[i].symbol[1] = 0x51;//Q
				break;

			case 13:
				card[i].symbol[1] = 0x4b;//K
				break;


			case 10:
				break;

			default:
				break;
			}
		}

		qsort(acco_array, 5, sizeof(struct card), comp_rank);

		for (int i = 0; i < 5; i++) {

			switch (acco_array[i].rank)
			{
			case 1:
				acco_array[i].symbol[1] = 0x41;//A
				printf("%c%c  ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;

			case 11:
				acco_array[i].symbol[1] = 0x4a;//J
				printf("%c%c  ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;

			case 12:
				acco_array[i].symbol[1] = 0x51;//Q
				printf("%c%c  ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;

			case 13:
				acco_array[i].symbol[1] = 0x4b;//K
				printf("%c%c  ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;


			case 10:
				printf("%c%2d ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;

			default:
				printf("%c%d  ", acco_array[i].symbol[0], acco_array[i].symbol[1]);
				break;
			}
		}
        printf("\n");

		for (int i = 0; i < 5; i++) {
			if (acco_array[i].rank == acco_array[i + 1].rank && i < 4) {
				a++;//ワンペア・ツーペアのフラグ
				//printf("\nワンペアのフラグ_%d", a);

				if (acco_array[i].rank == acco_array[i + 2].rank && i < 3) {
					c = 1;//スリーカード・フルハウスのフラグ
					a--;//ワンペアのフラグ消去
					//printf("\nスリーカード・フルハウスのフラグ");

					if (acco_array[i].rank == acco_array[i + 3].rank && i < 2) {
						b = 1;//フォーカードのフラグ
						//printf("\nフォーカードのフラグ");

						i = i + 3;
						continue;
					}
					else {
						//printf("r");
						i = i + 2;
						continue;
					}
				}
				else {
					i = i + 1;
					continue;
				}
				continue;

			}
			else if (acco_array[0].rank == 1 && acco_array[1].rank == 10 && acco_array[2].rank == 11 && acco_array[3].rank == 12 && acco_array[4].rank == 13) {
				e = 1;//ロイヤルストレートフラッシュのフラグ(1)
				//printf("\nロイヤルストレートフラッシュのフラグ");
			}

			else if ((acco_array[0].rank + 1 == acco_array[1].rank) && (acco_array[0].rank + 2 == acco_array[2].rank) && (acco_array[0].rank + 3 == acco_array[3].rank) && (acco_array[0].rank + 4 == acco_array[4].rank)) {
				f = 1;//ストレートのフラグ
				//printf("\nストレートフラグ");
				i = 5;
			}
		}
		qsort(acco_array, 5, sizeof(struct card), comp_suit);

		if (acco_array[0].suit_code == acco_array[4].suit_code) {
			g = 1;//フラッシュのフラグ（ロイヤルストレートフラッシュのフラグ(2)）
			//printf("\nフラッシュのフラグ");
		}


		//printf("\n");

		if (b == 1) {
			//printf("b = %d\n", b);
		}
		
		//printf("%d  %d\n", c, b);


		if (g == 1) {
			if (e == 1) {
				//printf("ロイヤルストレートフラッシュ\n");
				RSTF++;
			}
			if (f == 1) {
				//printf("ストレートフラッシュ\n");
				STF++;
			}
			if (f != 1) {
				//printf("フラッシュ\n");
				FL++;
			}
		}
		

		else if (c == 1) {
			if (a == 1 && b != 1) {
				//printf("フルハウス\n");
				FH++;
			}
			if (b == 1) {
				//printf("フォーカード\n");
				FC++;
			}
			if (a != 1 && b != 1) {
				//printf("スリーカード\n");
				TC++;
			}
		}
		else if (a == 1) {
			//printf("ワンペア\n");
			OP++;
		}
		else if (a == 2) {
			//printf("ツーペア\n");
			TP++;

		}
		else if (f == 1) {
			//printf("ストレート\n");
			ST++;
		}
		else if (a == b == c == d == e == f == g == 0) {
			//printf("ノーハンド\n");
			NP++;
		}
		a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0;

		suit_changer = 0;
		card_num = 0;
		RDM_cd = 0;

		a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0;//役決定のフラグ


	}

	printf("1:ノーペア：%lf%%\n2:ワンペア：%lf%%\n3:ツーペア：%lf%%\n4:スリーカード：%lf%%\n5:フォーカード：%lf%%\n6:フルハウス：%lf%%\n7:フラッシュ：%lf%%\n8:ストレート：%lf%%\n9:ストレートフラッシュ：%lf%%\n10:ロイヤルストレートフラッシュ：%lf%%\n", NP*100/last_count,OP*100/last_count,TP*100/last_count,TC*100/last_count,FC * 100 / last_count,FH * 100 / last_count,FL * 100 / last_count,ST * 100 / last_count,STF * 100 / last_count,RSTF * 100 / last_count);
	return 0;
}
/*

何回繰り返しますか10000000
1:ノーペア：50.523380%
2:ワンペア：41.978168%
3:ツーペア：4.495350%
4:スリーカード：2.285010%
5:フォーカード：0.011620%
6:フルハウス：0.149740%
7:フラッシュ：0.216950%
8:ストレート：0.296170%
9:ストレートフラッシュ：0.001270%
10:ロイヤルストレートフラッシュ：0.000280%

*/