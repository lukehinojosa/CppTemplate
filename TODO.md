# To do

What's planned, what was left for later, and what nobody has tried yet. When something is done, take it out: Git remembers it. When a step leaves something behind, add it here.

## Next

Phones in the editor, in this order. After that water and land, the first of the batches below.

- [ ] How long it takes on a real phone from a touch until it's seen, over Wi-Fi and a cable

## Left for later

In batches of what shares the same work underneath, in the order suggested. Batches 4, 5 and 6 don't need any of the others, so they can come sooner.

**1. Water and land**
- [ ] Rivers and paths haven't been drawn in a headset or by touch, and don't go over bridges or through tunnels
- [ ] A big wave that carries sand takes the processor about 5 ms more a frame on the laptop, half of what it did: carrying it, letting it slide, and drawing its shapes and shadows anew
- [ ] Light that water throws up onto walls and hulls, and rays that meet the water in other mirrors
- [ ] Drops don't fly where the processor works water out: at low quality, on phones and headsets, and in browsers
- [ ] How long a phone's or a Quest's processor takes for moving water isn't known. Calm water takes next to none, but a sea never rests. If it's too long, use fewer cells there.
- [ ] A handful of sand takes the processor about 3 ms a step while it flies
- [ ] Sand makes no sound of its own when it's taken, thrown or lands
- [ ] Browsers showed the beach at 36 frames a second on a busy laptop. It hasn't been timed on a quiet one.
- [ ] A river ends where it falls over a cliff: one that goes on from there has to be another river. What stands in falling water isn't pushed by it, the water doesn't go round anything on its way down, and water below doesn't mirror it.
- [ ] What runs out of a pond's square where there's no other water is gone, and wet ground ends there in a straight line. A square that grows with its water would do away with both.
- [ ] Where the ground is wider than a sea's **Size**, the bottom past that isn't dimmed or lit in lines, which shows as an edge from straight above
- [ ] Each place has one height of water, so none runs under other water, such as in a cave under a pond
- [ ] What soaks into the ground is gone: it doesn't come out again further down, or fill up ground that's low
- [ ] Springs, drains and ground that soaks have not been tried on a phone or in a headset
- [ ] Under rivers there's no light in lines where the processor works water out, and more than four waters in one scene don't all have it
- [ ] Where the processor works water out, such as at low quality, a long river's places are half a metre apart, as in a pond that's as wide as the river is long. What's dry or calm takes no time any more, so they could be closer together now.
- [ ] Grass on a near bank shows faintly a second time in the water behind it, on rivers and ponds. Water knows how far off solid things are, but not blades of grass.
- [ ] What water mirrors ends where the picture knows no more of it. Of a bank or cliff that leaves a faint darker patch with a sharp edge on calm water, seen from low down.
- [ ] Foam from a waterfall gathers along the banks of its pond in a thick white line that stays
- [ ] Someone under water in a pond doesn't see the surface of a river further up that runs into it
- [ ] Rivers and waterfalls have not been tried on a phone or in a headset, and nobody has listened to one
- [ ] Water that bends and mirrors with both eyes drawn at once: on the Quest it's only see-through
- [ ] Sand further than 64 m away isn't shown wet
- [ ] Holes in the ground, such as for a cave
- [ ] Moving sand can't hang over or be tunnelled through, and someone standing in it doesn't sink in
- [ ] How moving sand and water look has not been tried in a headset or on a phone
- [ ] Nobody has listened to surf, splashes, steps in water, being under water and a scene's wind yet: they were only measured
- [ ] A scene's wind is only heard in the ears. Trees, reeds, wires and gaps can sound in it from code, with `WindNoise`, but not yet from a component.
- [ ] Wind doesn't push things that float
- [ ] Running out of breath under water: a game can do it with `WentUnder` and `CameUp`, but there's nothing ready-made
- [ ] Glass, smoke and other see-through things under water aren't hazed by it, as they're drawn after the haze
- [ ] At low quality the lens is either above water or under it, with no line across it. Waves that wash over it can show dark patches for a frame or two there.
- [ ] The sea takes the graphics card about 1 ms more a frame at 1920x1080 on the laptop since its waves bend and break in slopes. It isn't the shader of its surface, so look at how much of it is foam and is drawn twice.
- [ ] High waves break and fall forwards in foam, but don't curl over with air under them, as each place has one height of water. What floats in front of one goes by the water itself, not by the foam that lies on it.
- [ ] Diving has not been tried in a headset, with a gamepad or on a touch screen
- [ ] Things that are empty inside, such as a boat, float by their outside only: water can't get in and fill them
- [ ] A dozen boulders in one heap in the sand take about 3 ms a step until they rest, and up to 11 ms as they land
- [ ] Surfaces with pictures of your own. Only their colours can be changed.
- [ ] Weather that stays round the player by itself, and wets the ground

