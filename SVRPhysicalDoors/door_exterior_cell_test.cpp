#include "door_exterior_cell.h"
#include <cassert>

int main()
{
    assert(DoorExteriorPositionCellKey(19312, -7424) == DoorExteriorCellKey(4, -2));
    assert(DoorExteriorPositionCellKey(-0.1, -4096.1) == DoorExteriorCellKey(-1, -2));
    assert(DoorExteriorPositionCellKey(-4096, 4096) == DoorExteriorCellKey(-1, 1));
    assert(DoorExteriorPositionCellKey(4095.999, 0) == DoorExteriorCellKey(0, 0));
    assert(DoorExteriorCellKey(-1, 1) != DoorExteriorCellKey(1, -1));
    assert(!DoorExteriorPositionCellKey(std::numeric_limits<double>::quiet_NaN(), 0));
    assert(!DoorExteriorPositionCellKey(0, std::numeric_limits<double>::infinity()));
    assert(!DoorExteriorPositionCellKey(1e30, 0));
}
