#include "floor_hatch.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>

int main()
{
    assert(HatchKeepsFloor(true, 0.f, false, false));
    assert(HatchKeepsFloor(true, .7f, false, false));
    assert(!HatchKeepsFloor(true, 1.f, false, false));
    assert(!HatchKeepsFloor(false, .7f, false, false));
    assert(HatchKeepsFloor(false, .1f, false, false));
    assert(HatchKeepsFloor(false, 1.65f, true, false));
    assert(HatchKeepsFloor(false, 1.65f, false, true));
    assert(HatchSupportBlocks(true, 30, false));
    assert(!HatchSupportBlocks(false, 30, false));
    assert(!HatchSupportBlocks(true, 30, true));
    assert(HatchSupportLayer(true) == 1);
    assert(HatchSupportLayer(false) == 15);
    for (unsigned layer : {4u, 40u, 44u, 56u}) {
        assert(!HatchSupportBlocks(true, layer, false));
    }
    std::puts("PASS: floor support at rest, clear hatch passage, actor-only collision");
}
