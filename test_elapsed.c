#define HOST_TEST
#include "elapsed.c"
#include <assert.h>
#include <stdio.h>
int main(void){
    unsigned char cath[]={63,6,91,79,102,109,125,7,127,111};
    unsigned long t;
    int i,w=LONG_CLOCK?8:5;
    render();
    for(t=0;t<86400;t++){
        int h=t/3600,m=t/60%60,s=t%60;
        int digits[]={h/10,h%10,-1,m/10,m%10,-1,s/10,s%10};
        assert(hh==h && mm==m && ss==s);
        for(i=0;i<1000;i++){
            int k=i%w,d=digits[8-w+k];
            timer0();
            assert(P2==255-(1<<k));
            assert(P0==(d<0 ? (s%2 ? 255:246) : 255-cath[d]));
            assert(TH0==252 && TL0==24);
        }
    }
    assert(!hh && !mm && !ss && !pos);
    printf("PASS %d digits, 86400000 interrupts\n",w);
    return 0;
}
