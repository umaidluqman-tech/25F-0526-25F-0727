; ============================================================
; assets.inc - Read-only data: palette, sprites, font, level tables, text strings
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; Platforms stay solid after question blocks become empty. Each pair is X,Y.
solid_platform_table: dw      104,96, 176,96, 208,96, 400,96, 192,48, 368,96
        dw      256,128, 272,128, 576,112, 592,112
        dw      800,144, 816,144, 816,128, 832,144, 832,128
        dw      832,112, 848,144, 848,128, 848,112, 848,96

; colours are 6 bits per channel: RGB value divided by 4
palette_table: db      COL_BLACK,  0,  0,  0   ; black
        db      COL_SKY,   23, 37, 63   ; sky blue   RGB (92,148,252)
        db      COL_GRASS,  0, 42,  0   ; grass      RGB (0,168,0)
        db      COL_DIRT,  42, 21,  0   ; dirt       RGB (168,84,0)
        db      COL_PLAYER, 63,  0,  0  ; character red
        db      COL_BRICK,  48, 16,  0  ; brick orange
        db      COL_BRICK_LINE, 18, 6, 0 ; dark brick lines
        db      COL_QUESTION, 63, 45, 0 ; question-block gold
        db      COL_BLOCK_MARK, 25, 12, 0 ; dark outline and question mark
        db      COL_COIN, 63, 55, 0    ; coin yellow
        db      COL_SHELL_GREEN, 0, 50, 0 ; Koopa green shell
        db      COL_MUSH_STEM, 63, 63, 63 ; mushroom stem and spots
        db      COL_HUD_TEXT, 63, 63, 0 ; bright HUD digits
        db      COL_PIPE,    0, 48, 0   ; pipe green
        db      COL_PIPE_EDGE, 0, 63, 0 ; bright pipe rim
        db      COL_STAIR,  48, 35, 18  ; tan stair blocks
        db      16, 54, 10, 0           ; sprite red
        db      17, 63, 47, 37          ; sprite skin
        db      18,  0, 22, 62          ; sprite blue
        db      19, 63, 63, 63          ; sprite white
        db      20, 32, 14, 0           ; sprite brown
        db      21,  0,  0,  0          ; sprite outline
        db      22, 63, 47, 0           ; sprite gold

mario_sprite:
        ; Embedded 16x24 sprite pixels, 0=transparent.
        db      0,0,0,0,16,16,16,16,16,16,0,0,0,0,0,0
        db      0,0,0,20,16,16,16,16,16,16,20,20,20,0,0,0
        db      0,0,0,16,16,16,16,16,16,16,16,16,16,0,0,0
        db      0,0,0,20,20,20,16,17,17,16,17,17,17,0,0,0
        db      0,0,0,20,20,20,20,17,17,20,17,0,0,0,0,0
        db      0,0,20,17,20,17,17,17,17,20,17,17,17,0,0,0
        db      0,0,20,17,20,17,17,17,17,20,17,17,17,0,0,0
        db      0,0,20,17,20,20,20,17,17,17,20,17,17,17,17,0
        db      0,0,20,17,22,22,17,17,17,20,20,17,17,17,17,0
        db      0,0,20,20,17,17,17,17,17,20,20,20,20,0,0,0
        db      0,0,0,0,17,17,17,17,17,17,17,17,17,0,0,0
        db      0,0,0,0,17,17,17,17,17,17,17,17,0,0,0,0
        db      0,0,0,16,16,0,0,16,16,16,0,0,0,0,0,0
        db      0,0,0,16,16,18,0,16,16,20,0,0,0,0,0,0
        db      0,0,16,16,16,18,0,16,16,0,16,16,16,0,0,0
        db      0,20,16,16,16,18,18,0,0,18,16,16,16,20,17,0
        db      0,16,16,16,16,18,18,18,18,0,16,16,16,16,16,0
        db      0,17,17,16,0,17,17,18,18,17,0,16,16,17,17,0
        db      0,17,17,16,18,17,17,18,18,17,18,16,17,17,17,0
        db      0,17,17,17,0,18,18,18,18,18,18,17,17,17,17,0
        db      0,17,17,17,18,18,18,18,18,18,18,17,17,17,17,0
        db      0,0,17,18,18,18,18,18,18,18,18,18,17,0,0,0
        db      0,0,0,18,18,18,18,0,18,18,18,18,18,0,0,0
        db      0,0,0,18,18,18,18,0,0,18,18,18,0,0,0,0
mushroom_sprite:
        ; 16x16 transparent red-cap mushroom: 16=red, 17=cream,
        ; 19=white spots, 21=dark outline, 0=transparent.
        db      0,0,0,0,0,21,21,21,21,21,0,0,0,0,0,0
        db      0,0,0,21,21,16,16,16,16,16,16,21,21,0,0,0
        db      0,0,21,16,16,16,16,19,19,16,16,16,16,21,0,0
        db      0,21,16,16,19,19,19,16,16,19,19,19,16,16,21,0
        db      21,16,16,16,19,19,19,16,16,19,19,19,16,16,16,21
        db      21,16,16,16,16,16,16,16,16,16,16,16,16,16,16,21
        db      21,16,16,16,16,16,16,16,16,16,16,16,16,16,16,21
        db      0,21,16,16,16,16,16,16,16,16,16,16,16,16,21,0
        db      0,0,21,21,21,21,21,21,21,21,21,21,21,21,0,0
        db      0,0,0,21,17,17,17,17,17,17,17,17,21,0,0,0
        db      0,0,0,21,17,17,17,17,17,17,17,17,21,0,0,0
        db      0,0,0,21,17,17,17,17,17,17,17,17,21,0,0,0
        db      0,0,0,21,17,17,21,17,17,21,17,17,21,0,0,0
        db      0,0,0,21,17,17,17,17,17,17,17,17,21,0,0,0
        db      0,0,0,21,21,17,17,17,17,17,17,21,21,0,0,0
        db      0,0,0,0,21,21,21,21,21,21,21,21,0,0,0,0
