/*
役を判定するプログラム

作成者		伊藤優希
学籍番号	221205015
作成日		2023年1月13日

役を判定するのに、メモを使いながら変数の動きを観察するのが大変だった。
しかし、うまく役の判定が確認されたときには報われた気持ちになった。
変数名にはどのような名前が良かったのかがいまいちよくわからなかった。
flag型の変数として用意したが、適切だったのかがよくわからなかった。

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

void shuffle(CARD array[], int size) {
	int i, j;
	CARD tmp;

	i = size - 1;

	while (i > 0) {

		srand((unsigned)time(NULL));

		j = rand() % (i + 1);

		tmp = array[j];
		array[j] = array[i];
		array[i] = tmp;

		i--;
	}
}//フィッシャー–イェーツのシャッフルアルゴリズムを利用したシャッフル関数を定義

int comp_rank(const void *a,const void *b) {
	struct card *A = (struct card*)a;
	struct card *B = (struct card*)b;
	return A->rank - B->rank;
}//ランクをソートする関数定義

int comp_suit(const* a, const* b) {
	struct card* A = (struct card*)a;
	struct card* B = (struct card*)b;
	return A->suit_code - B->suit_code;
}//スートをソートする関数定義

int main(void) {

	int suit_changer = 0;
	int card_num = 0;
	int RDM_cd = 0;

	int rank_pair_count = 0;
	int rank_type_count = 0;
	int rank_three_count = 0;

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

	qsort(acco_array,5,sizeof(struct card), comp_rank);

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

	for (int i = 0; i < 5; i++) {
		if (acco_array[i].rank == acco_array[i + 1].rank && i < 4) {
			a++;//ワンペア・ツーペアのフラグ
			printf("\nワンペアのフラグ_%d", a);

			if (acco_array[i].rank == acco_array[i + 2].rank && i < 3) {
				c = 1;//スリーカード・フルハウスのフラグ
				a--;//ワンペアのフラグ消去
				printf("\nスリーカード・フルハウスのフラグ");

				if (acco_array[i].rank == acco_array[i + 3].rank && i < 2) {
					b = 1;//フォーカードのフラグ
					c = 0;
					a = 0;
					printf("\nフォーカードのフラグ");

					i = i + 3;
					continue;
				}
				else {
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
			printf("\nロイヤルストレートフラッシュのフラグ");
		}

		else if ((acco_array[0].rank + 1 == acco_array[1].rank) && (acco_array[0].rank + 2 == acco_array[2].rank) && (acco_array[0].rank + 3 == acco_array[3].rank) && (acco_array[0].rank + 4 == acco_array[4].rank)){
			f = 1;//ストレートのフラグ
			printf("\nストレートフラグ");
			i = 5;
		}
	}
	qsort(acco_array, 5, sizeof(struct card), comp_suit);

	if (acco_array[0].suit_code == acco_array[4].suit_code) {
		g = 1;//フラッシュのフラグ（ロイヤルストレートフラッシュのフラグ(2)）
		printf("\nフラッシュのフラグ");	
	}
	

	printf("\n");

	if (g == 1) {
		if (e == 1) {
			printf("ロイヤルストレートフラッシュ");
		}
		if (f == 1) {
			printf("ストレートフラッシュ");
		}
		else {
			printf("フラッシュ");
		}
	}
	else if (c == 1) {
		if (a == 1) {
			printf("フルハウス");
		}
		if (b == 1) {
			printf("フォーカード");
		}
		if (a != 1) {
			printf("スリーカード");
		}
	}
	else if (d == 1) {
		printf("ツーペア");
	}
	else if (a == 1) {
		printf("ワンペア");
	}
	else if (a == 2) {
		printf("ツーペア");
	}
	else if (f == 1) {
		printf("ストレート");
	}
	else if (a == b == c == d == e == f == g == 0) {
		printf("ノーハンド");
	}

	return 0;
}