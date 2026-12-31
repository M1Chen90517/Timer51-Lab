const assert=require('node:assert/strict');
const drift=require('./drift');
const {plan}=require('./timer');
let checked=0;
for(const hz of [11059200,12000000,22118400,24000000,12345679]){
  for(const us of [17,1000,2500,10000,50000]){
    if(hz*us>65536*12000000){assert.throws(()=>drift(hz,us,10));continue;}
    const a=drift(hz,us,10000);
    assert.equal(a.fixed,plan(hz/1e6,us/1000).ticks);
    let sum=0;
    for(const r of a.rows){
      sum+=65536-r.reload;
      const exact=BigInt(hz)*BigInt(us)*BigInt(r.i);
      assert.equal(BigInt(sum),(exact+6000000n)/12000000n);
      assert.equal(r.total,sum);
      assert.ok(Math.abs(r.error)<=a.tickUs/2+1e-10);
      assert.ok(Math.abs(r.fixedError-(a.fixed*r.i*a.tickUs-r.i*us))<1e-6);
      checked++;
    }
  }
}
const ex=drift(11059200,1000,1000);
assert.deepEqual(ex.rows.slice(0,5).map(r=>r.ticks),[922,921,922,921,922]);
assert.equal(ex.rows[999].error,0);
assert.equal(drift(12000000,65536,1).rows[0].reload,0);
assert.equal(drift(12000000,1,1).rows[0].reload,65535);
assert.equal(drift(18000000,1,1).rows[0].ticks,2);
for(const args of [[12000000,65537,10],[11059200,1,1],[12000000,1,10001],[NaN,1,10],[12000000,2.5,10]])assert.throws(()=>drift(...args));
console.log('PASS '+checked+' cumulative instants vs exact integer reference');
