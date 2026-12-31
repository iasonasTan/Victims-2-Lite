# Victims 2 Lite

This is a lite version of Victims 2 Game.

## Difference from Victims 2:

This version:

1. Uses SDL2 and is written in C
2. Doesn't save score
3. Doesn't have powerups
4. Has less animations
5. Has only modern graphics
6. No mouse-based movement
7. Only one bad and one good victim

## About game

If you haven't played Victims 2, here's now the game works:

You chase blue victims and press space to collect them.

You should not collect purple victims.

There's an enemy, if it touches you, you're gone!

The enemy throws bullets at you, if they touch you three times, you're gone!

## Dependencies

This project requires:

* SDL2
* SDL2_mixer
* SDL2_ttf
* SDL2_image

## For developers

I developed the project in a linux environment so windows compatibility may be weak

Build scripts:

**build.sh**: Clears old output, compiles C code into out/ and copies all resources from res/ directly into out/. A 'debug' argument can be given to compile with less optimization and print lines on crashes.

**run.sh**: Changes directory into out/ and run the generated executable,

**release.sh**: Packs contents of out/ into a zip (Game.zip).

**variables.sh**: Holds every variable and other scripts source it to get them.

**todo.sh**: Searches for 'TODO' in every C and Header file of the project and prints it in the terminal.

## LICENSE

All previous commits (including this one) are licensed under GPL-3.0.
