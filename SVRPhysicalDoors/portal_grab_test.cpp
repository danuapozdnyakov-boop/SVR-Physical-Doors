#include "portal_grab.h"
#include "held_response.h"
#include <cassert>
#include <initializer_list>

int main(){
 for(float sign:{-1.f,1.f}){
  for(int fps:{36,72,90,120}){
   PortalGrab stalled,normal,radial,noise;
   float angle=0,speed=0;
   for(int i=0;i<fps;++i){
    double t=double(i)/fps;
    float arc=sign*(std::min)(.4f,float(t)*1.5f);
    auto aim=stalled.sample(0,t,std::cos(arc),std::sin(arc),angle);
    assert(!normal.sample(0,t,std::cos(arc),std::sin(arc),arc));
    assert(!radial.sample(0,t,1.f+float(t),0,0));
    assert(!noise.sample(0,t,.8f,.012f*std::sin(i),0));
    if(t<.12)assert(!aim);
    if(aim){
     auto response=DoorHeldResponse(angle,speed,*aim,1.f/fps,.84f,1.25f,8.f);
     speed=response.speed;angle=response.angle;
     if(std::abs(angle)>.20943951f)break;
    }
   }
   assert(stalled.assisted && sign*angle>.20943951f);
   assert(!stalled.sample(-1,1,1,0,angle) && !stalled.assisted);
  }
 }
 PortalGrab g;
 assert(!g.sample(0,0,1,0,0));
 assert(!g.sample(0,.15,1,.2f,0)); // gap
 assert(!g.sample(0,.20,1,.21f,0));
 assert(!g.sample(1,.24,1,.35f,0)); // hand changed
 assert(!g.sample(1,.30,1,.75f,0)); // discontinuity
 assert(!g.sample(1,.35,NAN,.2f,0));
 assert(!g.sample(1,.4,.01f,0,0));
 assert(g.hand==-1);
}
