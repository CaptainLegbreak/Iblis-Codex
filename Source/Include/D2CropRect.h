#pragma once
// A screen rectangle a cel is drawn clipped to (D2Gfx's CelDrawClipped): left and right edge, then top and bottom.

struct D2CropRectStrc
{
    int nX0; // 0x00
    int nX1; // 0x04
    int nY0; // 0x08
    int nY1; // 0x0C
};
