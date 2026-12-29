#define HOST_TEST
#include "key59.c"
#include <assert.h>
#include <stdio.h>
static void key(int high,int n){
    P1=high?0xff:0xef;
    while(n--) timer1();
}
int main(void){
    unsigned char anode[]={192,249,164,176,153,146,130,248,128,144};
    int i;
    P0=P2=digit[0];
    key(1,10); key(0,2); key(1,4);
    assert(phase==0);
    key(0,200); key(1,2); key(0,1);
    assert(phase==1 && seconds==0);
    key(1,3);
    assert(phase==2 && ticks==0);
    for(i=1;i<=12000;i++){
        int n=(60-(i/100)%60)%60;
        key(i%2,1);
        assert(seconds==n && ticks==i%100);
        assert(P0==255-anode[n/10] && P2==255-anode[n%10]);
        assert(TH1==216 && TL1==240);
    }
    puts("PASS press bounce, hold, release bounce, 12000 ticks");
    return 0;
}
