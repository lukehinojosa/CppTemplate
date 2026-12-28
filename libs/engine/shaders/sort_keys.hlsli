// By the first number, and by the second for those that are the same
bool isAfter(uint2 a, uint2 b)
{
    return a.x > b.x || (a.x == b.x && a.y > b.y);
}
