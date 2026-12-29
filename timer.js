'use strict';
// Classic 12T core. All times in microseconds except where marked.
const Timer51 = (() => {
  const segments = [63,6,91,79,102,109,125,7,127,111];
  const hex = (v, width=2) => '0x'+v.toString(16).toUpperCase().padStart(width,'0');
  function plan(mhz,ms) {
    if (!Number.isFinite(mhz) || mhz < 1 || mhz > 48)
      throw RangeError('请输入 1 到 48 MHz 的时钟频率。');
    if (!Number.isFinite(ms) || ms <= 0) throw RangeError('中断间隔应大于 0。');
    const tick = 12/mhz;
    const ticks = Math.round(ms*1000*mhz/12);
    if (ticks < 1 || ticks > 65536)
      throw RangeError('计数超出 16 位范围。此时钟可选约 '+tick/1000+' 至 '+(65536*tick/1000).toFixed(5)+' ms。');
    const reload = 65536-ticks;
    const interval = ticks*tick;
    const every = Math.round(1e6/interval);
    const period = every*interval;
    return {mhz,ms,tick,ticks,reload,hi:reload>>8,lo:reload&255,interval,every,period,error:period-1e6};
  }
  function state(plan,total) {
    if (!Number.isSafeInteger(total) || total<0) throw RangeError('无效的中断次数');
    const count = total%plan.every;
    const digit = 9-Math.floor(total/plan.every)%10;
    return {digit,count,port:segments[digit]};
  }
  function source(p) {
    const large = p.every>65535;
    return [
      '#include <reg51.h>',
      '/* 12T, '+p.mhz+' MHz | '+p.ticks+' ticks per overflow | software latency excluded */',
      '/* Common cathode, P0.0..P0.7 = a b c d e f g dp */',
      'unsigned char code u8Dis0_9[10] = {'+segments.map(n=>hex(n)).join(', ')+'};',
      'volatile unsigned '+(large?'long':'int')+' u8Count = 0;',
      'volatile unsigned char u8Num = 9;',
      '',
      'void Timer0_ISR(void) interrupt 1',
      '{',
      '    TH0 = '+hex(p.hi)+';',
      '    TL0 = '+hex(p.lo)+';',
      '    if (++u8Count >= '+p.every+(large?'UL':'U')+')',
      '    {',
      '        u8Count = 0;',
      '        if (u8Num == 0) u8Num = 9;',
      '        else u8Num--;',
      '        P0 = u8Dis0_9[u8Num];',
      '    }',
      '}',
      '',
      'void main(void)',
      '{',
      '    P0 = u8Dis0_9[u8Num];',
      '    TR0 = 0;',
      '    TMOD = (TMOD & 0xF0) | 0x01;',
      '    TH0 = '+hex(p.hi)+';',
      '    TL0 = '+hex(p.lo)+';',
      '    TF0 = 0;',
      '    ET0 = 1;',
      '    EA = 1;',
      '    TR0 = 1;',
      '    while (1) {}',
      '}',''
    ].join('\n');
  }
  return {plan,state,source,hex};
})();
if (typeof module !== 'undefined') module.exports=Timer51;
