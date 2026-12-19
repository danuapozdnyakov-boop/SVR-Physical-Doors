#pragma once
#include <algorithm>
#include <cmath>
#include <optional>

// Hinge-plane coordinates are in Havok metres. Only recover a grab that
// started closed and never developed meaningful travel under HIGGS.
struct PortalGrab {
 int hand=-1;
 double start=0, last=0;
 float x0=0,y0=0,xPrev=0,yPrev=0,initial=0,peak=0,arc=0;
 bool moving=false, assisted=false;

 void reset(){*this={};}
 std::optional<float> sample(int id,double now,float x,float y,float angle){
  const float r2=x*x+y*y;
  if(id<0 || !std::isfinite(now+r2+angle) || r2<.15f*.15f || r2>3.f*3.f){
   reset();return {};
  }
  const float dx=x-xPrev,dy=y-yPrev;
  if(id!=hand || now<=last || now-last>=.10 || dx*dx+dy*dy>.25f*.25f){
   reset();hand=id;start=last=now;x0=xPrev=x;y0=yPrev=y;initial=angle;
   moving=std::abs(angle)>.02f;
   return {};
  }
  last=now;xPrev=x;yPrev=y;
  peak=(std::max)(peak,std::abs(angle-initial));
  if(!assisted && peak>.02f)moving=true;
  if(moving)return {};
  arc=std::atan2(x0*y-y0*x,x0*x+y0*y);
  if(std::abs(arc)>1.5f){reset();return {};}
  if(!assisted){
   if(now-start<.12 || std::abs(arc)<.08f || std::abs(arc)*std::sqrt(x0*x0+y0*y0)<.055f)return {};
   assisted=true;
  }
  return initial+arc;
 }
};
