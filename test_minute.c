#define HOST_TEST
#include "minute.c"
#include <stdio.h>
#include <assert.h>
int main(void)
{
    unsigned long i;
    unsigned char cathode[]={63,6,91,79,102,109,125,7,127,111};
    show();
    for(i=0;i<=2400;i++){
        unsigned int n=59-(i/20)%60;
        assert(value==n && ticks==i%20);
        assert(P0==255-cathode[n/10]);
        assert(P2==255-cathode[n%10]);
        if(i==2400) break;
        timer0();
        assert(TH0==60 && TL0==176);
    }
    puts("PASS 2400 interrupts, two cycles");
    return 0;
}
