/* Classic 12T 8051, 12 MHz. Common anode, bit 0=a, bit 7=dp. */
#ifdef HOST_TEST
#define code
#define ISR
static unsigned char P0,P2,TH0,TL0;
#else
#include <reg51.h>
#define ISR interrupt 1
#endif
static unsigned char code segments[10] = {
    0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90
};
#ifndef LONG_CLOCK
#define LONG_CLOCK 0
#endif
#define WIDTH (LONG_CLOCK ? 8 : 5)
static unsigned char frame[WIDTH],pos,hh,mm,ss;
static unsigned int ticks;
static void pair_at(unsigned char i,unsigned char v)
{
    frame[i]=segments[v/10];
    frame[i+1]=segments[v%10];
}
static void render(void)
{
    unsigned char mark=(ss&1)?0xff:0xf6;
#if LONG_CLOCK
    pair_at(0,hh);
    frame[2]=mark;
#endif
    pair_at(WIDTH-5,mm);
    frame[WIDTH-3]=mark;
    pair_at(WIDTH-2,ss);
}
void timer0(void) ISR
{
    TH0=0xfc;
    TL0=0x18;
    P2=0xff;
    P0=frame[pos];
    P2=(unsigned char)~(1U<<pos);
    if (++pos==WIDTH) pos=0;
    if (++ticks==1000) {
        ticks=0;
        if (++ss==60) {
            ss=0;
            if (++mm==60) {
                mm=0;
                if (++hh==24) hh=0;
            }
        }
        render();
    }
}
#ifndef HOST_TEST
void main(void)
{
    P2=0xff;
    render();
    TMOD=(TMOD & 0xf0)|1;
    TH0=0xfc;
    TL0=0x18;
    ET0=1;
    EA=1;
    TR0=1;
    while(1) {}
}
#endif
