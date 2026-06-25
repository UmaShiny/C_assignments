#include <stdio.h>

int main(void){
    int i = 0;      //int型変数iを0として初期化
    int k;          //大文字を表現するためのint型変数k
    char str[16];       //単語を入力するための配列
    printf("Type your favorite word. >> ");
    scanf("%s",str);        //キーボードから配列に単語を入力
    printf("%s -> ",str);       //入力された文字列を表示
    for(i = 0; i < 15; i++){        
        if(str[i] == 0x00){     //もし、終端文字が格納されて入れば break
            break;
        }else{      //もし小文字が格納されていた場合、16進数で減算を行い小文字で表示
            if(0x61 <= str[i] && str[i] <= 0x7a){
                k = str[i] - 0x20;
                printf("%c",k);
            }else{      //大文字の場合や他のif/else if で通過した要素に対してはそのまま表示
                printf("%c",str[i]);
            }
           
        }
    }
    return 0;
}