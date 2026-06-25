#include <stdio.h>

int main(void){

    char str[256];      //英語の文章を格納する配列
    char ing[256];      // ^ を順次格納するための配列

    ing[0] = 0x20;      //ing[0]は空白として初期化し、文頭を対象から除外
    int i = 0;          //int型のiを0として初期化
    printf("type english sentence. >>");
    gets(str);          //文章をキーボードから入力
    for(i = 1; i < 256; i++){       //str[i]の内容に対する制御構造
        if(0x41 <= str[i] && str[i] <= 0x5a){
            ing[i] = 0x5e;      // ^ は16進数で 0x5e
        }else{
            if(str[i] == 0x00){     //0x00はNULL、同時にing[i]にも終端文字NULLを格納
                ing[i] = 0x00;
                break;
            }else{
                ing[i] = 0x20;
                continue;       //終端文字でもなく、大文字でもなかった場合、continue する。
            }
        }
    }
    printf("%s\n%s",str,ing);       //2行に分けて画面に表示
    return 0;
}