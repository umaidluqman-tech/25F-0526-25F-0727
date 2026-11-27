; ============================================================
; consts.inc - Shared constants (screen, colours, positions, keys, physics values)
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; ---------------- shared constants --------------------------
SCREEN_W        equ 320
SCREEN_H        equ 200
VIDEO_SEG       equ 0A000h
COL_BLACK       equ 0                   ; index 0 stays black (transparent in sprites)
COL_SKY         equ 1
COL_GRASS       equ 2
COL_DIRT        equ 3
COL_PLAYER      equ 4
COL_LIFE        equ 4
COL_TIMER       equ 2
COL_BRICK       equ 5
COL_BRICK_LINE  equ 6
COL_QUESTION    equ 7
COL_BLOCK_MARK  equ 8
COL_COIN        equ 9
COL_SHELL_GREEN equ 10
COL_MUSH_STEM   equ 11
COL_HUD_TEXT    equ 12
COL_PIPE        equ 13
COL_PIPE_EDGE   equ 14
COL_STAIR       equ 15
PALETTE_COUNT   equ 23
PLAYER_W        equ 12
PLAYER_H        equ 16
BIG_PLAYER_W    equ 16
BIG_PLAYER_H    equ 24
PLAYER_START_X  equ 32
PLAYER_START_Y  equ 144                 ; feet rest on grass at row 160
GROUND_Y        equ 160
LEVEL_W         equ 960
PLAYER_MAX_X    equ LEVEL_W-BIG_PLAYER_W
GOAL_X          equ 920
COIN_Y          equ 80
PIT_LEFT        equ 160
PIT_RIGHT       equ 208
PIT2_LEFT       equ 432
PIT2_RIGHT      equ 480
PIT3_LEFT       equ 624
PIT3_RIGHT      equ 672
PIPE1_X         equ 256
PIPE2_X         equ 576
KEY_LEFT        equ 4Bh
KEY_RIGHT       equ 4Dh
KEY_UP          equ 48h
KEY_SPACE_SCAN  equ 39h
KEY_SPACE_ASCII equ 20h
KEY_ESCAPE      equ 01h
KEY_F1          equ 3Bh
KEY_F2          equ 3Ch
ENEMY_X         equ 144
ENEMY2_X        equ 360
ENEMY3_X        equ 540
ENEMY4_X        equ 700
ENEMY_Y         equ 148
ENEMY_W         equ 16
ENEMY_H         equ 12
KOOPA_X         equ 520
KOOPA_Y         equ 148
INVULN_FRAMES   equ 140              ; about two seconds at 70 frames per second
TIMER_START     equ 300
TICKS_PER_SEC   equ 18                  ; BIOS clock runs at about 18.2 ticks/sec

; 8.8 fixed-point movement values from the project physics table.
JUMP_START_SPEED    equ 0FA80h ; exact table value (signed 8.8 = -5.5 px/frame)
JUMP_CUT_SPEED      equ 0FE00h ; -2.0 px/frame after releasing jump
MAX_FALL_SPEED      equ 00400h ; 4.0 px/frame
STOMP_BOUNCE_SPEED  equ 0FD00h ; -3.0 px/frame
GOOMBA_SPEED        equ 0080h  ; 0.5 px/frame
KOOPA_SPEED         equ 00C0h  ; 0.75 px/frame
SHELL_SIDE_SPEED    equ 0300h  ; 3.0 px/frame
MUSHROOM_SPEED      equ 0100h  ; 1.0 px/frame horizontally
MUSHROOM_POP_SPEED  equ 0FE00h ; initial upward velocity: -2.0 px/frame
MUSHROOM_GRAVITY    equ 00040h ; +0.25 px/frame per frame
MUSHROOM_MAX_FALL   equ 00400h ; maximum downward speed: 4.0 px/frame
GOOMBA_PATROL_RANGE equ 24
KOOPA_PATROL_RANGE  equ 24

; Game speed: how many vertical retraces (about 70 per second) make one game frame.
; 1 = fastest (about 70 fps), 2 = about 35 fps, 3 = about 23 fps. Raise it to slow the game.
FRAME_VBLANKS     equ 2
