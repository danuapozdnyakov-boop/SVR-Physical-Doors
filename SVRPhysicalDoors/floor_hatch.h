#pragma once

constexpr bool HatchKeepsFloor(bool supported, float angle, bool locked, bool teleport)
{
    // Leave enough room for the capsule to enter the shaft before removing its floor.
    constexpr float clearAngle = .9599311f;  // 55 degrees
    constexpr float reseatAngle = .13962634f; // 8 degrees
    return locked || teleport || (supported ? !(angle >= clearAngle) : angle <= reseatAngle);
}

constexpr bool HatchSupportBlocks(bool supported, unsigned layer, bool handRay)
{
    return supported && layer == 30 && !handRay;
}

constexpr unsigned HatchSupportLayer(bool supported)
{
    return supported ? 1u : 15u; // STATIC or NON_COLLIDABLE
}
