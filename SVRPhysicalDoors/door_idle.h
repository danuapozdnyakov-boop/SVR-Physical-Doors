#pragma once
#include <cmath>

// Distances in game units. Keep a wide band to avoid broadphase rebuilds
// when the player paces along the edge of the active area.
struct DoorIdle {
 bool parked=false,failed=false;
 float quiet=0;
 bool want(bool enabled,float distance,bool ready,bool busy,float dt){
  if(!enabled || failed || !ready || busy || !std::isfinite(distance) ||
     distance <= (parked ? 512.f : 768.f)){
   quiet=0;
   return false;
  }
  if(parked)return true;
  if(quiet<.75f)quiet+=dt;
  return quiet>=.75f;
 }
};
