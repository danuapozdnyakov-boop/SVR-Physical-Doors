#include <atomic>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cassert>
#include <cstdio>
#include <chrono>
#include "contact_policy.h"
#include "door_latch.h"
#include "floor_hatch.h"
namespace HiggsAPI {struct IHiggsInterface001 {enum class CollisionFilterComparisonResult {Continue,Collide,Ignore};};}
using Set=std::unordered_set<std::uint32_t>;
using HatchFilters=std::unordered_map<std::uint32_t,bool>;
std::atomic<std::shared_ptr<const Set>> leafPickFilters,grilleFilters,portalFilters;
std::atomic<std::shared_ptr<const HatchFilters>> hatchFilters;
bool isPcvrHandRay(std::uint32_t x){return (x&127)==30 && (x>>16)==900;}
static HiggsAPI::IHiggsInterface001::CollisionFilterComparisonResult original(void*,std::uint32_t a,std::uint32_t b){
 using R=HiggsAPI::IHiggsInterface001::CollisionFilterComparisonResult;
 const auto isHatchFilter=[](std::uint32_t info){
  const unsigned layer=info&0x7f;
  return (info>>16)!=0 && (layer==HatchSupportLayer(true) || layer==HatchSupportLayer(false));
 };
 if(isHatchFilter(a) || isHatchFilter(b)){
  auto hatches=hatchFilters.load(std::memory_order_acquire);
  if(auto hatch=hatches->find(a);hatch!=hatches->end() && !HatchSupportBlocks(hatch->second,b&0x7f,isPcvrHandRay(b)))return R::Ignore;
  if(auto hatch=hatches->find(b);hatch!=hatches->end() && !HatchSupportBlocks(hatch->second,a&0x7f,isPcvrHandRay(a)))return R::Ignore;
 }
 auto leaves=leafPickFilters.load(std::memory_order_acquire);
 auto actorBody=[](unsigned layer){return layer==8 || layer==33;};
 // Reject active-ragdoll body pairs before contacts exist, preventing clutter-hit damage callbacks.
 if((leaves->contains(a) && actorBody(b&0x7f)) || (leaves->contains(b) && actorBody(a&0x7f)))return R::Ignore;
 auto grilles=grilleFilters.load();
 if((grilles->contains(a) && ((b&0x7f)==56 || isPcvrHandRay(b))) || (grilles->contains(b) && ((a&0x7f)==56 || isPcvrHandRay(a))))return R::Ignore;
 if((leaves->contains(a) && (DoorPickQuery(b&0x7f)||isPcvrHandRay(b))) || (leaves->contains(b) && (DoorPickQuery(a&0x7f)||isPcvrHandRay(a))))return R::Collide;
 auto filters=portalFilters.load(std::memory_order_acquire);
 // Selection/linear casts must agree with solver contacts; actual frames are never tagged.
 if((filters->contains(a) && (PortalPlateIgnoresQueryLayer(b&0x7f)||isPcvrHandRay(b))) || (filters->contains(b) && (PortalPlateIgnoresQueryLayer(a&0x7f)||isPcvrHandRay(a))))return R::Ignore;
 return R::Continue;
}
static HiggsAPI::IHiggsInterface001::CollisionFilterComparisonResult optimized(void*,std::uint32_t a,std::uint32_t b){
 using R=HiggsAPI::IHiggsInterface001::CollisionFilterComparisonResult;
 const auto isHatchFilter=[](std::uint32_t info){
  const unsigned layer=info&0x7f;
  return (info>>16)!=0 && (layer==HatchSupportLayer(true) || layer==HatchSupportLayer(false));
 };
 if(isHatchFilter(a) || isHatchFilter(b)){
  auto hatches=hatchFilters.load(std::memory_order_acquire);
  if(auto hatch=hatches->find(a);hatch!=hatches->end() && !HatchSupportBlocks(hatch->second,b&0x7f,isPcvrHandRay(b)))return R::Ignore;
  if(auto hatch=hatches->find(b);hatch!=hatches->end() && !HatchSupportBlocks(hatch->second,a&0x7f,isPcvrHandRay(a)))return R::Ignore;
 }
 const unsigned layerA=a&0x7f,layerB=b&0x7f;
 const bool rayA=isPcvrHandRay(a),rayB=isPcvrHandRay(b);
 const auto actorBody=[](unsigned layer){return layer==8 || layer==33;};
 const bool actorA=actorBody(layerA),actorB=actorBody(layerB);
 const bool pickA=DoorPickQuery(layerA)||rayA,pickB=DoorPickQuery(layerB)||rayB;
 const bool grilleA=layerA==56||rayA,grilleB=layerB==56||rayB;
 const bool portalA=PortalPlateIgnoresQueryLayer(layerA)||rayA,portalB=PortalPlateIgnoresQueryLayer(layerB)||rayB;
 // This callback sees ALL scene pairs. Do not lock shared snapshots when neither
 // partner's layer can match a policy. Keep Ignore/Collide precedence unchanged.
 std::shared_ptr<const std::unordered_set<std::uint32_t>> leaves;
 if(actorA||actorB||pickA||pickB){
  leaves=leafPickFilters.load(std::memory_order_acquire);
  if((actorB && leaves->contains(a)) || (actorA && leaves->contains(b)))return R::Ignore;
 }
 if(grilleA||grilleB){
  auto grilles=grilleFilters.load(std::memory_order_acquire);
  if((grilleB && grilles->contains(a)) || (grilleA && grilles->contains(b)))return R::Ignore;
 }
 if(leaves && ((pickB && leaves->contains(a)) || (pickA && leaves->contains(b))))return R::Collide;
 if(portalA||portalB){
  auto filters=portalFilters.load(std::memory_order_acquire);
  if((portalB && filters->contains(a)) || (portalA && filters->contains(b)))return R::Ignore;
 }
 return R::Continue;
}
int main(){
 std::uint64_t tested=0;
 for(unsigned config=0;config<16;++config){
  Set leaves,grilles,portals;HatchFilters floors;
  for(unsigned layer=0;layer<128;++layer){
   if(config&1)leaves.insert((100u<<16)|layer);
   if(config&2)grilles.insert((100u<<16)|layer);
   if(config&4)portals.insert((100u<<16)|layer);
   if(config&8)floors.emplace((100u<<16)|layer,(layer&1)!=0);
  }
  leafPickFilters.store(std::make_shared<const Set>(leaves));
  grilleFilters.store(std::make_shared<const Set>(grilles));
  portalFilters.store(std::make_shared<const Set>(portals));
  hatchFilters.store(std::make_shared<const HatchFilters>(floors));
  for(unsigned groupA:{0u,100u,900u})for(unsigned groupB:{0u,100u,900u})
   for(unsigned layerA=0;layerA<128;++layerA)for(unsigned layerB=0;layerB<128;++layerB){
    auto a=(groupA<<16)|layerA,b=(groupB<<16)|layerB;
    assert(original(nullptr,a,b)==optimized(nullptr,a,b));++tested;
   }
 }
 printf("PASS: %llu collision-policy comparisons, including overlapping roles, hatch support and hand rays\n",tested);
 // Isolate unrelated scene pairs; this is a callback microbenchmark, not game FPS.
 std::vector<std::pair<unsigned,unsigned>> pairs;
 for(unsigned i=0;i<10000;++i)pairs.emplace_back(((i%89+1)<<16)|(i%2?1:4),((i%71+1)<<16)|(i%3?4:2));
 using Fn=decltype(&original);
 for(Fn fn:{&original,&optimized}){
  unsigned checksum=0;auto begin=std::chrono::steady_clock::now();
  for(unsigned pass=0;pass<100;++pass)for(auto [a,b]:pairs)checksum+=unsigned(fn(nullptr,a,b));
  auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
  printf("unrelated-pair benchmark %s: %.3f ms / 1000000 calls; checksum=%u\n",fn==&original?"before":"after",ms,checksum);
 }
}
