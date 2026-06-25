#include <stdio.h>
#include <stdbool.h>

int main(void) {
	char UserInput[8] = "00000000";	//ユーザが入力して、保存する用のデータ
	char CheckKey[8] = "00000000";	//ユーザが利用時に実際に入力する用のデータ

	int count = 3;	//ユーザが入力できる回数をカウントする用の識別子

	printf("四桁の暗証番号を決めてください\n...>>");
	while (true) {
		scanf("%s", UserInput);	//ユーザからの入力待ち
		if (UserInput[4] != 0x00) {
			printf("あなたの入力した数字は不適切でした。もう一度設定しなおしてください。\n...>>");
			continue;	//文字数が小さすぎた場合にやり直すフェーズ
		}
		else {
			printf("適切な入力を受け付けました。\n");
			break;	//適切な入力を受け付けた場合には現ループを抜け出して入力したパスワードの表示へ続く
		}
	}
	printf("あなたの暗証番号は\n<<%c%c%c%c>>\nです。", UserInput[0], UserInput[1], UserInput[2], UserInput[3]);

	while (count >= 0) {	//countが－1で実行停止
		count--;	//デクリメント演算子で、事前に用意してあるcount変数からループごとに1減らす
		printf("\nご自身で設定されている暗証番号の入力お願いいたします\n...>>");
		scanf("%s", CheckKey);	//ユーザからの利用時の入力待ち
		if (CheckKey[4] != 0x00) {
			printf("\n暗証番号が正しく入力されませんでした。\n...>>");
			continue;	//countが1だけ減少してやり直し
		}
		else if (
			UserInput[0] == CheckKey[0] &&
			UserInput[1] == CheckKey[1] &&
			UserInput[2] == CheckKey[2] &&
			UserInput[3] == CheckKey[3]) {	//全て一致した際にはbreakでループ終了
			printf("\n正しい暗証番号が入力されました。");
			break;
		}
		else {
			printf("\n暗証番号が正しく入力されませんでした。");
			printf("あと%d回で入力を強制的に終了します。", count);
		}
	}return 0;
}