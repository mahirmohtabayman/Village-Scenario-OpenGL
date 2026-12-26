<h1 align="center">🌾 Village Scenario: OpenGL 2D Animation</h1>

<p align="center">
  An animated 2D Bangladeshi village scene made with <b>C++</b>, <b>OpenGL</b> and <b>GLUT</b>.<br>
  It runs through dawn, day, evening and night, with rain, lightning, moving boats and sound.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C%2B%2B-blue.svg" alt="C++">
  <img src="https://img.shields.io/badge/graphics-OpenGL-green.svg" alt="OpenGL">
  <img src="https://img.shields.io/badge/toolkit-GLUT-orange.svg" alt="GLUT">
  <img src="https://img.shields.io/badge/platform-Windows-lightgrey.svg" alt="Windows">
</p>

<p align="center">
  <img src="screenshots/demo.gif" alt="Village Scenario demo" width="640">
</p>

---

## 📖 About

This is our group project for the **Computer Graphics** course at **AIUB (Fall 2026-27)**.

The scene is a riverside village with hills, fields, houses, palm trees, a shop, a Ferris wheel, a windmill and boats on the river. The time of day changes by itself, and the sky, the light, the water reflection and the sound change with it. You can start rain with the mouse and change the speed with the keyboard.

All shapes are drawn by hand with basic OpenGL primitives (`GL_POLYGON`, `GL_QUADS`, `GL_TRIANGLES`, `GL_LINES`). Movement comes from `glTranslatef`, `glPushMatrix`/`glPopMatrix` and `glutTimerFunc`.

---

## 📸 Screenshots

| 🌅 Dawn (Bhor) | ☀️ Day (Din) |
|:---:|:---:|
| <img src="screenshots/bhor.png" width="400"> | <img src="screenshots/din.png" width="400"> |
| **🌇 Evening (Shondhya)** | **🌙 Night (Rat)** |
| <img src="screenshots/shondhya.png" width="400"> | <img src="screenshots/rat.png" width="400"> |
| **🌧️ Rain (Day)** | **⚡ Rain and Lightning (Night)** |
| <img src="screenshots/bristi.png" width="400"> | <img src="screenshots/bijli.png" width="400"> |

---

## ✨ Features

- **Day–night cycle:** Dawn (12 s), then Day (15 s), then Night (12 s), then back to Dawn.
- **Sun and moon:** the sun rises in the east and sets in the west. After sunset the moon rises and the stars come out.
- **Smooth sky colours:** the sky slowly changes from night blue to dawn orange, sky blue, evening red and back to night.
- **Water reflection:** the sun or moon shines on the river.
- **Rain:** rain clouds, falling raindrops, and trees that sway in the wind.
- **Lightning:** lightning flashes at night while it rains.
- **Animations:** 4 boats, clouds, birds, river waves, a windmill and a Ferris wheel.
- **Night lights:** house windows light up at night.
- **Sound:** birds at dawn, the river during the day, night sounds, and rain.

---

## 🎮 Controls

| Input | Action |
|---|---|
| 🖱️ **Left click** | Start rain |
| 🖱️ **Right click** | Stop rain |
| ⬆️ **Up arrow** | Double speed |
| ⬇️ **Down arrow** | Normal speed |

---

## 🛠️ How to Run

Follow these steps once and the project will run on your computer.

