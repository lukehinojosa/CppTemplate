#include "StarterEffects.h"

#include <algorithm>
#include <array>
#include <string>

#include <core/Assert.h>

#include "Text.h"

namespace editor
{
    namespace
    {
        constexpr std::array<StarterEffect, 27> STARTERS = { {
            { "campfire", "Campfire", "Flames, embers and smoke that light up what's around them", false, R"({ "layers": [
                { "name": "Smoke", "picture": "smoke", "glowing": false, "rate": 7, "life": "1.8 2.8", "speed": "0.5 0.8", "size": "0.35 0.5", "sizes": "1 3.2", "colors": "#40383400 #5a545064 #78747246 #8c8a8800", "offset": "0 0.7 0", "radius": 0.12, "spread": 10, "swirl": 0.25, "wind": 0.8, "spin": 25, "shade": 0.7 },
                { "name": "Heart", "rate": 7, "life": "0.4 0.6", "speed": "0.1 0.2", "size": "0.9 1.3", "colors": "#ff781e46 #ff3c0a28", "offset": "0 0.15 0" },
                { "name": "Flames", "picture": "smoke", "rate": 60, "life": "0.45 0.9", "speed": "0.7 1.4", "size": "0.28 0.42", "sizes": "1 0.3", "colors": "#ffc45ac8 #ff6919be #b4190596", "radius": 0.16, "spread": 13, "lift": 1.2, "swirl": 0.25, "wind": 0.12, "spin": 110, "fadeIn": 0.15, "fadeOut": 0.6 },
                { "name": "Embers", "picture": "spark", "rate": 8, "life": "0.9 1.9", "speed": "0.6 1.6", "size": "0.015 0.03", "colors": "#fff4c8 #ffb03c #ff4614", "radius": 0.15, "spread": 25, "lift": 0.6, "drag": 0.5, "swirl": 0.8, "wind": 0.7, "stretch": 0.03, "fadeIn": 0 } ],
                "light": { "strength": 3, "color": "#ff9a50", "reach": 9, "height": 1, "flicker": 0.5 }, "startsFull": true })" },
            { "torch", "Torch", "A small steady flame, such as on a wall", false, R"({ "layers": [
                { "name": "Heart", "rate": 8, "life": "0.3 0.5", "speed": "0.1 0.2", "size": "0.35 0.5", "colors": "#ff8c2850 #ff500a28" },
                { "name": "Flames", "picture": "smoke", "rate": 45, "life": "0.3 0.6", "speed": "0.5 0.9", "size": "0.12 0.19", "sizes": "1 0.25", "colors": "#ffd278d2 #ff7d23be #b9200596", "radius": 0.04, "spread": 9, "lift": 0.8, "swirl": 0.12, "wind": 0.1, "spin": 110, "fadeOut": 0.6 },
                { "name": "Embers", "picture": "spark", "rate": 2, "life": "0.5 1.1", "speed": "0.4 1", "size": "0.008 0.016", "colors": "#fff0be #ff7828", "spread": 25, "lift": 0.5, "swirl": 0.5, "wind": 0.6, "stretch": 0.03 } ],
                "light": { "strength": 3, "color": "#ffa35c", "reach": 7, "height": 0.2, "flicker": 0.4 }, "startsFull": true })" },
            { "candle", "Candle", "One tiny flame", false, R"({ "layers": [
                { "name": "Halo", "rate": 5, "life": "0.5 0.8", "speed": 0, "size": "0.12 0.16", "colors": "#ffb45a3c", "offset": "0 0.02 0" },
                { "name": "Flame", "picture": "flame", "rate": 14, "life": "0.18 0.3", "speed": "0.03 0.06", "size": "0.035 0.045", "sizes": "1 0.8", "colors": "#fff0c8b4 #ffc864aa #ff963c78", "spread": 6, "wind": 0.02, "fadeIn": 0.3, "offset": "0 0.015 0" } ],
                "light": { "strength": 0.6, "color": "#ffb46e", "reach": 3, "height": 0.05, "flicker": 0.25 }, "startsFull": true })" },
            { "smoke-column", "Smoke", "Rises and spreads, such as from a chimney", false, R"({ "layers": [
                { "name": "Smoke", "picture": "smoke", "glowing": false, "rate": 14, "life": "3 4.6", "speed": "0.8 1.2", "size": "0.35 0.5", "sizes": "1 4.5", "colors": "#5f5c5ab4 #7d7a7896 #96949200", "radius": 0.1, "spread": 9, "lift": 0.1, "swirl": 0.3, "wind": 0.9, "spin": 22, "fadeIn": 0.12, "fadeOut": 0.8, "shade": 0.85 } ], "startsFull": true })" },
            { "steam", "Steam", "White and quick to go, such as from a kettle or a vent", false, R"({ "layers": [
                { "name": "Steam", "picture": "smoke", "glowing": false, "rate": 26, "life": "0.7 1.3", "speed": "1.2 1.9", "size": "0.1 0.16", "sizes": "1 5", "colors": "#ffffff78 #ffffff46 #ffffff00", "radius": 0.03, "spread": 8, "drag": 1.2, "swirl": 0.2, "wind": 0.8, "spin": 40, "shade": 0.8 } ] })" },
            { "explosion", "Explosion", "A flash, a ball of fire, sparks and smoke", true, R"({ "layers": [
                { "name": "Smoke", "picture": "smoke", "glowing": false, "burst": 24, "life": "1.6 3", "speed": "0.8 3.2", "size": "0.8 1.3", "sizes": "0 0.6, 0.25 1.7, 1 2.6", "colors": "#3c3634b4 #6e6a6896 #96949200", "radius": 0.4, "drag": 1.8, "lift": 0.5, "swirl": 0.2, "wind": 0.6, "spin": 25, "fadeIn": 0.05, "fadeOut": 0.8, "shade": 0.8 },
                { "name": "Fireball", "picture": "smoke", "burst": 36, "life": "0.35 0.75", "speed": "1 4.5", "size": "0.7 1.2", "sizes": "0.7 1.6", "colors": "#ffe6aadc #ff8228c8 #b41e0596", "radius": 0.3, "drag": 3, "lift": 1.2, "spin": 110, "fadeIn": 0.02, "fadeOut": 0.7 },
                { "name": "Sparks", "picture": "spark", "burst": 50, "life": "0.4 1.1", "speed": "4 13", "size": "0.04 0.07", "colors": "#fff4c8 #ffb03c #ff4614", "spread": 100, "lift": -12, "drag": 0.6, "stretch": 0.035, "bounce": 0.4, "fadeIn": 0 },
                { "name": "Flash", "burst": 1, "life": 0.18, "speed": 0, "size": 5, "colors": "#ffecbe #ffbe64 #ff8228", "fadeIn": 0, "fadeOut": 1 } ],
                "light": { "strength": 40, "color": "#ffb878", "reach": 18, "height": 0.8, "flicker": 0, "seconds": 0.7 } })" },
            { "firework", "Firework", "A ball of stars that rain down", true, R"({ "layers": [
                { "name": "Stars", "burst": 90, "life": "0.9 1.6", "speed": "5.5 6.5", "size": "0.12 0.18", "sizes": "0 1, 0.7 0.8, 1 0.2", "colors": "0 #ffffff, 0.15 #78dcff, 0.7 #5078ff, 1 #a03cff", "lift": -2.5, "drag": 1.9, "fadeIn": 0, "fadeOut": 0.4 },
                { "name": "Trails", "picture": "spark", "burst": 90, "life": "0.5 1", "speed": "4 6.4", "size": 0.035, "colors": "#b4f0ff #5078ff", "lift": -2.5, "drag": 1.9, "stretch": 0.12, "fadeIn": 0 },
                { "name": "Flash", "burst": 1, "life": 0.22, "speed": 0, "size": 3.5, "colors": "#c8f0ff #7896ff", "fadeIn": 0, "fadeOut": 1 } ],
                "light": { "strength": 25, "color": "#96c8ff", "reach": 25, "height": 0, "flicker": 0, "seconds": 1 } })" },
            { "poof", "Poof", "A soft cloud for something that appears or is gone", true, R"({ "layers": [
                { "name": "Cloud", "picture": "smoke", "glowing": false, "burst": 22, "life": "0.4 0.8", "speed": "1.2 2.6", "size": "0.35 0.6", "sizes": "0 0.5, 0.3 1.4, 1 1.8", "colors": "#ffffffe6 #f0f0faa0 #dcdcf000", "radius": 0.25, "drag": 4, "lift": 0.6, "spin": 60, "fadeIn": 0, "fadeOut": 0.7, "shade": 0.7 },
                { "name": "Stars", "picture": "star", "glowing": false, "burst": 7, "life": "0.4 0.7", "speed": "2 3.4", "size": "0.1 0.18", "sizes": "0 0, 0.2 1, 1 0", "colors": "#fff0a0 #ffc850", "drag": 3, "spin": 260, "fadeIn": 0, "fadeOut": 0 } ] })" },
            { "sparkles", "Sparkles", "Little lights that twinkle around something", false, R"({ "layers": [
                { "name": "Stars", "picture": "star", "rate": 12, "life": "0.5 1", "speed": "0.05 0.2", "size": "0.06 0.15", "sizes": "0 0, 0.4 1, 1 0", "colors": "#fff5be #ffdc78", "radius": 0.5, "spin": 90, "fadeIn": 0, "fadeOut": 0, "offset": "0 0.6 0" },
                { "name": "Glitter", "rate": 18, "life": "0.4 0.9", "speed": "0.1 0.3", "size": "0.03 0.07", "colors": "#ffffff #ffe696", "radius": 0.55, "lift": 0.2, "offset": "0 0.6 0" } ] })" },
            { "healing", "Healing", "Green lights that rise around whoever it is", true, R"({ "layers": [
                { "name": "Glow", "picture": "glow", "burst": 1, "life": 1.3, "speed": 0, "size": 2, "colors": "#50ff8c50 #28c86e32", "offset": "0 0.9 0", "carried": true, "fadeOut": 0.8 },
                { "name": "Rising", "rate": 36, "seconds": 0.9, "life": "0.6 1.2", "speed": "0.7 1.6", "size": "0.06 0.13", "sizes": "1 0.3", "colors": "#e6ffdc #64ff96 #28c86e", "place": "disc", "radius": 0.6, "spread": 4, "orbit": 60, "carried": true },
                { "name": "Leaves", "picture": "leaf", "glowing": false, "rate": 9, "seconds": 0.8, "life": "0.8 1.3", "speed": "0.6 1.2", "size": "0.1 0.16", "sizes": "0 0, 0.2 1, 1 0.5", "colors": "#a0f078 #50c85a", "place": "ring", "radius": 0.55, "spread": 6, "orbit": 120, "spin": 160, "carried": true } ],
                "light": { "strength": 3, "color": "#78ffa0", "reach": 5, "height": 0.8, "flicker": 0.1, "seconds": 1.5 } })" },
            { "portal", "Portal", "A ring of light that is drawn into its middle", false, R"({ "layers": [
                { "name": "Middle", "rate": 34, "life": "0.7 1.2", "speed": 0, "size": "0.7 1.1", "sizes": "0.7 1.2", "colors": "#a064ff30 #5a28dc3c #2814a028", "place": "disc", "upright": true, "radius": 0.6, "orbit": 70, "offset": "0 1.1 0", "fadeIn": 0.4 },
                { "name": "Rim", "picture": "smoke", "rate": 150, "life": "0.5 0.9", "speed": "0 0.08", "size": "0.22 0.36", "sizes": "1 0.4", "colors": "#d2aaffa0 #8c50ff96 #5028ff50", "place": "ring", "upright": true, "radius": 0.95, "orbit": 150, "spin": 90, "spread": 180, "offset": "0 1.1 0" },
                { "name": "Drawn in", "picture": "spark", "rate": 34, "life": "0.6 0.9", "speed": "0 0.2", "size": "0.025 0.045", "colors": "#ffffff00 #c8a0ff #ffffff", "place": "ring", "upright": true, "radius": 1.3, "orbit": 130, "pull": 3.5, "stretch": 0.06, "offset": "0 1.1 0" } ],
                "light": { "strength": 5, "color": "#a078ff", "reach": 7, "height": 1.1, "flicker": 0.2 }, "startsFull": true })" },
            { "level-up", "Level up", "A burst of gold that shoots up", true, R"({ "layers": [
                { "name": "Ring", "picture": "ring", "burst": 1, "life": 0.6, "speed": 0, "size": 0.6, "sizes": "0.5 5", "colors": "#ffeba0dc #ffc85000", "offset": "0 0.9 0", "fadeIn": 0, "fadeOut": 1 },
                { "name": "Beams", "picture": "spark", "burst": 40, "life": "0.4 0.9", "speed": "2.5 6", "size": "0.05 0.09", "colors": "#ffffff #ffe678 #ffaa32", "place": "ring", "radius": 0.5, "spread": 2, "drag": 1.5, "stretch": 0.14, "fadeIn": 0 },
                { "name": "Stars", "picture": "star", "rate": 30, "seconds": 0.6, "delay": 0.1, "life": "0.7 1.2", "speed": "0.8 1.8", "size": "0.1 0.2", "sizes": "0 0, 0.2 1, 1 0", "colors": "#fff5be #ffc850", "place": "disc", "radius": 0.6, "spread": 10, "spin": 180, "fadeIn": 0, "fadeOut": 0 } ],
                "light": { "strength": 9, "color": "#ffdc82", "reach": 8, "height": 1, "flicker": 0, "seconds": 0.9 } })" },
            { "rain", "Rain", "Falls around it, over ten metres", false, R"({ "layers": [
                { "name": "Rain", "picture": "spark", "glowing": false, "rate": 700, "life": "0.55 0.62", "speed": "11 13", "size": 0.02, "colors": "#d2e6faa0", "place": "box", "box": "10 1 10", "offset": "0 7 0", "way": "down", "spread": 1, "wind": 0.5, "stretch": 0.035, "fadeIn": 0, "fadeOut": 0, "shade": 0.8 },
                { "name": "Splashes", "picture": "dot", "glowing": false, "rate": 260, "life": "0.12 0.22", "speed": "0.7 1.4", "size": "0.012 0.022", "colors": "#dcebffa0", "place": "box", "box": "10 0 10", "spread": 55, "lift": -9, "fadeIn": 0, "shade": 0.8 } ], "startsFull": true })" },
            { "snow", "Snow", "Slow flakes that wander down, over ten metres", false, R"({ "layers": [
                { "name": "Flakes", "picture": "flake", "glowing": false, "rate": 26, "life": "5 6.5", "speed": "0.8 1.2", "size": "0.05 0.09", "colors": "#ffffffeb", "place": "box", "box": "10 1 10", "offset": "0 5.5 0", "way": "down", "spread": 12, "swirl": 0.45, "wind": 0.9, "spin": 70, "bounce": 0, "fadeIn": 0.05, "fadeOut": 0.1, "shade": 0.6 },
                { "name": "Far ones", "picture": "dot", "glowing": false, "rate": 90, "life": "5 6.5", "speed": "0.8 1.3", "size": "0.02 0.04", "colors": "#ffffffc8", "place": "box", "box": "10 1 10", "offset": "0 5.5 0", "way": "down", "spread": 12, "swirl": 0.4, "wind": 0.9, "bounce": 0, "fadeIn": 0.05, "fadeOut": 0.1, "shade": 0.6 } ], "startsFull": true })" },
            { "leaves", "Falling leaves", "Drift down from a tree and lie for a while", false, R"({ "layers": [
                { "name": "Leaves", "picture": "leaf", "glowing": false, "rate": 5, "life": "5 7", "speed": "0.3 0.7", "size": "0.1 0.17", "colors": "#e68c32 #c86428", "place": "box", "box": "4 1 4", "offset": "0 3.5 0", "way": "down", "spread": 25, "lift": -0.15, "swirl": 0.8, "wind": 0.8, "spin": 130, "bounce": 0, "fadeIn": 0.03, "fadeOut": 0.15, "shade": 0.7 },
                { "name": "Yellow ones", "picture": "leaf", "glowing": false, "rate": 3, "life": "5 7", "speed": "0.3 0.7", "size": "0.08 0.14", "colors": "#f0c846 #d2a032", "place": "box", "box": "4 1 4", "offset": "0 3.5 0", "way": "down", "spread": 25, "lift": -0.15, "swirl": 0.9, "wind": 0.8, "spin": 150, "bounce": 0, "fadeIn": 0.03, "fadeOut": 0.15, "shade": 0.7 } ], "startsFull": true })" },
            { "fireflies", "Fireflies", "Wander about and glow now and then", false, R"({ "layers": [
                { "name": "Fireflies", "rate": 7, "life": "2 4", "speed": "0.1 0.3", "size": "0.07 0.11", "colors": "0 #d2ff6400, 0.25 #d2ff64, 0.45 #b4f05028, 0.7 #d2ff64, 1 #d2ff6400", "place": "box", "box": "5 1.6 5", "offset": "0 1 0", "swirl": 0.7, "wind": 0.2 } ], "startsFull": true })" },
            { "dust-motes", "Dust in the air", "Specks that hang in a ray of light", false, R"({ "layers": [
                { "name": "Specks", "rate": 14, "life": "4 7", "speed": "0.01 0.06", "size": "0.012 0.028", "colors": "#fff0d2a0", "place": "box", "box": "3 2 3", "offset": "0 1.2 0", "swirl": 0.12, "wind": 0.4, "fadeIn": 0.3, "shade": 0.3 } ], "startsFull": true })" },
            { "landing", "Landing", "A ring of dust around the feet", true, R"({ "layers": [
                { "name": "Dust", "picture": "smoke", "glowing": false, "burst": 16, "life": "0.35 0.7", "speed": "1.2 2.2", "size": "0.18 0.3", "sizes": "1 2.6", "colors": "#cdbea596 #cdbea55a #cdbea500", "place": "ring", "radius": 0.2, "way": "out", "spread": 12, "drag": 4, "lift": 0.4, "wind": 0.6, "spin": 40, "fadeIn": 0, "shade": 0.8, "offset": "0 0.06 0" } ] })" },
            { "footstep", "Footstep", "A small puff behind each step", true, R"({ "layers": [
                { "name": "Puff", "picture": "smoke", "glowing": false, "burst": 5, "life": "0.3 0.55", "speed": "0.3 0.7", "size": "0.1 0.18", "sizes": "1 2.2", "colors": "#cdbea582 #cdbea500", "radius": 0.06, "spread": 70, "drag": 3, "wind": 0.6, "spin": 40, "fadeIn": 0, "shade": 0.8, "offset": "0 0.05 0" } ] })" },
            { "trail", "Trail", "Light left behind by something that moves", false, R"({ "layers": [
                { "name": "Light", "rate": 90, "life": "0.35 0.55", "speed": 0, "size": "0.2 0.26", "sizes": "1 0", "colors": "#e6faffc8 #50beffaa #285aff64", "fadeIn": 0 },
                { "name": "Glitter", "rate": 30, "life": "0.4 0.9", "speed": "0.1 0.5", "size": "0.03 0.06", "colors": "#ffffff #8cd2ff", "radius": 0.08, "lift": -0.6 } ],
                "light": { "strength": 1.5, "color": "#78c8ff", "reach": 4, "height": 0, "flicker": 0.1 } })" },
            { "hit", "Hit", "A sharp burst where something was struck", true, R"({ "layers": [
                { "name": "Flash", "burst": 2, "life": "0.1 0.16", "speed": 0, "size": 1.1, "sizes": "0.7 1.1", "colors": "#ffffff #ffdc8c", "fadeIn": 0, "fadeOut": 0.7 },
                { "name": "Lines", "picture": "spark", "burst": 14, "life": "0.12 0.25", "speed": "4 8", "size": "0.04 0.07", "colors": "#ffffff #ffdc78 #ff8c32", "drag": 5, "stretch": 0.06, "fadeIn": 0 },
                { "name": "Ring", "picture": "ring", "burst": 1, "life": 0.22, "speed": 0, "size": 0.3, "sizes": "1 4", "colors": "#ffffffb4 #ffe6a000", "fadeIn": 0, "fadeOut": 1 } ] })" },
            { "sparks", "Sparks", "Fly off metal and bounce on the ground", true, R"({ "layers": [
                { "name": "Sparks", "picture": "spark", "burst": 30, "life": "0.35 0.9", "speed": "2.5 7", "size": "0.025 0.045", "colors": "#fff4c8 #ffb03c #ff4614", "spread": 55, "lift": -12, "drag": 0.6, "wind": 0.2, "stretch": 0.035, "bounce": 0.4, "fadeIn": 0 },
                { "name": "Flash", "burst": 1, "life": 0.1, "speed": 0, "size": 0.7, "colors": "#fff0c8", "fadeIn": 0, "fadeOut": 1 } ],
                "light": { "strength": 4, "color": "#ffc878", "reach": 5, "height": 0.1, "flicker": 0, "seconds": 0.2 } })" },
            { "splash", "Splash", "Something falls into water", true, R"({ "layers": [
                { "name": "Crown", "picture": "drop", "glowing": false, "burst": 26, "life": "0.45 0.75", "speed": "2.6 4", "size": "0.05 0.1", "sizes": "1 0.6", "colors": "#e6f5ffdc #96c8f0b4", "place": "ring", "radius": 0.16, "spread": 22, "lift": -11, "bounce": 0, "fadeIn": 0, "fadeOut": 0.3, "shade": 0.6 },
                { "name": "Mist", "picture": "smoke", "glowing": false, "burst": 9, "life": "0.3 0.55", "speed": "0.6 1.6", "size": "0.2 0.32", "sizes": "1 2.2", "colors": "#e6f5ff78 #e6f5ff00", "radius": 0.12, "spread": 50, "drag": 2, "lift": -2, "fadeIn": 0, "shade": 0.7 },
                { "name": "Ripple", "picture": "bubble", "glowing": false, "burst": 1, "life": 0.6, "speed": 0, "size": 0.3, "sizes": "1 3", "colors": "#e6f5ff64 #e6f5ff00", "fadeIn": 0, "fadeOut": 1, "shade": 0.6 } ] })" },
            { "bubbles", "Bubbles", "Wobble their way up", false, R"({ "layers": [
                { "name": "Bubbles", "picture": "bubble", "glowing": false, "rate": 9, "life": "1.6 2.8", "speed": "0.4 0.8", "size": "0.05 0.15", "sizes": "0 0.4, 0.3 1, 1 1.15", "colors": "#dcf5ffdc", "place": "disc", "radius": 0.3, "spread": 8, "swirl": 0.35, "wind": 0.6, "fadeOut": 0.06, "shade": 0.4 } ], "startsFull": true })" },
            { "coin", "Coin", "A little glitter for something picked up", true, R"({ "layers": [
                { "name": "Ring", "picture": "ring", "burst": 1, "life": 0.4, "speed": 0, "size": 0.3, "sizes": "1 4.5", "colors": "#ffe282dc #ffaa3c00", "fadeIn": 0, "fadeOut": 1 },
                { "name": "Stars", "picture": "star", "burst": 9, "life": "0.4 0.8", "speed": "1.2 2.6", "size": "0.08 0.15", "sizes": "0 0, 0.15 1, 1 0", "colors": "#fff5be #ffc83c", "drag": 3, "spin": 260, "fadeIn": 0, "fadeOut": 0 },
                { "name": "Glitter", "burst": 14, "life": "0.3 0.7", "speed": "0.8 2.6", "size": "0.04 0.08", "colors": "#ffffff #ffd264", "drag": 3, "lift": -1, "fadeIn": 0 } ] })" },
            { "confetti", "Confetti", "Paper in every colour, thrown in the air", true, R"({ "layers": [
                { "name": "Pink", "picture": "square", "glowing": false, "burst": 28, "life": "1.8 3", "speed": "4 7.5", "size": "0.05 0.09", "colors": "#ff5a96", "spread": 32, "lift": -4, "drag": 2, "swirl": 0.7, "wind": 0.6, "spin": 540, "bounce": 0, "fadeIn": 0, "fadeOut": 0.15, "shade": 0.4 },
                { "name": "Blue", "picture": "square", "glowing": false, "burst": 28, "life": "1.8 3", "speed": "4 7.5", "size": "0.05 0.09", "colors": "#46aaff", "spread": 32, "lift": -4, "drag": 2, "swirl": 0.7, "wind": 0.6, "spin": 540, "bounce": 0, "fadeIn": 0, "fadeOut": 0.15, "shade": 0.4 },
                { "name": "Yellow", "picture": "square", "glowing": false, "burst": 28, "life": "1.8 3", "speed": "4 7.5", "size": "0.05 0.09", "colors": "#ffd246", "spread": 32, "lift": -4, "drag": 2, "swirl": 0.7, "wind": 0.6, "spin": 540, "bounce": 0, "fadeIn": 0, "fadeOut": 0.15, "shade": 0.4 },
                { "name": "Green", "picture": "square", "glowing": false, "burst": 28, "life": "1.8 3", "speed": "4 7.5", "size": "0.05 0.09", "colors": "#64dc78", "spread": 32, "lift": -4, "drag": 2, "swirl": 0.7, "wind": 0.6, "spin": 540, "bounce": 0, "fadeIn": 0, "fadeOut": 0.15, "shade": 0.4 } ] })" },
            { "hearts", "Hearts", "Float up from someone who's happy", true, R"({ "layers": [
                { "name": "Hearts", "picture": "heart", "glowing": false, "rate": 9, "seconds": 0.8, "life": "0.9 1.5", "speed": "0.5 0.9", "size": "0.12 0.22", "sizes": "0 0, 0.15 1.15, 0.25 1, 1 0.9", "colors": "#ff6e8c #ff3c6e", "place": "disc", "radius": 0.3, "offset": "0 1.2 0", "spread": 10, "swirl": 0.35, "fadeIn": 0, "fadeOut": 0.3, "carried": true } ] })" },
        } };
    }

    std::span<const StarterLayer> listStarterLayers()
    {
        static constexpr std::array<StarterLayer, 15> LAYERS = { { { "glow", "Glow" }, { "flames", "Flames", "campfire", 2 }, { "embers", "Embers", "campfire", 3 }, { "smoke", "Smoke", "smoke-column", 0 }, { "sparks", "Sparks", "sparks", 0 }, { "dust", "Dust", "landing", 0 }, { "flash", "Flash", "explosion", 3 }, { "ring", "Ring", "coin", 0 }, { "stars", "Stars", "sparkles", 0 }, { "glitter", "Glitter", "sparkles", 1 }, { "leaves", "Leaves", "leaves", 0 }, { "bubbles", "Bubbles", "bubbles", 0 }, { "drops", "Drops of water", "splash", 0 }, { "hearts", "Hearts", "hearts", 0 }, { "paper", "Bits of paper", "confetti", 0 } } };
        CORE_ASSERT(!LAYERS.empty());
        return LAYERS;
    }

    engine::ParticleSettings readStarter(const StarterLayer& starter)
    {
        const StarterEffect* pEffect = starter.effect.empty() ? nullptr : findStarterEffect(starter.effect);
        CORE_ASSERT(pEffect != nullptr || starter.effect.empty());
        const engine::EffectDesign design = pEffect != nullptr ? readStarter(*pEffect) : engine::EffectDesign{};
        engine::ParticleSettings layer = starter.layer < design.layers.size() ? design.layers[starter.layer] : engine::ParticleSettings{ .rate = 20.0f };
        layer.name = starter.pLabel;
        return layer;
    }

    std::span<const StarterEffect> listStarterEffects()
    {
        return STARTERS;
    }

    const StarterEffect* findStarterEffect(std::string_view name)
    {
        const auto it = std::find_if(STARTERS.begin(), STARTERS.end(), [name](const StarterEffect& starter) { return starter.name == name || starter.pLabel == name; });
        CORE_ASSERT(!STARTERS.empty());
        return it != STARTERS.end() ? &*it : nullptr;
    }

    engine::EffectDesign readStarter(const StarterEffect& starter)
    {
        const core::Result<core::Data> data = core::Data::read(starter.pText);
        CORE_ASSERT(data.isOk());
        const core::Result<engine::EffectDesign> read = engine::EffectDesign::readFrom(data.isOk() ? data.getValue() : core::Data::makeGroup());
        CORE_ASSERT(read.isOk());
        return read.isOk() ? read.getValue() : engine::EffectDesign{};
    }
}