goomba_min_table: dw      ENEMY_X-GOOMBA_PATROL_RANGE, ENEMY2_X-GOOMBA_PATROL_RANGE
        dw      ENEMY3_X-GOOMBA_PATROL_RANGE, ENEMY4_X-GOOMBA_PATROL_RANGE
goomba_max_table: dw      ENEMY_X+GOOMBA_PATROL_RANGE, ENEMY2_X+GOOMBA_PATROL_RANGE
        dw      ENEMY3_X+GOOMBA_PATROL_RANGE, ENEMY4_X+GOOMBA_PATROL_RANGE
digit_font: db      7,5,5,5,7       ; 0
        db      2,6,2,2,7       ; 1
        db      7,1,7,4,7       ; 2
        db      7,1,7,1,7       ; 3
        db      5,5,7,1,1       ; 4
        db      7,4,7,1,7       ; 5
        db      7,4,7,5,7       ; 6
        db      7,1,2,2,2       ; 7
        db      7,5,7,5,7       ; 8
        db      7,5,7,1,7       ; 9
title_start_text: db      13,10,'       MARIO PLATFORM GAME',13,10,13,10
        db      '       > START',13,10,'         EXIT',13,10,13,10
        db      '   UP/DOWN SELECT  ENTER CHOOSE','$'
title_exit_text: db      13,10,'       MARIO PLATFORM GAME',13,10,13,10
        db      '         START',13,10,'       > EXIT',13,10,13,10
        db      '   UP/DOWN SELECT  ENTER CHOOSE','$'
; Four ascending stair columns at the end of the level.
stair_xy_table: dw      800,144
        dw      816,144, 816,128
        dw      832,144, 832,128, 832,112
        dw      848,144, 848,128, 848,112, 848,96

; ---------------- level tables (world pixels) ----------------
; Eight regular bricks form two groups of three plus two more blocks.
brick_x_table: dw      160, 192, 224, 320, 336, 352, 480, 496

; Ten free coins; some are placed over pits or high above the ground.
coin_x_table: dw      272, 288, 304, 440, 456, 472, 624, 640, 656, 720

coin_y_table: dw      80, 80, 80, 80, 80, 80, 80, 80, 80, 80
; Blue-screen title and result text. End labels provide exact BIOS string lengths.
title_banner: db 'S U P E R   M A R I O'
title_banner_end:
title_subtitle: db 'ASSEMBLY LANGUAGE PLATFORM GAME'
title_subtitle_end:
title_start_selected: db '>   START GAME   <'
title_start_selected_end:
title_start_normal: db '    START GAME    '
title_start_normal_end:
title_exit_selected: db '>      EXIT      <'
title_exit_selected_end:
title_exit_normal: db '       EXIT       '
title_exit_normal_end:
title_menu_hint: db 'UP/DOWN: SELECT   ENTER: CONFIRM'
title_menu_hint_end:
title_controls: db 'ARROWS MOVE   SHIFT RUN   SPACE JUMP   P PAUSE'
title_controls_end:
title_grass: times 80 db 0DBh
title_grass_end:
title_dirt: times 80 db 0B1h
title_dirt_end:
victory_heading: db 'L E V E L   C O M P L E T E !'
victory_heading_end:
victory_subheading: db 'S C O R E B O A R D'
victory_subheading_end:
victory_divider: times 42 db 0C4h
victory_divider_end:
victory_score_label: db 'FINAL SCORE:'
victory_score_label_end:
victory_coins_label: db 'COINS COLLECTED:'
victory_coins_label_end:
victory_lives_label: db 'LIVES REMAINING:'
victory_lives_label_end:
victory_time_label: db 'TIME REMAINING:'
victory_time_label_end:
victory_rank_gold: db 'RANK: GOLD'
victory_rank_gold_end:
victory_rank_silver: db 'RANK: SILVER'
victory_rank_silver_end:
victory_rank_bronze: db 'RANK: BRONZE'
victory_rank_bronze_end:
victory_prompt: db 'PRESS ENTER TO RETURN TO MENU'
victory_prompt_end:
gameover_heading: db 'GAME OVER'
gameover_heading_end:
gameover_subheading: db 'FINAL SCOREBOARD'
gameover_subheading_end:
gameover_divider: times 40 db 0C4h
gameover_divider_end:
gameover_score_label: db 'FINAL SCORE:'
gameover_score_label_end:
gameover_coins_label: db 'COINS COLLECTED:'
gameover_coins_label_end:
gameover_lives_label: db 'LIVES REMAINING:'
gameover_lives_label_end:
gameover_rank_gold: db 'RANK: GOLD CHAMPION'
gameover_rank_gold_end:
gameover_rank_silver: db 'RANK: SILVER STAR'
gameover_rank_silver_end:
gameover_rank_bronze: db 'RANK: BRONZE RUNNER'
gameover_rank_bronze_end:
gameover_prompt: db 'PRESS ENTER TO PLAY AGAIN  |  ESC TO EXIT'
gameover_prompt_end:
