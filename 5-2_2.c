/*
学籍番号　221205015
氏名　　　伊藤　優希
課題名　　シーザー暗号文を作成するプログラム

*/

#include <stdio.h>

void fceaser(FILE *fp, char moji, int suji) {
	int b,c,d,e = 0;

	c = moji + suji;

	if (0x60 < c && c <= 0x7a) {
		fprintf(fp,"%c", c);
		printf("%c", c);
	}
	else if (0x7a < c) {
		d = suji - (0x1a - (moji - 0x60));
		b = d % 26;
		if (b == 0) {
			b = 0x1a;
		}
		e = b + 0x60;
		fprintf(fp,"%c", e);
		printf("%c", e);
	}
	else {
		printf(" ");
	}
}

int main(void) {

	char CeaserSentense[32] = {0};
	int Shifter = 0;
	printf("�V�[�U�[�Í������镶�͂���͂��Ă�������\n");
	scanf("%s", &CeaserSentense);
	printf("�V�t�g���鐔�l����͂��Ă�������\n");
	scanf("%d", &Shifter);

	FILE* fp;
	fp = fopen("5-2-result.txt", "w");

	if (fp != NULL) {
		for (int i = 0; i <= 9; i++) {
			fceaser(fp,CeaserSentense[i], Shifter);
		}
		fclose(fp);
		printf("\n�ϊ����������܂���");
	}
	else {
		printf("�t�@�C���I�[�v���Ɏ��s���܂���");
	}
	return 0;
}
