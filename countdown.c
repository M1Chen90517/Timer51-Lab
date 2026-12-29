#include <reg51.h>
/* 12T, 12 MHz | 50000 ticks per overflow | software latency excluded */
/* Common cathode, P0.0..P0.7 = a b c d e f g dp */
unsigned char code u8Dis0_9[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
volatile unsigned int u8Count = 0;
volatile unsigned char u8Num = 9;

void Timer0_ISR(void) interrupt 1
{
    TH0 = 0x3C;
    TL0 = 0xB0;
    if (++u8Count >= 20U)
    {
        u8Count = 0;
        if (u8Num == 0) u8Num = 9;
        else u8Num--;
        P0 = u8Dis0_9[u8Num];
    }
}

void main(void)
{
    P0 = u8Dis0_9[u8Num];
    TR0 = 0;
    TMOD = (TMOD & 0xF0) | 0x01;
    TH0 = 0x3C;
    TL0 = 0xB0;
    TF0 = 0;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
    while (1) {}
}
