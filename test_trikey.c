#define HOST_TEST
#include "trikey.c"
#include <stdio.h>
#include <assert.h>
static void sample(int low,int count){
    P1=low?239:255;
    while(count--) timer1();
}
static void click(void){sample(1,3);sample(0,3);}
int main(void){
    int i;
    sample(1,2);sample(0,4);assert(!mode);
    sample(1,200);sample(0,2);sample(1,1);assert(!mode);
    sample(0,3);assert(mode==1 && P0==63 && P2==63);
    sample(0,100);assert(sec==59 && P0==109 && P2==111);
    for(i=0;i<300;i++){
        click(); assert(mode==2 && ticks==5);
        sample(0,200); assert(sec==59 && ticks==5 && P2==111);
        click(); assert(mode==0 && P0==127 && P2==127);
        click(); assert(mode==1 && ticks==5 && P2==111);
        sample(0,5995); assert(sec==59 && ticks==0);
    }
    puts("PASS 900 mode changes plus start, debounce and 300 wraps");
    return 0;
}
