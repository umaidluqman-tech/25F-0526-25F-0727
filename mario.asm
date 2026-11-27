; ============================================================
; mario.asm - Main NASM source (entry point and file list)
; Build : nasm -f bin mario.asm -o MARIO.COM   (or run build.bat)
; Run   : in DOSBox type MARIO; Esc returns to the title menu
;
; File map (all files must stay in the same folder):
;   consts.inc  - shared constants (screen, colours, positions, keys, physics)
;   game.inc    - entry point, main loop, reset/restart, lives, timer, flag, exit
;   input.inc   - keyboard reading, jump trigger and jump-hold detection
;   player.inc  - Mario movement, landing, pits, camera, damage
;   enemies.inc - Goombas, Koopa, kicked shell, enemy collisions
;   items.inc   - question blocks, bricks, coins, mushroom
;   draw.inc    - frame buffer, palette, background, tile and sprite drawing
;   ui.inc      - title menu, HUD, text/number output, overlays, end screens
;   assets.inc  - read-only data: palette, sprites, font, level tables, text
;   data.inc    - game variables (must stay last)
; ============================================================
        cpu 186
        org 100h

%include "consts.inc"

; DOS .COM execution begins immediately after the 100h-byte header.
        jmp     start

%include "game.inc"
%include "input.inc"
%include "player.inc"
%include "enemies.inc"
%include "items.inc"
%include "draw.inc"
%include "ui.inc"
%include "assets.inc"
; data.inc is last on purpose: it holds the variables and the final buffer.
%include "data.inc"
