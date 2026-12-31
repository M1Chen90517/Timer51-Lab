'use strict';
// 经典 12T。余量用整数保存，分母覆盖 12 分频和微秒到秒的换算。
function drift(hz, us, periods) {
  const den=12000000;
  if(!Number.isSafeInteger(hz)||hz<1000000||hz>48000000 ||
     !Number.isSafeInteger(us)||us<1||us>786432 ||
     !Number.isSafeInteger(periods)||periods<1||periods>10000)
    throw RangeError('时钟、间隔、次数必须为范围内的整数');
  const num=hz*us;
  const base=Math.floor(num/den), rem=num%den;
  if(base<1||base+(rem>0?1:0)>65536)
    throw RangeError('相邻计数必须都在 1–65536 之间，请缩短间隔或降低晶振频率');
  const fixed=Math.floor((num+den/2)/den);
  // 从半拍开始，每次逼近最近的累计时刻。恰好半拍时向上取整。
  let acc=den/2, total=0, peak=0;
  const rows=[];
  for(let i=1;i<=periods;i++){
    acc+=rem;
    const ticks=base+Number(acc>=den);
    if(acc>=den)acc-=den;
    total+=ticks;
    const error=(den/2-acc)/hz;
    peak=Math.max(peak,Math.abs(error));
    rows.push({i,ticks,total,reload:65536-ticks,error,fixedError:i*(fixed*den-num)/hz});
  }
  return {fixed, target:num/den, peak, rows, tickUs:den/hz};
}
if(typeof module!=='undefined')module.exports=drift;
