// What Mist tells every shader that shows it, inside a block of values
    float4 mistAcross; // From a direction to a place across its pictures, then one over how far it goes
    float4 mistUpward; // And up them, then how many pictures there are from the eye to there
    float4 mistAhead; // Which way it looks, then 1 with mist and 0 without
    float4 mistTile; // One over a picture's size, then how many there are across and down
    float3 mistEye;
    float mistSpare;
