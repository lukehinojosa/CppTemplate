// What sendSurface() tells the shaders for raised surfaces, inside their blocks of values
    float4 surfaceRaise; // How far its bump map's alpha raises it, how lit the bottom is, how far gusts have swept, and how many pixels wide a repeat is
    float4 surfaceBend; // How far the wind leans the tops of what's raised across x and z, how gusty it is, and the most steps into it
    float4 surfaceDetail; // How many metres away it's still stepped into, after how many repeats it all comes round again, when above 1 its pictures hold 4 by 4 that are picked from, nothing, and how many pixels wide a repeat is in the picture of steps
