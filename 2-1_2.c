#include <stdio.h>

int main(void)
{
	int value;

	printf("数字を入力してください...>>");	//ユーザの入力待ち
	scanf("%d", &value);	//入力された値をvalueに格納してif文制御構造へ

	if ((value - 11) % 100 == 0 || (value - 12 % 100) == 0 || (value - 13 % 100) == 0) {
		printf("%dth", value);	//もし、11,12,13を引いた値が100で割り切れる時、thを付ける
	}
	else if ((value - 1) % 10 == 0) {
		printf("%dst", value);	//もし、1を引いた値が10で割り切れる時、stを付ける
	}
	else if ((value - 2) % 10 == 0) {
		printf("%dnd", value);	//もし、2を引いた値が10で割り切れる時、ndを付ける
	}
	else if ((value - 3) % 10 == 0) {
		printf("%drd", value);	//もし、3を引いた値が10で割り切れる時、rdを付ける
	}
	else {
		printf("% dth", value);	//上記の制御構造で該当しなかった値に関して、thを付ける
	}
	return 0;
}