**2. Big worlds that run fast**
- [ ] Ground and plants far away are as detailed as those nearby
- [ ] Hills don't save drawing what's behind them
- [ ] Drawing both eyes at once in PC VR
- [ ] Having compute shaders choose which blades of grass to draw
- [ ] Compute shaders in browsers, which would need WebGPU
- [ ] Bounced light on cards that can't follow rays. Going by a trial with our own search through the triangles, it would be quick enough for separate graphics cards, but not for ones built into the processor.
- [ ] Shapes from `Draw3D.h` don't cast shadows with virtual shadow maps

**3. Walls that everything knows about**
- [ ] A slanted edge a few centimetres wide, right under a ledge, gets bounced light in uneven pieces, a pixel or two high from afar. Looking along the edge itself and reading further along it didn't help enough.
- [ ] Where a wall 10 cm thick meets a floor or ceiling, a pixel or so takes up to a sixth of the bounced light from the other side, while both sides are kept. The patches are right, so it's in how `patch_gather.hlsli` mixes them.
- [ ] Hills don't hold back or echo sounds
- [ ] Walls painted with tiles that hold back and echo sounds
- [ ] Particles that bounce off walls. They only know the ground below them.

**4. 2D games**
- [ ] Maps from Tiled in scenes. They only work in code now.
- [ ] Tiles that vary at random, so large areas don't repeat
- [ ] Painting with prefabs, such as coins, in 2D. The World Painter does so in 3D.
- [ ] Adding layers of tiles in the Pixel Editor. It only draws on ones that Aseprite made.
- [ ] 2D lights
- [ ] Aseprite's slices should move along when a drawing's size or frames change
- [ ] The strength of a group of layers is kept in the file, but not shown

**5. Sound and music studio**
- [ ] Volume and side that change along a track in the Sound Editor
- [ ] Bending notes, and volume that changes along a song
- [ ] Changing the speed or the beats to a bar within a song. A MIDI file that does keeps only the first.
- [ ] Recording in the Sound Editor while the other tracks play
- [ ] Recording a voice or an instrument into a song. A recording can only be played as an instrument.
- [ ] The pedal of a MIDI keyboard while playing in. It's only read from files.
- [ ] Changes in the Sound Editor that stay adjustable after they're done. Only the last one's sliders are there now, and undoing goes back further.
- [ ] Short tunes that play over a song at the right beat, such as when something is found
- [ ] Leaving a sound's tracks out of the game's package. They're kept in the `.wav`, which makes it larger.

**6. Action and adventure games**
- [ ] A ready-made hero that can attack
- [ ] Trails that are one ribbon, such as behind a sword. They're made of many small pictures now.
- [ ] Models as particles, such as bits of a broken crate
- [ ] Shops, and an inventory beyond counting things
- [ ] Ghosts of the last try, and the path of a jump, on a stage

**7. Editor loose ends**
- [ ] Commands that press keys and move the mouse in a game that's playing
- [ ] The Scene window doesn't show effects while the game plays. Only the Game window does.
- [ ] Clicking an animated model in the Scene window goes by its resting pose, not by how it stands
- [ ] Sharing one material between several models
- [ ] Blocks inside a prefab. The World Painter only works in scenes.
- [ ] A stage for menus
- [ ] Going back in time while playing leaves compute shaders in scenes as they are
- [ ] Dropping files from other programs on a picture in the Library. Only cards take them.
- [ ] Connecting again by itself when the headset's cable slips
- [ ] On a computer, games built into one folder share one `assets` folder there
- [ ] The licences of packages, and of all else, in Android apps
- [ ] Pictures of packages in a list on the web. Only those in folders have theirs before they're added.
- [ ] Packages for just one person's editor. They're always for the project.
- [ ] Menus are far too small on a phone that's held upright, as they're sized for one that lies on its side
- [ ] The game's own video can only be made by graphics cards with Vulkan's H.264 encoding. On Linux without one, a phone gets separate pictures.
- [ ] A phone's page has no sound, doesn't pass on typing, and isn't encrypted, which phones ask for before a page may show video at once or know how they're turned
- [ ] From Moonlight a pen is a mouse to the game, without how hard it presses, and keys type the letters of a US keyboard
- [ ] A ready-made behaviour that aims or steers by turning a controller or a phone. Games can ask for it in code.
- [ ] Sound for Moonlight is only for two ears, not for more speakers around someone, and needs this computer to have something to play sound on
- [ ] Video for Moonlight isn't encrypted, and is always H.264, at most 4096 pixels wide
- [ ] Two checks failed once as the editor quit on Linux, in `Thumbnails.cpp` and `GuiWindowsSdl.cpp`, probably because it was still making small pictures

