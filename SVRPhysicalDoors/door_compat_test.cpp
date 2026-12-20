#include "door_compat.h"
#include <cassert>
#include <sstream>

int main(int argc,char** argv){
 WindhelmStandaloneDoor reported{0x8526DC49,0x000C0E0B,true,false,false,false,true};
 assert(reported.shouldClearFullLod());
 reported.reference=0x0526DC49;
 assert(reported.shouldClearFullLod());
 for(auto member:{&WindhelmStandaloneDoor::exterior,&WindhelmStandaloneDoor::hasTeleport,
                  &WindhelmStandaloneDoor::deleted,&WindhelmStandaloneDoor::loaded,
                  &WindhelmStandaloneDoor::fullLod}){
  auto other=reported; other.*member=!(reported.*member);
  assert(!other.shouldClearFullLod());
 }
 auto otherBase=reported; ++otherBase.base;
 assert(!otherBase.shouldClearFullLod());
 reported.reference=0x05301E00;
 assert(!reported.shouldClearFullLod()); // Must pass reciprocal teleport validation instead.
 TravelDoor eligible{true,true,true,true,false,false,true};
 assert(eligible.shouldClearFullLod());
 for(auto member:{&TravelDoor::fromHyrule,&TravelDoor::fullLod,&TravelDoor::supported,
                  &TravelDoor::exterior,&TravelDoor::loaded,&TravelDoor::deleted,&TravelDoor::pairedInterior}){
  auto other=eligible;other.*member=!(eligible.*member);
  assert(!other.shouldClearFullLod());
 }
 std::istringstream wrong(std::string(412342,'x')),shortFile("SGateDoorLeft");
 assert(!KnownSolitudeGate(wrong) && !KnownSolitudeGate(shortFile));
 if(argc==4){
  std::ifstream hinged(argv[1],std::ios::binary),sliding(argv[2],std::ios::binary),base(argv[3],std::ios::binary);
  assert(hinged && sliding && base);
  assert(KnownSolitudeGate(hinged) && KnownSolitudeGate(sliding) && !KnownSolitudeGate(base));
 }
}
