#include "door_compat.h"
#include <cassert>
#include <sstream>

int main(int argc,char** argv){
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
