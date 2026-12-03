<p align="center">
  <img src="assets/readme-banner.png" alt="Pixel-art game banner" width="100%">
</p><img width="3136" height="1344" alt="readme-banner" src="https://github.com/user-attachments/assets/cf4dbf02-85de-4601-96a2-10bd5ccf05f2" />
 
COAL Project · Super Mario Engine

  A beginner-friendly 16-bit x86 Assembly platform game built with NASM for DOS and DOSBox.


CPU: x86 real mode
Assembler: NASM
Display: VGA Mode 13h
Target: DOS and DOSBox
Output: MARIO.COM

Movement, jumping, scrolling, enemies, items, score and a frame-buffered display—implemented as a modular NASM learning project.

✨ What's inside
•	A side-scrolling platform game targeting VGA Mode 13h (320 × 200 pixels).
•	A modular NASM source layout assembled into one DOS .COM program.
•	Player movement, jumping, gravity, camera scrolling and collision logic.
•	Goomba and Koopa/shell gameplay, along with blocks, coins and a mushroom power-up.
•	A title menu, pause and result screens, plus a HUD for lives, coins, score and time.
•	An off-screen frame buffer and a custom colour palette.
•	A floating +200 message when a map coin is collected or a coin question block is hit.
This is a student learning project and is still being checked against the full course specification. See Known limitations before treating it as a complete specification-compliant engine.
🧰 Built with
Component	Technology
Processor model	16-bit x86 real mode
Assembler	NASM
Display	VGA Mode 13h
Runtime	DOS / DOSBox
Output	MARIO.COM

📁 Project structure
File	Responsibility
mario.asm	Main source file; sets up the .COM origin and includes the project modules.
consts.inc	Screen, colour, control, position and physics constants.
game.inc	Startup, main loop, timer, lives, restart, win/lose flow and exit.
input.inc	Keyboard polling, control handling and jump input.
player.inc	Player movement, gravity, camera and player collision logic.
enemies.inc	Goomba, Koopa, shell movement and enemy collision outcomes.
items.inc	Question blocks, bricks, coins, mushrooms and coin-popup triggers.
draw.inc	Palette, frame buffer, playfield, object and sprite drawing.
ui.inc	Menus, HUD, number rendering, overlays and the visual +200 popup.
assets.inc	Sprite pixels, palette entries, digit font, text and level coordinate tables.
data.inc	Game-state variables and drawing scratch variables.
build.bat	Windows batch file for assembling mario.asm into MARIO.COM.

All files must remain together because mario.asm includes the .inc modules during assembly.
🚀 Build and run
Assemble the game
Open Command Prompt in the project folder and run either:
build.bat
or, if NASM is installed and available in your PATH:
nasm -f bin -w+all mario.asm -o MARIO.COM
The command should create MARIO.COM in the current folder. If NASM reports an error, check that you are in the folder containing mario.asm and that every included .inc file is present.
Run in DOSBox
Mount the project folder as drive C:. Replace the example path with the folder on your computer:
mount c C:\path\to\testingp
c:
MARIO
If you build inside DOSBox, make sure NASM.EXE is available from the mounted folder or DOSBox search path before running build.bat or the NASM command.
🎮 Controls
Key	Action
Left / Right Arrow	Move left or right
Shift + direction	Run
Up Arrow or Space	Jump
P	Pause or resume
Esc	Return to the title menu
Up / Down + Enter	Choose a title-menu option

The source also contains F1 and F2 test shortcuts for the timer-expiry and extra-life logic. They are intended for testing, not normal play.
🪙 Coin score popup
Map coins and coin question blocks use the existing coin-award logic. When Mario collects a map coin or hits a coin question block, the engine starts a short popup at that world position. The display routine draws +200, and the popup rises while it remains visible. The popup is not triggered by walking near a coin or hitting an empty block.
👥 Team learning split
The project has two complementary study areas:
•	Graphics and UI: draw.inc, ui.inc, and visual data in assets.inc.
•	Game engine: game.inc, input.inc, player.inc, enemies.inc, and items.inc.
The shared integration files are mario.asm, consts.inc, data.inc, assets.inc level tables, and build.bat. Both members should be able to explain how their work connects to the full game and should report contributions accurately.
⚠️ Known limitations
This repository describes the current source; it does not claim that every assignment requirement is implemented. The following items need further work or verification:
•	The level is built from coordinate tables and drawing procedures. The required 60 × 12 byte-coded tile map, original/working map copies, DrawMap, GetTile and ResetMap are not implemented in the current architecture.
•	Keyboard input is polled through BIOS services rather than handled by a custom keyboard interrupt routine with saved/restored vectors.
•	The game reads BIOS clock ticks rather than installing the required timer interrupt handler.
•	The score is currently stored as a 16-bit word; the specification requires a capped 32-bit score.
•	A successful NASM build does not prove runtime behavior. Test the game and its required rules in DOSBox.
🧪 Testing checklist
Before submitting changes, rebuild the .COM file and test in DOSBox:
•	Start a new game and verify the controls.
•	Test jumping, landing, camera scrolling and level boundaries.
•	Test coin collection and the +200 popup; test a coin question block separately.
•	Test mushroom growth, enemy stomp and side-contact behavior.
•	Test pause, timer expiry, life loss, game over, flag finish, restart and exit.
📜 Course project
This repository is for an EL2003 Computer Organization and Assembly Language semester project. Review the assignment specification alongside the source. List deviations honestly in the final report and explain the code you contributed during the viva.
