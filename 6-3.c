/*
エクセルの内容から情報を拾って出力するプログラム

作成者　：伊藤優希
学籍番号：２２１２０５０１５
作成日　：2022年12月22日

どうしても「テキストファイルに置き換えたり必要のない、ユーザー側の操作が最小になる」コードが書きたくて
遠回りをしたコードとなった。結果、ファイルに出力する過程で何万バイトの読み込みが必要になってしまうようなコードに
なってしまったのが反省点である。qsort関数になれるために、ネットの情報も参考にしながら比較関数を作成した。
結果敵に大きな収穫になって、Cに対する理解が深まったため、嬉しく感じている。

*/

#include <stdio.h>
#include <stdlib.h>


struct Atlas_Data {
	char Prefecture[256];
	char Population[256];
};

int desc(const void* a, const void* b) {
	struct Atlas_Data* A = (struct Atlas_Data*)a;
	struct Atlas_Data* B = (struct Atlas_Data*)b;
	return atoi(B->Population) - atoi(A->Population);//構造体配列内の要素でその要素を含むリストを入れ替えするための比較関数
}

int main(void) {

	FILE* fpa;
	FILE* fpb;

	long int cod = 0;
	int count = 0;
	int TWO_clock_waiting_str_true = 0;

	char str[256] = { 0 };
	int a_count = 0; //a は情報収集のフラグであるので、それを感知・カウントするプログラム
	int i = 0;

	int b;
	
	struct Atlas_Data J_atlas[64] = { 0 };

	fpa = fopen("henkan.csv", "r");//xslファイルをcsvファイルに変換、中身への書き換えなし
	fpb = fopen("output_spoon.txt", "w");//a,prefecutre,population で出力する

	while ((cod = fgetc(fpa)) != EOF) {

		TWO_clock_waiting_str_true++;

		if (0x80 <= cod && cod <= 0xff) {
			TWO_clock_waiting_str_true = -2;
		}
		if (cod == 0x61 && TWO_clock_waiting_str_true > -1) {
			a_count = 1; //aを探知して、そこが起点となっ都道府県名と人口を得る
		}
		if (cod == 0x22) {
			count++;
		}
		if (cod == 0x2c && count % 2 == 0) {
			fprintf(fpb, "");
			if (a_count > 0) {
				a_count = a_count + 1;
				if (a_count == 4) {//もし。a_count が増加するタイミングで、a_count が 4 に更新された場合
					fprintf(fpb, "\n");//コンマ区切りで人口が続く
				}
			}
			if (a_count > 4) {
				a_count = 0;// a_count が 5 に更新された場合、０に戻す
				fprintf(fpb, "\n");//改行して、次の都道府県の a 探知に移行する
			}
		}
		if (a_count == 3) {
			if (cod != 0x22 && cod != 0x2c) {
				fprintf(fpb, "%c", cod);//a_countが３のとき、都道府県の入力
			}
		}
		if(a_count == 4) {
			if (cod != 0x22 && cod != 0x2c) {
				fprintf(fpb, "%c", cod);//a_countが４のとき、人口に入力
			}
		}
	}
	fclose(fpa);
	fclose(fpb);

	fpa = fopen("output_spoon.txt", "r");
	
	for (i; i < 48;i++) {
		fgets(J_atlas[i].Prefecture,128,fpa);//構造体配列に順々に格納
		fgets(J_atlas[i].Population, 128, fpa);//構造体配列に順々に格納
	}

	qsort(J_atlas,48,sizeof(struct Atlas_Data), desc);//qsort関数で処理して構造体を並び替え

	for (i = 1; i < 48; i++) {
		for (int k = 0; k < 16; k++) {
			if (J_atlas[i].Prefecture[k] == 0x0A) {
				J_atlas[i].Prefecture[k] = 0x00;//上記の処理は都道府県の末尾に隠れている改行子を終端文字に変える処理

			}
		}

		printf("  %2d: %8s",i,J_atlas[i].Prefecture);//表示
		printf("(%d)\n",b = atoi(J_atlas[i].Population));//atoiして数値として表示
	}

	return 0;
}