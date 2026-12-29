const assert = require('node:assert/strict');
const {plan,state,source,hex}=require('./timer.js');
const examples = [
  [12,1,0xfc18,1000],[12,10,0xd8f0,100],[12,50,0x3cb0,20],
  [11.0592,50,0x4c00,20],[12,65.536,0,15],[12,0.001,65535,1000000],
  [24,0.05,0xff9c,20000],[12,30,0x8ad0,33]
];
for (const [freq,ms,reload,every] of examples) {
  const p=plan(freq,ms);
  assert.equal(p.reload,reload);
  assert.equal(p.every,every);
  assert.equal(p.hi*256+p.lo,reload);
  const code=source(p);
  for (const [reg,v] of [['TH0',p.hi],['TL0',p.lo]]) {
    assert.equal(code.split(reg+' = '+hex(v)+';').length-1,2);
  }
  assert(code.includes('>= '+every+(every>65535?'UL':'U')+')'));
  assert(code.includes(every>65535?'unsigned long u8Count':'unsigned int u8Count'));
  assert.equal(state(p,every-1).digit,9);
  assert.equal(state(p,every).digit,8);
  assert.equal(state(p,every*10).digit,9);
}
const ref=plan(12,50);
for (let k=0;k<=400;k++) {
  const d=Number('9876543210'[Math.floor(k/20)%10]);
  assert.deepEqual(state(ref,k),{digit:d,count:k%20,port:[63,6,91,79,102,109,125,7,127,111][d]});
}
assert.equal(plan(12,30).error,-10000);
assert.equal(plan(11.0592,1).ticks,922);
for(const pair of [[0,50],[12,-2],[49,1],[NaN,10],[12,65.537],[12,0.0001],[12,Infinity]])
  assert.throws(()=>plan(...pair),RangeError);
assert.throws(()=>state(ref,-1),RangeError);
assert.equal(require('node:fs').readFileSync(require('node:path').join(__dirname,'countdown.c'),'utf8').replace(/\r/g,''),source(ref));
console.log('PASS | 8 timing presets, 401 interrupt states, rounding and range checks');
