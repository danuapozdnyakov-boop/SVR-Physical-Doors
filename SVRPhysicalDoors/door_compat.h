#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <string_view>

// Match both known GDOS loose files. Do not select unrelated Solitude
// replacers or generated SVR meshes just because their file names match.
inline bool KnownSolitudeGate(std::istream& input){
 input.seekg(0,std::ios::end);
 auto bytes=input.tellg();
 if(bytes!=412342 && bytes!=414158)return false;
 input.seekg(0);
 std::string prefix(1024,'\0');
 if(!input.read(prefix.data(),prefix.size()))return false;
 auto s=std::string_view(prefix);
 return s.substr(811,13)=="SGateDoorLeft" && s.substr(853,14)=="SGateDoorRight" &&
        ((bytes==412342 && s.substr(896,9)=="DoorR.001" && s.substr(949,9)=="DoorL.001") ||
         (bytes==414158 && s.substr(896,9)=="DoorL.002" && s.substr(909,9)=="DoorR.001"));
}

struct TravelDoor {
 bool fromHyrule,fullLod,supported,exterior,loaded,deleted,pairedInterior;
 bool shouldClearFullLod() const {
  return fromHyrule && fullLod && supported && exterior && !loaded && !deleted && pairedInterior;
 }
};
