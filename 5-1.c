/*
Hello.html を出力するプログラム
作成者		伊藤優希
学籍番号	221205015
作成日		2022年11月25日

ファイルの読み込みと書き込みが真逆になって
したいこととしていることがちぐはぐしてしまいました。
コーディングするときに、注意深くリーディングすることが必要だと思いました。

*/
#include<stdio.h>

int main(void) {
	FILE* fp;

	fp = fopen("Hello.html", "w");
	if (fp != NULL) {
		printf("成功しました");
		fprintf(fp, "<HTML>Hello! World!</HTML>");
		fclose(fp);
	}
	else {
		printf("ファイルオープンに失敗しました");
	}
	return 0;

}