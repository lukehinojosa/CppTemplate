// Where the picture is seen from, inside a block of values. The rays go a metre ahead of the eye.
    float3 rayCorner; // Towards the bottom left
    float depthScale; // This and the next turn what the card stores into metres
    float3 rayAcross; // From there to the bottom right
    float depthEnd;
    float3 rayAlong; // And to the top left
    float eyePad;
    float3 eye;
    float eyePad2;