### Step 1: Install Code::Blocks
Download and install **Code::Blocks with MinGW** (the installer whose name ends in `mingw-setup.exe`) from the [Code::Blocks download page](https://www.codeblocks.org/downloads/binaries/).

### Step 2: Set up GLUT
Download the GLUT files (`glut.h`, `glut32.lib`, `glut32.dll`), for example from a "GLUT for Windows / glut-3.7.6-bin" package. Then copy them like this:

| File | Copy to |
|---|---|
| `glut.h` | `C:\Program Files\CodeBlocks\MinGW\include\GL\` |
| `glut32.lib` | `C:\Program Files\CodeBlocks\MinGW\lib\` |
| `glut32.dll` | `C:\Windows\SysWOW64\` (64-bit Windows) or `C:\Windows\System32\` (32-bit Windows) |

> If Code::Blocks is installed somewhere else, use that folder instead of `C:\Program Files\CodeBlocks`.

### Step 3: Download this project
Click the green **Code** button at the top of this page, then **Download ZIP**, and unzip it.
Then unzip **`sounds.zip`** in the same folder, so the 4 `.wav` files (`pakhi.wav`, `nodi.wav`, `rat.wav`, `bristi.wav`) sit next to `main.cpp`. The sounds were made smaller (mono, 8-bit) so they fit on GitHub.
Or, with Git:
```bash
git clone https://github.com/<your-username>/Village-Scenario-OpenGL.git
```

### Step 4: Fix the sound paths
In `main.cpp`, find the `sound()` function. It has 4 `PlaySound(...)` lines with full paths from our computer, like this:
```cpp
PlaySound("D:\\AIUB\\FALL 26-27\\COMPUTER GRAPHICS\\project\\Graphics_Project\\bristi.wav", ...);
```
Change each path to the folder where you unzipped the project, for example:
```cpp
PlaySound("C:\\Users\\YourName\\Downloads\\Village-Scenario-OpenGL\\bristi.wav", ...);
```
Do the same for `rat.wav`, `pakhi.wav` and `nodi.wav`. Use double backslashes `\\` in the path.
If you skip this step, the animation still runs, just with no sound.

### Step 5: Open and run
1. Double-click **`Graphics_Project.cbp`**. It opens in Code::Blocks.
2. Press **F9** (Build and run).
3. The village window opens. Use the mouse and the arrow keys (see [Controls](#-controls)).

### ❓ Common problems

| Problem | Fix |
|---|---|
| `GL/glut.h: No such file or directory` | `glut.h` is not in `MinGW\include\GL\`. Do Step 2 again. |
| `undefined reference to glutInit...` | Go to **Project → Build options → Linker settings** and add `glut32`, `opengl32`, `glu32`. |
| `undefined reference to PlaySound` | In the same Linker settings, add `winmm`. |
| `glut32.dll was not found` when running | Copy `glut32.dll` into the `SysWOW64` (or `System32`) folder, or next to the `.exe` in `bin\Debug\`. |
| No sound | Unzip `sounds.zip` (Step 3) and check the paths in Step 4. |

---

## 📂 Project Structure

```
Village-Scenario-OpenGL/
├── main.cpp               # full source code
├── Graphics_Project.cbp   # Code::Blocks project file
├── sounds.zip             # pakhi.wav, nodi.wav, rat.wav, bristi.wav
├── screenshots/           # images and demo GIF used in this README
└── README.md
```

---

## 👥 Team Members

| Member | Contribution |
|---|---|
| **Mahir Mohtab Ayman** | Sun rise/set transition, sky colours, hills, dirt road, houses, sound, keyboard and mouse controls |
| **Md Zahidul Islam** | Global variables, animation update, stars, moon, scene switching (Dawn → Day → Night) and `main()` |
| **Pallobi Roy** | White clouds, rain clouds, lightning, birds, raindrops |
| **Shohanul Islam Shapath** | Fields, trees, palm trees, Ferris wheel, fence, haystacks, bushes, windmill |
| **Yasir Zaman Tasfin** | Shop, river, river waves, water reflection, ghat, boats, people |

---

## 📚 OpenGL Functions Used

`glBegin` · `glEnd` · `glVertex2f` · `glColor3f` · `glClear` · `glClearColor` · `glPushMatrix` · `glPopMatrix` · `glTranslatef` · `glEnable` · `glDisable` · `glLightModelfv` · `glFlush` · `glutInit` · `glutInitDisplayMode` · `glutInitWindowSize` · `glutInitWindowPosition` · `glutCreateWindow` · `glutDisplayFunc` · `glutTimerFunc` · `glutPostRedisplay` · `glutMouseFunc` · `glutSpecialFunc` · `glutSwapBuffers` · `glutMainLoop` · `PlaySound`

---

<p align="center">Made with ❤️ for the Computer Graphics course, AIUB</p>
