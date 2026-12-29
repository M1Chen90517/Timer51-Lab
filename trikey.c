#ifdef HOST_TEST
#define ISR
#define code
static unsigned char P0,P1,P2,TH1,TL1;
#else
#include <reg51.h>
#define ISR interrupt 3
#endif
static unsigned char code seg[]={63,6,91,79,102,109,125,7,127,111};
static unsigned char mode=0,sec=0,ticks=0,pressed=0,streak=0;
void timer1(void) ISR
{
    unsigned char down;
    TH1=0xd8;
    TL1=0xf0;
    down=(P1&16)==0;
    if(down==pressed) streak=0;
    else if(++streak==3){
        streak=0;
        pressed=down;
        if(!pressed){
            if(++mode==3) mode=0;
            P0=mode?seg[sec/10]:0x7f;
            P2=mode?seg[sec%10]:0x7f;
            return;
        }
    }
    if(mode==1 && ++ticks==100){
        ticks=0;
        sec=sec?sec-1:59;
        P0=seg[sec/10];
        P2=seg[sec%10];
    }
}
#ifndef HOST_TEST
void main(void)
{
    P1|=16;
    P0=P2=0x7f;
    TMOD=(TMOD&15)|0x10;
    TH1=0xd8;
    TL1=0xf0;
    ET1=EA=TR1=1;
    while(1){}
}
#endif
