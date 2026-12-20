// The grid of how much cloud is in the way of the sun, for the lowest layer. Needs gridPlace in the block of values: where the
// eye is in it, in places, how many of those there are to a kilometre, and how much closer together the lower heights are.

#define GRID_ACROSS 512.0 // The same numbers as in CloudGrid.h
#define GRID_TILES 12.0
#define GRID_ROOM 514.0
#define GRID_HEIGHTS 24.0 // Between the lowest and the highest
#define GRID_SKY_FROM 8.0 // The first tile for how much sky there is
#define GRID_SKY_HEIGHTS 12.0
#define GRID_EDGE 3.0 // Places at its edge that are too new to blend
