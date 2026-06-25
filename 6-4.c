/*
2015年と2020年比較してを増加率を計算し、結果を表示するプログラム

作成者　：伊藤優希
学籍番号：２２１２０５０１５
作成日　：2022年12月22日

６－３のポリシーをそのままに、大量のデータ処理をさせてしまう代わりに、エクセルのデータをほぼそのまま
処理できるコードの作成に挑戦した。コードはＳＪＩＳで読み込んだせいで、思わぬハプニングが起こったことから
日本語のデータ処理の難しさを実感した。また二バイトコードを処理できるようになったので自分の力をつけられたため嬉しかった。

*/

#include <stdio.h>
#include <stdlib.h>

struct J_atlas {
	char name[128];
	char percent[128];
};

int desc(const void* a, const void* b) {
	struct J_atlas* A = (struct J_atlas*)a;
	struct J_atlas* B = (struct J_atlas*)b;

	if (atof(B->percent) > atof(A->percent)) return 1;
	if (atof(B->percent) < atof(A->percent)) return -1;
	return 0;
};

int main(void) {

	int reader;
	int count_conma = 0;
	int count_type_N = 0;
	char* char_pointer;
	char str[256] = { 0 };
	int TWO_clock_waiting_str_true = 0;
	int count_trust = 0;
	int check = 0;
	int pref_num = 0;
	double b;

	struct J_atlas  lap[64] = { 0 };

	FILE* fp_r;
	FILE* fp_w;

	fp_r = fopen("2020_henkan.csv", "r");
	fp_w = fopen("output_spoon.txt", "w");

	while ((reader = fgetc(fp_r)) != EOF) {

		TWO_clock_waiting_str_true = TWO_clock_waiting_str_true + 1;

		if (0x80 <= reader && reader <= 0xff && TWO_clock_waiting_str_true != -1) {
			TWO_clock_waiting_str_true = -2;
		}
		if (TWO_clock_waiting_str_true < 0) {
			fprintf(fp_w, "%c",reader);
			continue;//上記のif文では漢字の2バイトコードのどちらかのバイトを英語と判断指せないための制御構造
		}
		if (reader == 0x22) {
			count_conma++;
			continue;//ダブルクォーテーションを飛ばす
		}
		if (count_conma % 2 != 0 && reader != 0x22) {
			fprintf(fp_w,"%c", reader);
			continue;//ダブルクォーテーション内のコンマを消させないための処理
		}
		if (reader == 0x5f || reader == 0x2c) {
			fprintf(fp_w,"\n");//アンダーバーやコンマの時は改行子をつけて次の処理へ
			continue;
		}
		else  {
			fprintf(fp_w,"%c",reader);//上のどれにも引っかからなかったときは普通に処理
		}
	}
	fclose(fp_r);
	fclose(fp_w);

	fp_r = fopen("output_spoon.txt", "r");
	fp_w = fopen("output_spoon_2.txt", "w");

	while ((char_pointer = fgets(str,256,fp_r)) != NULL) {

		count_type_N++;
		if (count_type_N == 1 || count_type_N == 2 || count_type_N == 12) {
			if (count_type_N == 1) {//出力されたファイルの地域データから1,2,12行目のデータ、都道府県番号、都道府県、増減率 をそれぞれ抽出
				check = pref_num - atoi(str);
				if (check == -1) {
					pref_num++;//都道府県番号の前後で差が１の時は、地域ではなく都道府県のデータなのでそこを感知する変数
				}
			}
			if (count_type_N == 12 && check == -1) {
				fprintf(fp_w, "%3.1lf\n", atof(str));//atofによって％の表示を書き込み
			}
			if(count_type_N == 2 && check == -1) {
				fprintf(fp_w, "%s", char_pointer);//都道府県を書き込み
			}
		}
		if (count_type_N == 51) {
			count_type_N = 0;
			count_trust++;//指標は51個あるため、一つの地域に対して51このデータから必要なデータを抜くための処理構造
		}
	}

	fclose(fp_r);
	fclose(fp_w);

	fp_r = fopen("output_spoon_2.txt", "r");
	
	for (int i = 0; i < 47; i++) {
		fgets(lap[i].name, 128, fp_r);
		fgets(lap[i].percent, 128, fp_r);
	}

	qsort(lap, 47, sizeof(struct J_atlas), desc);//qsortはfloatな分6-3より正確な比較関数が求められた

	for (int i = 0; i < 47; i++) {
		for (int k = 0; k < 16; k++) {
			if (lap[i].name[k] == 0x0A) {
				lap[i].name[k] = 0x00;//改行子を終端文字にするための処理
			}
		}
		printf("  %2d: %8s", i + 1, lap[i].name);
		if (atof(lap[i].percent) > 0){//正に変化していた場合、頭に + が付いた状態で表示される
			printf("(+%2.2f%%)\n", b = atof(lap[i].percent));
		}
		if(atof(lap[i].percent) == 0) {//負に変化していた場合、頭に - が付いた状態で表示される
			printf("( %2.2f%%)\n", b = atof(lap[i].percent));
		}
		if(atof(lap[i].percent) < 0) {
			printf("(%2.2f%%)\n", b = atof(lap[i].percent));//コンソール画面に順に表示させ、+ のどちらか - かが分かるように工夫した。
		}
	}
	return 0;
}