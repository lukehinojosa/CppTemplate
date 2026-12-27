// How blurred something is: 1 or -1 for as much as there can be, and below 0 when it's nearer than what's sharp
float findBlur(float stored)
{
    const float away = stored < 1.0 ? depthScale / max(depthEnd - stored, 1e-9) : 1e6;
    const float past = away - focusDistance;
    return clamp(sign(past) * max(abs(past) - focusRange * 0.5, 0.0) / max(away, 0.05), -1.0, 1.0);
}
