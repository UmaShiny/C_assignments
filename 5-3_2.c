/*
学籍番号　　221205015
氏名　　　　伊藤　優希
総当たりでシーザー暗号文を解読するプログラム
*/

#include <stdio.h>

void freceaser(FILE *fp, char a, int i) {
	int b = 0;
	int c = 0;
	b = a - i;
	if (b < 0x61) {
	c = 0x7b - (0x61 - b);
		fprintf(fp,"%c", c);
		printf("%c", c);
	}
	else {
		fprintf(fp,"%c", b);
		printf("%c", b);
	}
} 

int main(void) {

	FILE* fp;

	fp = fopen("5-3-result.txt","w");
	if (fp != NULL) {
		char Bsentense[] = "atobkxyoze";
		for (int k = 0; k < 26; k++) {
			printf("���@%2d�ŕ����F", k);
			fprintf(fp,"���@%2d�ŕ����F", k);
			for (int i = 0; i < 10; i++) {
				freceaser(fp,Bsentense[i],k);
			}
			fprintf(fp,"\n");
			printf("\n");
		}
		fclose(fp);
	}
	else {
		printf("�t�@�C���I�[�v���Ɏ��s���܂����B");
	}
	return 0;
}