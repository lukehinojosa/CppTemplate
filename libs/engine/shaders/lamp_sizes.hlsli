// How lamps' shadow maps are cut into pages, for finding them and for asking for them. The same numbers as in ShadowLamp.h.
#define LAMP_PAGE_CELLS 32 // Across a face at the finest
#define LAMP_PAGE_MIPS 5
#define LAMP_PAGE_INSIDE 124.0
#define LAMP_PAGE_FINEST (1.0 / 1024.0) // Twice as wide as the sun's, as each lamp has a map of its own

int getLampCells(int mip)
{
    return (int)((uint)LAMP_PAGE_CELLS >> (uint)mip);
}

float getLampTexel(int mip, float reach, float away)
{
    return 2.0 * reach * away / (getLampCells(mip) * LAMP_PAGE_INSIDE);
}

// The size that's fine enough for a spot this far ahead of a lamp, and this far from the eye
int getLampMip(float away, float reach, float3 seen)
{
    const float wanted = length(seen) * pageFineness * LAMP_PAGE_FINEST;
    return clamp((int)floor(log2(max(wanted / getLampTexel(0, reach, away), 1e-6)) + 0.5), 0, LAMP_PAGE_MIPS - 1);
}
