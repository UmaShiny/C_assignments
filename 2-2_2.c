#include <stdio.h>

int main(void) {
	int Character = 0;//整数型変数Characterを０として初期化

	printf("キーボードから一文字入力してください...>>");//ユーザーの入力を待つ
	scanf("%c", &Character);//入力された情報を文字列として受け取る

	if (0x30 <= Character && Character <= 0x39) {
		printf("半角英数字が入力されました。入力された文字は数字です。");//１６進数で、数字かどうか判断し、該当すれば対応した文章を表示
	}
	else if (0x41 <= Character && Character <= 0x5a) {
		printf("半角英数字が入力されました。入力された文字は英大文字です。");//１６進数で、英大文字かどうか判断し、該当すれば対応した文章を表示
	}
	else if (0x61 <= Character && Character <= 0x7a){
		printf("半角英数字が入力されました。入力された文字は英小文字です。");//１６進数で、英子文字かどうか判断し、該当すれば対応した文書を表示
	}
	else {
	printf("半角英数字以外が入力されました。");//１６進数で、例外と判断された場合、対応した文章を表示
	}
	return 0;
}