**8. Text**
- [ ] Arabic, Hindi and other scripts that join up or go from right to left

## Not tried yet

These are built, and pass whatever tests they have, but nobody has used them this way.

**On other devices**
- [ ] Painted levels on a phone, on the Quest and in a browser
- [ ] Painted ground, plants and skies on a phone, on the Quest and in a browser. They're built for all of those.
- [ ] Effects from the Effect Editor on a phone, on the Quest and in a browser, and how much of them those can take
- [ ] Sprites, ready-made behaviours and the Library's sounds on the Quest and in a browser
- [ ] Songs from the Music Maker on a phone, on the Quest and in a browser
- [ ] Ready-made behaviours with a gamepad and by touch
- [ ] Stages with a gamepad, by touch, and in a headset
- [ ] A camera's effects and shaders on a phone. Browsers were tried.
- [ ] Compute shaders and effects with thousands of particles on a phone, on the Quest and in PC VR
- [ ] Speech bubbles in VR
- [ ] Rumble on a real controller
- [ ] PC VR through SteamVR and through Meta's own software. Only Virtual Desktop was used.
- [ ] Ray Reconstruction for each eye in a real headset
- [ ] Bounced light in patches in a real headset. It was only tried with two eyes drawn to pictures.
- [ ] XeSS in VR
- [ ] Upscalers, ray tracing and virtual shadow maps on a faster card, such as an RTX 5070 Ti
- [ ] FSR 4, and DLSS's preset M, which are only picked on newer cards
- [ ] A Linux computer with its own graphics card. Only Linux inside Windows was used.

**With other programs**
- [ ] Opening drawings and tiles saved here in Aseprite
- [ ] The Pixel Editor with a drawing tablet

**Packages**
- [ ] A package from a real page on the web. Folders, `.zip` files and Git on the same computer were used.
- [ ] A package that somebody else made, and one with windows for the editor
- [ ] Dropping a `.zip` on the editor by hand

**In the editor**
- [ ] Recording with a real microphone in the Sound Editor
- [ ] Listening to the ready-made sounds and songs, and to the instruments. They were only checked by numbers and pictures.
- [ ] Tapping a beat by hand. Presses were sent to it by a program, a little off as people are.
- [ ] A real MIDI keyboard in the Music Maker, and its MIDI files in other music programs
- [ ] Playing a painted level that's seen from above
- [ ] Holding Shift with the World Painter by hand. Tests do so, but a program can't hold it for the mouse.
- [ ] The World Painter with a drawing tablet
- [ ] The Phone window's video on a real phone, above all in Safari, and made by an AMD or Intel graphics card
- [ ] The Moonlight app on a real phone finding the editor by itself. Being paired and showing the game over Wi-Fi work on an iPhone.
- [ ] Sound in Moonlight on a real phone, and with some of it lost on the way. Moonlight for Windows plays it, and a stand-in had one in four packets lost.
- [ ] A pen, controllers that shake and turning the phone, from VoidLink or Moonlight. A stand-in was tried, fingers from VoidLink and a single one from Moonlight on an iPhone, and keys and the mouse from Moonlight for Windows.
- [ ] Which key VoidLink sends with every picture, about 60 times a second, and whether the game takes it as held
- [ ] Why VoidLink on an iPhone shows the picture a little too far left and up. What the editor sends is right, and 2560x1440 is moved as much but loses nothing at the sides.
- [ ] `getMotion()` with a real controller plugged in, such as a DualSense
- [ ] The Phone window with an Android phone, and with the editor on Linux and a real phone

## Ideas

Offered at some point, and not decided on.

- **World:** simpler models further away, loading large worlds bit by bit, decals, trails
- **Animation:** face shapes, movement that comes from the animation, rules for going from one move to another
- **Physics:** joints and springs in scenes (they work in code), sliding joints, vehicles
- **Story:** cutscenes, timed sequences, dialogue that branches, enemies that hear (they can already see the player), a console in the game
- **Picture:** colour-blind modes, effects that fade in or belong to a part of the level
- **Games for others:** online play run by a server, Steam, Mac and iPhone
