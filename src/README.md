# QCPP320 Course Project (2024-2)

## Table of contents

- [Overview](#overview)
- [Specifications](#specifications)
- [Installation](#installation)
- [What's included](#whats-included)
- [Submission](#submission)
- [Creators](#creators)

## Overview

This repository contains the C++ source code of a Pacman game remake by [Kofybrek](https://github.com/Kofybrek) and cloned from this [repository](https://github.com/Kofybrek/Pacman).  There's also a [video](https://www.youtube.com/watch?v=vC0d1rDmPBs) explaining how he made the game.

Read the article: [Understanding Pac-Man Ghost Behavior](https://gameinternals.com/understanding-pac-man-ghost-behavior) found on this URL (https://gameinternals.com/understanding-pac-man-ghost-behavior). This was the basis of the author in coding the behavior of the ghosts and will be very valuable in coding the solutions for this course project.
If the site is offline, view a version of the site [here](ghosts-behavior.md).

In the acticle mentioned above, Ghosts have three possible modes: Chase, Scatter, or Frightened. These ghosts follows the following phases during the game:
- Phase 1: Scatter for 7 seconds, then Chase for 20 seconds.
- Phase 2: Scatter for 7 seconds, then Chase for 20 seconds.
- Phase 3: Scatter for 5 seconds, then Chase for 20 seconds.
- Phase 4: Scatter for 5 seconds, then switch to Chase mode permanently.

Please do not remove any attibution to the author [Kofybrek](https://github.com/Kofybrek) and provide the necessary link backs.

## Specifications

Each specification, when implemented correctly, is equivalent to **25 points**.

1. Add a **secret** key which will advance the game to the next level. Use the *Esc* (escape) key on the keyboard.

2. Change the code so that the behavior of the Ghosts will be tweaked as follows:

- At Level 1, all ghosts will Scatter only
- At Level 2, Red Ghost Scatters first then chases Pacman, while the rest of the Ghosts Scatters only
- At Level 3, Red & Pink Ghosts Scatter then chases Pacman, while the rest of the Ghosts Scatters only
- At Level 4, Red, Pink, & Blue Ghosts Scatter then chases Pacman, while Orange Ghosts Scatters only
- At Level 5 and up, All Ghosts follows the default phases mentioned above.
  
3. The map contains four (4) Energizers located at specific locations.  Place two(2) additional Energizers at Level 3, Level 6, and Level 9.  Refer to this [sample run video](https://youtu.be/vF-FsYoVqp8) located at this URL (https://youtu.be/vF-FsYoVqp8).

4. At Level 12 and beyond add power-ups to the four original Energizers at the corners. 
- The Energizers at the left side of the map gets Speed Burst, which increases Pac-Man’s speed for 2 seconds.
- The Energizers at the right side of the map gets Ghost Freeze, which temporarily freezes all ghosts for 2 seconds.

## Installation

**Windows**

1. Download the Simple and Fast Multimedia Library (SFML) version 2.6.1
- Windows (64-bit) users ([GCC 13.1.0 MinGW SEH 64-bit](https://www.sfml-dev.org/files/SFML-2.6.1-windows-gcc-13.1.0-mingw-64-bit.zip))
- Extract to `C:\` so that you will see a `C:\SFML-2.6.1\` folder after.
2. Download MinGW 64-bit ([WinLibs MSVCRT 13.1.0 (64-bit)](https://github.com/brechtsanders/winlibs_mingw/releases/download/13.1.0-16.0.5-11.0.0-msvcrt-r5/winlibs-x86_64-posix-seh-gcc-13.1.0-mingw-w64msvcrt-11.0.0-r5.7z))
- Extract to `C:\` so that you will see a `C:\mingw64\` folder after.
3. Add `C:\mingw64\bin\` to the `PATH` environment variable
4. Download and install [64-bit Git for Windows](https://github.com/git-for-windows/git/releases/download/v2.43.0.windows.1/Git-2.43.0-64-bit.exe)
- Make sure to choose "Windows command prompt" in one of the choices during installation.
5. Clone the course project repository to your machine.
- Open Windows command prompt
- Change the current working directory(CWD) to where you want your workspace to be saved (for example: `D:\OOP\Projects`).
- While in this CWD, type: `git clone --branch windows https://gitlab.com/adnu-csea/oop-2024-2/course-project-2024-2.git`
- You may be asked to sign in your gitlab credentials.
- Type `cd pacman` and press Enter
6. Copy all files under `C:\SFML-2.6.1\bin` to your workspace (in the example, its `D:\OOP\Projects\pacman`)
- type `xcopy C:\SFML-2.6.1\bin\*.* .` and press Enter.
- type `dir` to see the added files(*.dll)
7. Compile and link the source codes.
- type `c:\mingw64\bin\g++ *.cpp -IC:\SFML-2.6.1\include -LC:\SFML-2.6.1\lib -o Pacman -lsfml-graphics -lsfml-window -lsfml-system`
8. Run the Pacman program
- type `Pacman` and press Enter


**Mac OS users**
1. Download the Simple and Fast Multimedia Library (SFML) version 2.6.1
- macOS Intel users ([Clang - 64-bit OS X 10.7+](https://www.sfml-dev.org/files/SFML-2.6.1-macOS-clang-64-bit.tar.gz))
- macOS M1/M2 users ([Clang - ARM64 OS X 11.0+](https://www.sfml-dev.org/files/SFML-2.6.1-macOS-clang-arm64.tar.gz))
- Extract to your preferred directory, for example: `/Users/username/OOP` so that you will see a `/Users/username/OOP/SFML-2.6.1/` folder after.
2. Install Clang
- Option 1: in Terminal, type `brew install llvm`
- Optopm 2: in Terminal, type `xcode-select --install`
3. Install Git on macOS
- in Terminal, type `brew install git`
4. Clone the course project repository to your machine.
- Open Terminal
- Change the current working directory(CWD) to where you want your workspace to be saved (for example: `/Users/username/OOP`).
- While in this CWD, type: `git clone --branch macos https://gitlab.com/adnu-csea/oop-2024-2/course-project-2024-2.git`
- You may be asked to sign in your gitlab credentials.
- Type `cd pacman-macos` and press Enter
5. Copy the contents of SFML-2.6.1 `Frameworks` folder to `/Library/Frameworks`
6. Copy the contents of SFML-2.6.1 `extlibs` folder to `/Library/Frameworks`
7. Copy the content of `lib` to /usr/local/lib and copy the content of `include` to /usr/local/include.
8. Compile and link the source codes.  Use your own path for -I and -L. 
- type `g++ *.cpp -std=c++11 -I/Users/username/OOP/SFML-2.6.1/include -L/Users/username/OOP/SFML-2.6.1/lib -o Pacman -lsfml-graphics -lsfml-window -lsfml-system`
9. Run the Pacman program
- type `./Pacman` and press Enter


## What's included

Directory structure

```text
pacman-windows/
└── Headers/
    ├── ConvertSketch.hpp
    ├── DrawMap.hpp
    ├── DrawText.hpp
    ├── Ghost.hpp
    ├── GhostManager.hpp
    ├── Global.hpp
    ├── MapCollision.hpp
    └── Pacman.hpp
├── ConvertSketch.cpp
├── DrawMap.cpp
├── DrawText.cpp
├── Ghost.cpp
├── GhostManager.cpp
├── Main.cpp
├── MapCollision.cpp
├── Pacman.cpp
└── README.md
```
## Submission

To submit your work, click `TERMINAL` type the following:
- `git checkout -b surname1_surname2`
- `git add .`
- `git commit -m "Solution 01"`
- `git push -u -f origin surname1_surname2`

For example: `git push -u -f origin Marcos_Duterte`

_Note: You are allowed to submit incremental solutions (Solution 01, Solution 02, .. n).  If you want to submit a new 
one, type the following:
- `git checkout -b surname1_surname2`
- `git add .`
- `git commit -m "Solution 02"`
- `git push -u -f origin surname1_surname2`

_I will check the latest commit submitted on or before the deadline._
## Creators

**Kofybrek**

- <https://github.com/Kofybrek/Pacman>

**Elmer**

- <https://gitlab.com/eclaveria>


Enjoy :metal:
