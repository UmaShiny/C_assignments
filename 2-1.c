#include <stdio.h>

int main(void)
{
	int value;

	printf("数字を入力してください...>>");
	scanf("%d", &value);

	if ((value - 1) % 10 == 0) {
		printf("%dst", value);
	}
	else if ((value - 2) % 10 == 0) {
		printf("%dnd", value);
	}
	else if ((value - 3) % 10 == 0) {
		printf("%drd", value);
	}
	else {
		printf("%dth",value);
	}return 0;
}