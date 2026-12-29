/* P1.4 active low. Classic 12T, 12 MHz. */
#ifdef HOST_TEST
#define code
#define ISR
static unsigned char P0,P2,P1,TH1,TL1;
#else
#include <reg51.h>
#define ISR interrupt 3
#endif
static unsigned char code digit[]={63,6,91,79,102,109,125,7,127,111};
static unsigned char phase=0, samples=0, seconds=0, ticks=0;
void timer1(void) ISR
{
    TH1=0xd8;
    TL1=0xf0;
    if (phase<2) {
        if (((P1 & 0x10)!=0)==phase) {
            if (++samples==3) {
                samples=0;
                ++phase;
            }
        } else samples=0;
    } else if (++ticks==100) {
        ticks=0;
        seconds=seconds ? seconds-1 : 59;
        P0=digit[seconds/10];
        P2=digit[seconds%10];
    }
}
#ifndef HOST_TEST
void main(void)
{
    P1 |= 0x10;
    P0=P2=digit[0];
    TMOD=(TMOD & 15)|0x10;
    TH1=0xd8;
    TL1=0xf0;
    ET1=1;
    EA=1;
    TR1=1;
    while(1) {}
}
#endif
