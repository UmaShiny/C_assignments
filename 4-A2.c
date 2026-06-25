/*
入力された数字を１以上16以下のn進数に変換するプログラム

作成者氏名		伊藤優希
学籍番号　		221205015
作成日　		2022年11月24日

拡張性があるといいなと思い、main関数は一つも変えずにnsinsu関数のみに変更を加えた。
そして、問題なく動いたためうまく拡張性のあるプログラムが書けたのではないかと感じた。
switch文は初めて使用したが、整数で条件分岐させるときに可読性が高く記述も楽なので、
これからも使用できそうな局面に遭遇した際には使用してみたいと思う。

*/

#include <stdio.h>
#include <math.h>//pow(a,b)を使用するための読み込み

int shou(int sisu, int bosu) {
	int c;
	c = sisu / bosu;
	return c;//cは商で、戻り値に指定
}

int amari(int sisu, int bosu) {
	int c;
	c = sisu % bosu;
	return c;//cは余りで、戻り値に設定
}

int sinsu(int henkan, int n) {
	int c = 0;
	for (int i = 0;; i++) {//iが以下のif文の条件式を満たすまでインクリメント
		if (henkan < pow(n, i + 1)) {// 条件式 ( henkan < n^i+1 ) が満たす i が得られる
			for (; i >= 0; i--) {//ここから i は 0 になるまでデクリメント
				if (shou(henkan, pow(n, i)) > 9) {//shou関数が10以上の整数を返した場合の条件分岐
					switch (shou(henkan, pow(n, i))){//文字を表示するためのswitch文
						case 10://shouが10を返した場合
							printf("A");//Aを表示
							break;//break文によって連続的なエラー表示を防止(以下同様の操作)
						case 11:
							printf("B");
							break;
						case 12:
							printf("C");
							break;
						case 13:
							printf("D");
							break;
						case 14:
							printf("E");
							break;
						default:
							printf("F");
							break;
					}
				}
				else {
					printf("%d", shou(henkan, pow(n, i)));//商は、n^i+1 の桁の数字なので順次表示
					henkan = amari(henkan, pow(n, i));//余りは n^i+1 桁より下の桁で表すので、新たに henkan として格納
				}
			}
			break;
		}
	}
}

int main(void) {
	int henkan = 0;
	int nsinsu = 0;
	printf("変換したい数字を入力してください >>>");
	scanf("%d", &henkan);//変換したい数字を尋ねる
	for (int i = 1; i > 0;) {// i が負の数になるまで続ける for文 を設ける
		printf("\n何進数に変換したいか入力してください>>>");
		scanf("%d", &nsinsu);//何進数にしたいか尋ねる
		if (nsinsu > 16 || nsinsu < 1) {//仮に条件を満たさない nsinsu を受け付けた場合、もう一度尋ねる
			printf("10以下の数字、あるいは1以下の数字の入力は受け付けません。");
		}
		else {
			i = -1;//条件を満たす nsinsu を受け付けた場合、i を負の数である -1 に設定することで for loop を抜ける。
		}
	}
	sinsu(henkan, nsinsu);// sinsu関数を使用して、表示
	return 0;
}