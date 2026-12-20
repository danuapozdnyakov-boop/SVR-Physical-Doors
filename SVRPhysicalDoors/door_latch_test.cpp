#include "door_idle.h"
#include "door_latch.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main(){
 DoorIdle idle;
 for(int i=0;i<74;++i)assert(!idle.want(true,900,true,false,.01f));
 assert(!idle.want(true,900,true,true,.01f));
 for(int i=0;i<100;++i)assert(!idle.want(true,768,true,false,.01f));
 for(int i=0;i<100;++i)assert(!idle.want(true,900,false,false,.01f));
 for(int i=0;i<80;++i)idle.want(true,900,true,false,.01f);
 assert(idle.want(true,900,true,false,.01f));
 idle.parked=true;
 assert(idle.want(true,600,true,false,.01f));
 assert(!idle.want(true,512,true,false,.01f));
 assert(!idle.want(false,900,true,false,.01f));
 assert(!idle.want(true,900,true,true,.01f));
 assert(!idle.want(true,900,false,false,.01f));
 assert(!idle.want(true,NAN,true,false,.01f));
 idle.failed=true;
 assert(!idle.want(true,900,true,false,.01f));
 // Dense city: all eligible leaves eventually park, at most four per step.
 DoorIdle city[101]{};
 for(int tick=0;tick<110;++tick){
  int budget=4;
  for(auto& leaf:city)if(leaf.want(true,1000,true,false,.01f) && !leaf.parked && budget){
   --budget;leaf.parked=true;
  }
 }
 for(auto& leaf:city){
  assert(leaf.parked);
  assert(!leaf.want(true,300,true,false,.01f));
 }

 for(float sign:{-1.f,1.f}){
  DoorLatch l;
  assert(l.Update(0,0,false,false,false));
  assert(!l.Update(0,0,true,false,false));
  assert(!l.Update(sign*.4f,sign*.2f,true,false,false));
  assert(l.Update(sign*.04f,-sign*.2f,true,false,false));
  assert(l.Update(sign*.2f,sign*2.f,true,false,false));
  assert(l.Update(0,0,false,false,false));
  assert(!l.Update(0,0,true,false,false));
  assert(!l.Update(sign*.5f,0,false,false,false));
  assert(!l.Update(0,0,false,true,false)); // NPC / native activation releases closed latch
 }
 for(unsigned layer=0;layer<64;++layer)assert(DoorPickQuery(layer)==(layer==40||layer==44));
 for(unsigned motion=0;motion<10;++motion){
  assert(!DoorNeedsDynamicRepair(motion,true));
  assert(DoorNeedsDynamicRepair(motion,false)==(motion==4||motion==5));
 }
 puts("PASS: signed door latch, next-grab release, native/NPC bypass; scoped pick queries and dynamic repair");
}
