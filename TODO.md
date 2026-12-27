# To do

What's planned, what was left for later, and what nobody has tried yet. When something is done, take it out: Git remembers it. When a step leaves something behind, add it here.

## Next

Everything that was planned in steps is built: the editor, events, the tools for every role and the package manager. What comes next is to be chosen from the lists below.

## Left for later

**Tiles**
- [ ] Maps from Tiled in scenes. They only work in code now.
- [ ] Tiles that vary at random, so large areas don't repeat
- [ ] Painting with prefabs, such as coins, in 2D. The World Painter does so in 3D.
- [ ] Painted walls that hold back and echo sounds
- [ ] Adding layers of tiles in the Pixel Editor. It only draws on ones that Aseprite made.

**The world**
- [ ] Ground and plants far away are as detailed as those nearby
- [ ] Hills don't save drawing what's behind them
- [ ] Hills don't hold back or echo sounds
- [ ] Paths and rivers along a curve that can be moved afterwards
- [ ] Holes in the ground, such as for a cave
- [ ] Surfaces with pictures of your own. Only their colours can be changed.
- [ ] Blocks inside a prefab. The World Painter only works in scenes.

**Drawing**
- [ ] Aseprite's slices should move along when a drawing's size or frames change
- [ ] The strength of a group of layers is kept in the file, but not shown

**Effects**
- [ ] Trails that are one ribbon, such as behind a sword. They're made of many small pictures now.
- [ ] Particles that bounce off walls. They only know the ground below them.
- [ ] The Scene window doesn't show effects while the game plays. Only the Game window does.
- [ ] Models as particles, such as bits of a broken crate
- [ ] Weather that stays round the player by itself, and wets the ground

**Sounds**
- [ ] Recording while the other tracks play
- [ ] Changes that stay adjustable after they're done. Only the last one's sliders are there now, and undoing goes back further.
- [ ] Volume and side that change along a track
- [ ] Leaving a sound's tracks out of the game's package. They're kept in the `.wav`, which makes it larger.

**Music**
- [ ] Changing the speed or the beats to a bar within a song. A MIDI file that does keeps only the first.
- [ ] Bending notes, and volume that changes along a song
- [ ] Recording a voice or an instrument into a song. A recording can only be played as an instrument.
- [ ] Short tunes that play over a song at the right beat, such as when something is found
- [ ] The pedal of a MIDI keyboard while playing in. It's only read from files.

**Scenes and stages**
- [ ] 2D lights
- [ ] A stage for menus
- [ ] Ghosts of the last try, and the path of a jump, on a stage
- [ ] Sharing one material between several models
- [ ] Clicking an animated model in the Scene window goes by its resting pose, not by how it stands

**The Library and behaviours**
- [ ] A ready-made hero that can attack
- [ ] Shops, and an inventory beyond counting things
- [ ] Dropping files from other programs on a picture in the Library. Only cards take them.

**Packages**
- [ ] The licences of packages, and of all else, in Android apps
- [ ] Pictures of packages in a list on the web. Only those in folders have theirs before they're added.
- [ ] Packages for just one person's editor. They're always for the project.

**The editor**
- [ ] Commands that press keys and move the mouse in a game that's playing
- [ ] Connecting again by itself when the headset's cable slips
- [ ] On a computer, games built into one folder share one `assets` folder there

**Graphics**
- [ ] Water, above and below, with waves that things float on
- [ ] Shapes from `Draw3D.h` don't cast shadows with virtual shadow maps
- [ ] Drawing both eyes at once in PC VR

**Text**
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
- [ ] Speech bubbles in VR
- [ ] Rumble on a real controller
- [ ] PC VR through SteamVR and through Meta's own software. Only Virtual Desktop was used.
- [ ] Ray Reconstruction for each eye in a real headset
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

## Ideas

Offered at some point, and not decided on.

- **World:** simpler models further away, loading large worlds bit by bit, decals, trails
- **Animation:** face shapes, movement that comes from the animation, rules for going from one move to another
- **Physics:** joints and springs in scenes (they work in code), sliding joints, vehicles
- **Story:** cutscenes, timed sequences, dialogue that branches, enemies that hear (they can already see the player), a console in the game
- **Picture:** depth of field, colour-blind modes
- **Games for others:** online play run by a server, Steam, Mac and iPhone
