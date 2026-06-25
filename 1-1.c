#include <stdio.h>

int main(void){
    int i = 0;      //int型iを0として初期化
    char str[16];   //文字列を格納するための配列
    printf("Type your favorite word. >> ");
    scanf("%s",str);
    for(i = 0; i < 15; i++){
        if(str[i] == 0x00){     //終端文字NULLが格納されていた場合、break
            break;
        }
        printf("%d,%c,%x\n",i,str[i],str[i]);       //NULLが出現するまでに処理した文字に対して3要素を表示
    }
    return 0;
}