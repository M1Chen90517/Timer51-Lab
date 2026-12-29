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
static unsigned char value = 59;
static unsigned char ticks = 0;

static void show(void)
{
    P0 = segments[value/10];
    P2 = segments[value%10];
}

void timer0(void) ISR
{
    TH0 = 0x3c;
    TL0 = 0xb0;
    if (++ticks == 20) {
        ticks = 0;
        if (value == 0) value = 59;
        else --value;
        show();
    }
}

#ifndef HOST_TEST
void main(void)
{
    show();
    TMOD = (TMOD & 0xf0) | 1;
    TH0 = 0x3c;
    TL0 = 0xb0;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
    while (1) {}
}
#endif
