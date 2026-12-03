; ============================================================
; draw.inc - Graphics: frame buffer, palette, background, tiles and sprites
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; ------------------------------------------------------------
; Procedure : FillRect
; Purpose   : Fill a rectangle in the segment held in ES
; Inputs    : pushed in this order: x, y, w, h, colour (words)
;             [bp+12]=x  [bp+10]=y  [bp+8]=w  [bp+6]=h  [bp+4]=colour
; Outputs   : none
; Registers : all preserved
; Note      : no clipping; the caller must keep the rectangle on screen
; ------------------------------------------------------------
FillRect:
        push    bp
        mov     bp, sp
        push    ax
        push    bx
        push    cx
        push    dx
        push    di
        ; Clip negative screen X by trimming the left side of the rectangle.
        mov     ax, [bp+12]             ; X coordinate
        test    ax, 8000h
        jz      .check_right_edge
        neg     ax                      ; AX = pixels hidden to the left
        cmp     ax, [bp+8]
        jae     .done
        sub     [bp+8], ax              ; trim hidden columns
        mov     word [bp+12], 0
.check_right_edge:
        mov     ax, [bp+12]
        cmp     ax, SCREEN_W
        jae     .done
        mov     dx, SCREEN_W
        sub     dx, ax                  ; maximum visible width
        cmp     [bp+8], dx
        jbe     .clip_vertical
        mov     [bp+8], dx
.clip_vertical:
        mov     ax, [bp+10]             ; Y coordinate
        cmp     ax, SCREEN_H
        jae     .done
        mov     dx, SCREEN_H
        sub     dx, ax                  ; maximum visible height
        cmp     [bp+6], dx
        jbe     .dimensions_ready
        mov     [bp+6], dx
.dimensions_ready:
        mov     bx, [bp+6]              ; BX = rows left to draw (h)
        test    bx, bx                  ; nothing to do when h = 0
        jz      .done
        cmp     word [bp+8], 0          ; nothing to draw when width = 0
        je      .done
        ; offset = y*320 + x = (y shifted left 8) + (y shifted left 6) + x
        mov     di, [bp+10]             ; DI = y
        mov     ax, di                  ; AX = y
        shl     di, 8                   ; DI = y * 256
        shl     ax, 6                   ; AX = y * 64
        add     di, ax                  ; DI = y * 320
        add     di, [bp+12]             ; DI = y * 320 + x
        mov     al, [bp+4]              ; AL = colour byte to store
        cld                             ; STOSB must move DI forward
.row:
        mov     cx, [bp+8]              ; CX = width in pixels
        push    di                      ; remember the start of this row
        rep     stosb                   ; write AL to ES:[DI], CX times
        pop     di                      ; back to the start of the row
        add     di, SCREEN_W            ; move down one screen row (320 bytes)
        dec     bx                      ; one row finished
        jnz     .row
.done:
        pop     di
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        pop     bp
        ret     10                      ; remove the 5 pushed words (10 bytes)

; ------------------------------------------------------------
; Procedure : SetPalette
; Purpose   : Load every colour of palette_table into the VGA DAC
; Inputs    : none (reads palette_table, PALETTE_COUNT entries)
; Outputs   : none
; Registers : all preserved (flags are saved too)
; Table     : each entry is 4 bytes: index, red, green, blue (0..63)
; ------------------------------------------------------------
SetPalette:
        pushf                           ; keep the caller's flags (CLD changes DF)
        push    ax
        push    cx
        push    dx
        push    si
        cld                             ; LODSB must move SI forward
        mov     si, palette_table       ; DS:SI -> first entry (DS = CS in a .COM)
        mov     cx, PALETTE_COUNT       ; number of colours to load
.next_colour:
        mov     dx, 3C8h                ; DAC write-index port
        lodsb                           ; AL = colour index
        out     dx, al                  ; choose which colour we are changing
        inc     dx                      ; DX = 3C9h, the DAC data port
        lodsb                           ; AL = red   (6 bits)
        out     dx, al
        lodsb                           ; AL = green (6 bits)
        out     dx, al
        lodsb                           ; AL = blue  (6 bits)
        out     dx, al
        loop    .next_colour            ; CX = CX - 1, repeat until zero
        pop     si
        pop     dx
        pop     cx
        pop     ax
        popf
        ret

; ------------------------------------------------------------
; Procedure : ShowFrame
; Purpose   : Copy the completed hidden frame to VGA video memory
; ------------------------------------------------------------
ShowFrame:
        push    ds
        push    es
        push    si
        push    di
        push    cx
        mov     ax, [fb_seg]            ; DS:SI points at hidden frame
        mov     ds, ax
        mov     ax, VIDEO_SEG           ; ES:DI points at visible VGA screen
        mov     es, ax
        xor     si, si
        xor     di, di
        mov     cx, 32000               ; 32,000 words = 64,000 pixels
        cld
        rep     movsw
        pop     cx
        pop     di
        pop     si
        pop     es                      ; restore ES to the hidden frame segment
        pop     ds
        ret

; ------------------------------------------------------------
; Procedure : WaitVBlank
; Purpose   : Wait for the VGA vertical retrace before presenting a frame
; ------------------------------------------------------------
WaitVBlank:
        push    cx
        mov     cx, FRAME_VBLANKS       ; retraces to wait for before the next frame
.next_retrace:
        mov     dx, 3DAh                ; VGA status register
.wait_end:
        in      al, dx
        test    al, 08h
        jnz     .wait_end               ; wait until current retrace ends
.wait_start:
        in      al, dx
        test    al, 08h
        jz      .wait_start             ; wait for the next retrace to begin
        loop    .next_retrace
        pop     cx
        ret

; ------------------------------------------------------------
; Procedure : DrawBackground
; Purpose   : Draw the background using the original FillRect routine
; Inputs    : none
; Outputs   : background drawn in Mode 13h video memory
; ------------------------------------------------------------
DrawBackground:
        ; Sky, fixed HUD strip, grass and soil.
        push    0
        push    16
        push    320
        push    144
        push    COL_SKY
        call    FillRect
        push    0
        push    0
        push    320
        push    16
        push    COL_BLACK
        call    FillRect
        push    0
        push    160
        push    320
        push    4
        push    COL_GRASS
        call    FillRect
        push    0
        push    164
        push    320
        push    28
        push    COL_DIRT
        call    FillRect

        ; Repaint all gaps after the ground has been drawn.
        mov     ax, PIT_LEFT
        mov     bx, PIT_RIGHT
        call    DrawPit
        mov     ax, PIT2_LEFT
        mov     bx, PIT2_RIGHT
        call    DrawPit
        mov     ax, PIT3_LEFT
        mov     bx, PIT3_RIGHT
        call    DrawPit
        push    0
        push    192
        push    320
        push    8
        push    COL_BLACK
        call    FillRect

        call    DrawBlocks
        call    DrawPipes
        call    DrawStairs
        call    DrawMushroom
        call    DrawGoomba
        call    DrawGoal
        call    DrawKoopa
        call    DrawScorePopup
        ret

; Input AX=pit left, BX=pit right in world pixels. Draw only visible ground gap.
DrawPit:
        mov     [pit_draw_left], ax
        mov     [pit_draw_right], bx
        mov     ax, [pit_draw_right]
        cmp     ax, [camera_x]
        ja      .right_is_visible
        ret
.right_is_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [pit_draw_left], ax
        jb      .pit_overlaps_view
        ret
.pit_overlaps_view:
        mov     ax, [pit_draw_left]
        cmp     ax, [camera_x]
        jae     .left_clipped
        xor     ax, ax
        jmp     .left_ready
.left_clipped:
        sub     ax, [camera_x]
.left_ready:
        mov     bx, [pit_draw_right]
        sub     bx, [camera_x]
        cmp     bx, SCREEN_W
        jbe     .right_clipped
        mov     bx, SCREEN_W
.right_clipped:
        sub     bx, ax
        jle     .done
        push    ax
        push    160
        push    bx
        push    32
        push    COL_SKY
        call    FillRect
.done:
        ret

DrawPipes:
        mov     ax, PIPE1_X
        mov     bx, 128                  ; 2 tiles high
        call    DrawOnePipe
        mov     ax, PIPE2_X
        mov     bx, 112                  ; 3 tiles high
        call    DrawOnePipe
        ret

; Input AX=world X and BX=top Y. Pipes are 2 tiles wide.
DrawOnePipe:
        mov     [pipe_x], ax
        mov     [pipe_top_y], bx
        mov     ax, [pipe_x]
        cmp     ax, [camera_x]
        jae     .left_visible
        ret
.left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [pipe_x], ax
        jb      .right_visible
        ret
.right_visible:
        mov     ax, [pipe_x]
        sub     ax, [camera_x]
        mov     [screen_x], ax
        mov     ax, GROUND_Y
        sub     ax, [pipe_top_y]
        push    word [screen_x]
        push    word [pipe_top_y]
        push    32
        push    ax
        push    COL_PIPE
        call    FillRect
        push    word [screen_x]
        push    word [pipe_top_y]
        push    32
        push    6
        push    COL_PIPE_EDGE
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 4
        mov     bx, [pipe_top_y]
        add     bx, 6
        mov     cx, GROUND_Y
        sub     cx, bx
        push    ax
        push    bx
        push    4
        push    cx
        push    COL_MUSH_STEM
        call    FillRect
        ret

DrawStairs:
        mov     si, stair_xy_table
        mov     byte [stair_loop_count], 10
.draw_next_stair:
        mov     ax, [si]
        mov     [tile_x], ax
        mov     ax, [si+2]
        mov     [tile_y], ax
        call    DrawStairBlock
        add     si, 4
        dec     byte [stair_loop_count]
        jnz     .draw_next_stair
        ret

; Draw one tan 16x16 stair tile at tile_x/tile_y.
DrawStairBlock:
        mov     ax, [tile_x]
        add     ax, 16
        cmp     ax, [camera_x]
        ja      .left_visible
        ret
.left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [tile_x], ax
        jb      .right_visible
        ret
.right_visible:
        mov     ax, [tile_x]
        sub     ax, [camera_x]
        mov     [tile_x], ax
        push    word [tile_x]
        push    word [tile_y]
        push    16
        push    16
        push    COL_STAIR
        call    FillRect
        push    word [tile_x]
        push    word [tile_y]
        push    16
        push    2
        push    COL_QUESTION
        call    FillRect
        ret

DrawGoal:
        mov     ax, GOAL_X+4
        cmp     ax, [camera_x]
        ja      .goal_left_visible
        ret
.goal_left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     ax, GOAL_X
        ja      .goal_right_visible
        ret
.goal_right_visible:
        mov     ax, GOAL_X
        sub     ax, [camera_x]
        mov     [screen_x], ax
        ; Pole and waving flag are simple rectangles for the beginner project.
        push    word [screen_x]
        push    24
        push    4
        push    136
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 4
        push    ax
        push    28
        push    28
        push    14
        push    COL_LIFE
        call    FillRect
        ret
.off_screen:
        ret

; ------------------------------------------------------------
; Procedure : DrawBlocks
; Purpose   : Draw simple platform bricks, question blocks and coins
; ------------------------------------------------------------
DrawBlocks:
        ; Draw all question blocks. Empty ones remain visible and solid.
        mov     word [tile_x], 104
        mov     word [tile_y], 96
        mov     bl, 1
        call    DrawScoringQuestion
        mov     word [tile_x], 176
        mov     word [tile_y], 96
        mov     bl, 2
        call    DrawScoringQuestion
        mov     word [tile_x], 208
        mov     word [tile_y], 96
        mov     bl, 4
        call    DrawScoringQuestion
        mov     word [tile_x], 400
        mov     word [tile_y], 96
        mov     bl, 8
        call    DrawScoringQuestion
        mov     word [tile_x], 192
        mov     word [tile_y], 48
        mov     bl, 16
        call    DrawScoringQuestion
        mov     word [tile_x], 368
        mov     word [tile_y], 96
        mov     bl, 32
        call    DrawScoringQuestion

        ; Draw the eight breakable bricks from the simple X-coordinate table.
        mov     si, brick_x_table
        mov     byte [brick_draw_mask], 1
        mov     byte [brick_loop_count], 8
.draw_brick:
        mov     ax, [si]
        mov     [tile_x], ax
        mov     word [tile_y], 96
        mov     bl, [brick_draw_mask]
        call    DrawBreakableBrick
        add     si, 2
        shl     byte [brick_draw_mask], 1
        dec     byte [brick_loop_count]
        jnz     .draw_brick

        ; Draw the ten free coins; the flag bit makes collected coins disappear.
        mov     si, coin_x_table
        mov     di, coin_y_table
        mov     word [coin_draw_mask], 1
        mov     byte [coin_loop_count], 10
.draw_coin:
        mov     ax, [coin_flags]
        mov     bx, [coin_draw_mask]
        test    ax, bx
        jz      .next_coin
        mov     ax, [si]
        mov     [tile_x], ax
        mov     ax, [di]
        mov     [tile_y], ax
        call    DrawCoin
.next_coin:
        add     si, 2
        add     di, 2
        shl     word [coin_draw_mask], 1
        dec     byte [coin_loop_count]
        jnz     .draw_coin

        ; Brief coin sprite rising from a coin question block after a hit.
        cmp     byte [coin_pop_frames], 0
        je      .done
        mov     ax, [coin_pop_x]
        mov     [tile_x], ax
        mov     ax, [coin_pop_y]
        mov     [tile_y], ax
        call    DrawCoin
.done:
        ret

DrawBrick:
        mov     ax, [tile_x]
        add     ax, 16
        cmp     ax, [camera_x]
        ja      .brick_left_visible
        ret
.brick_left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [tile_x], ax
        jb      .brick_right_visible
        ret
.brick_right_visible:
        mov     ax, [tile_x]
        sub     ax, [camera_x]
        mov     [tile_x], ax
        push    word [tile_x]
        push    word [tile_y]
        push    16
        push    16
        push    COL_BRICK
        call    FillRect

        ; Dark lines divide the tile into a simple brick pattern.
        mov     ax, [tile_y]
        add     ax, 7
        push    word [tile_x]
        push    ax
        push    16
        push    2
        push    COL_BRICK_LINE
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 7
        push    ax
        push    word [tile_y]
        push    2
        push    7
        push    COL_BRICK_LINE
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 3
        mov     bx, [tile_y]
        add     bx, 9
        push    ax
        push    bx
        push    2
        push    7
        push    COL_BRICK_LINE
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 11
        push    ax
        push    bx
        push    2
        push    7
        push    COL_BRICK_LINE
        call    FillRect
        ret

.off_screen:
        ret

; Draw one gold question block at tile_x, tile_y.
DrawQuestion:
        mov     ax, [tile_x]
        add     ax, 16
        cmp     ax, [camera_x]
        ja      .question_left_visible
        ret
.question_left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [tile_x], ax
        jb      .question_right_visible
        ret
.question_right_visible:
        mov     ax, [tile_x]
        sub     ax, [camera_x]
        mov     [tile_x], ax
        ; Dark border, then smaller gold center.
        push    word [tile_x]
        push    word [tile_y]
        push    16
        push    16
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 2
        mov     bx, [tile_y]
        add     bx, 2
        push    ax
        push    bx
        push    12
        push    12
        push    COL_QUESTION
        call    FillRect

        ; Four small rectangles make a readable question-mark shape.
        mov     ax, [tile_x]
        add     ax, 6
        mov     bx, [tile_y]
        add     bx, 4
        push    ax
        push    bx
        push    5
        push    2
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 9
        mov     bx, [tile_y]
        add     bx, 6
        push    ax
        push    bx
        push    2
        push    3
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 6
        mov     bx, [tile_y]
        add     bx, 9
        push    ax
        push    bx
        push    4
        push    2
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 7
        mov     bx, [tile_y]
        add     bx, 12
        push    ax
        push    bx
        push    2
        push    2
        push    COL_BLOCK_MARK
        call    FillRect
        ret

.off_screen:
        ret

; Draw the grey/brown tile left behind after a question block is used.
DrawEmptyBlock:
        mov     ax, [tile_x]
        add     ax, 16
        cmp     ax, [camera_x]
        ja      .left_visible
        ret
.left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [tile_x], ax
        jb      .right_visible
        ret
.right_visible:
        mov     ax, [tile_x]
        sub     ax, [camera_x]
        mov     [tile_x], ax
        push    word [tile_x]
        push    word [tile_y]
        push    16
        push    16
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 2
        mov     bx, [tile_y]
        add     bx, 2
        push    ax
        push    bx
        push    12
        push    12
        push    COL_BRICK_LINE
        call    FillRect
        ret

; Input BL is a block's reward bit. Used blocks draw as solid empty blocks.
DrawScoringQuestion:
        mov     al, [reward_flags]
        test    al, bl
        jz      .draw_empty
        call    DrawQuestion
        ret
.draw_empty:
        call    DrawEmptyBlock
        ret

DrawBreakableBrick:
        mov     al, [brick_flags]
        test    al, bl
        jz      .done
        call    DrawBrick
.done:
        ret

; Draw a simple 8x14 gold coin at tile_x, tile_y.
DrawCoin:
        mov     ax, [tile_x]
        add     ax, 8
        cmp     ax, [camera_x]
        ja      .coin_left_visible
        ret
.coin_left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W
        cmp     [tile_x], ax
        jb      .coin_right_visible
        ret
.coin_right_visible:
        mov     ax, [tile_x]
        sub     ax, [camera_x]
        mov     [tile_x], ax
        mov     ax, [tile_x]
        add     ax, 3
        mov     bx, [tile_y]
        push    ax
        push    bx
        push    8
        push    14
        push    COL_COIN
        call    FillRect
        mov     ax, [tile_x]
        add     ax, 5
        mov     bx, [tile_y]
        add     bx, 2
        push    ax
        push    bx
        push    4
        push    10
        push    COL_QUESTION
        call    FillRect
        ret

.off_screen:
        ret

; Draw a 16x16 red-cap mushroom when its whole sprite is on screen.
DrawMushroom:
        cmp     byte [mushroom_active], 0
        je      .done
        mov     ax, [mushroom_x]
        cmp     ax, [camera_x]
        jae     .left_visible
        ret
.left_visible:
        mov     ax, [camera_x]
        add     ax, SCREEN_W-16
        cmp     [mushroom_x], ax
        jb      .right_visible
        ret
.right_visible:
        mov     ax, [mushroom_x]
        sub     ax, [camera_x]
        mov     [screen_x], ax
        mov     ax, [mushroom_y]
        mov     [mushroom_screen_y], ax
        call    DrawMushroomSprite
        ret
.done:
        ret

; Blit the transparent 16x16 mushroom image into the hidden frame buffer.
DrawMushroomSprite:
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        mov     ax, [mushroom_screen_y]
        mov     bx, SCREEN_W
        mul     bx
        add     ax, [screen_x]
        mov     di, ax
        mov     si, mushroom_sprite
        mov     cx, 16
.row:
        push    cx
        mov     cx, 16
.pixel:
        mov     al, [si]
        inc     si
        test    al, al
        jz      .transparent
        mov     [es:di], al
.transparent:
        inc     di
        loop    .pixel
        add     di, SCREEN_W-16
        pop     cx
        loop    .row
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret

; Input AX=world X, CL=enemy active bit.
DrawOneGoomba:
        mov     [check_enemy_x], ax
        mov     [check_enemy_mask], cl
        mov     al, [goomba_flags]
        test    al, cl
        jnz     .goomba_alive
        ret
.goomba_alive:
        mov     ax, [check_enemy_x]
        cmp     ax, [camera_x]
        jae     .goomba_left_visible
        ret                             ; do not draw a partially clipped sprite
.goomba_left_visible:
        add     ax, ENEMY_W
        mov     bx, [camera_x]
        add     bx, SCREEN_W
        cmp     ax, bx
        jb      .goomba_right_visible
        ret
.goomba_right_visible:
        mov     ax, [check_enemy_x]
        sub     ax, [camera_x]
        mov     [screen_x], ax
        ; Dark outline and brown body.
        push    word [screen_x]
        push    ENEMY_Y
        push    ENEMY_W
        push    ENEMY_H
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 3
        push    ax
        push    ENEMY_Y
        push    10
        push    8
        push    COL_BRICK
        call    FillRect
        ; Two light eyes with dark pupils.
        mov     ax, [screen_x]
        add     ax, 4
        push    ax
        push    ENEMY_Y+3
        push    3
        push    3
        push    COL_MUSH_STEM
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 10
        push    ax
        push    ENEMY_Y+3
        push    3
        push    3
        push    COL_MUSH_STEM
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 5
        push    ax
        push    ENEMY_Y+4
        push    1
        push    2
        push    COL_BLOCK_MARK
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 11
        push    ax
        push    ENEMY_Y+4
        push    1
        push    2
        push    COL_BLOCK_MARK
        call    FillRect
        ret
.done:
        ret

; Draw a small Goomba near the mushroom and the pit.
DrawGoomba:
        mov     ax, [goomba_x_table]
        mov     cl, 1
        call    DrawOneGoomba
        mov     ax, [goomba_x_table+2]
        mov     cl, 2
        call    DrawOneGoomba
        mov     ax, [goomba_x_table+4]
        mov     cl, 4
        call    DrawOneGoomba
        mov     ax, [goomba_x_table+6]
        mov     cl, 8
        call    DrawOneGoomba
        ret

DrawKoopa:
        cmp     byte [koopa_state], 0
        jne     .shell_x
        mov     ax, [koopa_x]
        jmp     .screen_position
.shell_x:
        mov     ax, [shell_x]
.screen_position:
        cmp     ax, [camera_x]
        jb      .done
        sub     ax, [camera_x]
        mov     [screen_x], ax
        ; Dark outline.
        push    word [screen_x]
        push    KOOPA_Y
        push    ENEMY_W
        push    ENEMY_H
        push    COL_BLOCK_MARK
        call    FillRect
        cmp     byte [koopa_state], 0
        jne     .shell_art
        ; Walking Koopa: green shell plus a small head.
        mov     ax, [screen_x]
        add     ax, 1
        push    ax
        push    KOOPA_Y+3
        push    10
        push    8
        push    COL_SHELL_GREEN
        call    FillRect
        mov     ax, [screen_x]
        add     ax, 11
        push    ax
        push    KOOPA_Y+2
        push    5
        push    6
        push    COL_SHELL_GREEN
        call    FillRect
        ret
.shell_art:
        ; Shell stays visible when still or rolling.
        mov     ax, [screen_x]
        add     ax, 1
        push    ax
        push    KOOPA_Y+2
        push    14
        push    9
        push    COL_SHELL_GREEN
        call    FillRect
.done:
        ret

; ------------------------------------------------------------
; Procedure : DrawPlayer
; Purpose   : Draw the supplied transparent pixel-art Mario sprite
; ------------------------------------------------------------
DrawPlayer:
        ; Hide Mario on alternating frames while briefly invulnerable.
        cmp     word [invuln_frames], 0
        je      .draw
        test    word [invuln_frames], 8
        jnz     .skip                  ; blink at a steady rate for about two seconds
.draw:
        mov     ax, [player_x]
        sub     ax, [camera_x]
        mov     [screen_x], ax
        push    word [screen_x]          ; convert world x to screen x
        push    word [player_y]         ; y changes while jumping or falling
        push    word [player_width]
        push    word [player_height]
        call    DrawMarioSprite
.skip:
        ret

; ------------------------------------------------------------
; Draw a 16x24 indexed sprite scaled to Mario's current hitbox.
; Stack inputs: x, y, width, height (caller pushes in that order).
; Palette index 0 is transparent; all other indices are drawn.
; ------------------------------------------------------------
DrawMarioSprite:
        push    bp
        mov     bp, sp
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        mov     ax, [bp+4]
        mov     [sprite_rows_left], ax
        mov     word [sprite_draw_row], 0
.row:
        ; Map this destination row to one of the sprite's 24 source rows.
        mov     ax, [sprite_draw_row]
        xor     dx, dx
        mov     bx, 24
        mul     bx
        div     word [bp+4]
        shl     ax, 4
        mov     [sprite_source_row_offset], ax

        ; DI = (screen_y + row) * 320 + screen_x.
        mov     ax, [bp+8]
        add     ax, [sprite_draw_row]
        mov     bx, SCREEN_W
        mul     bx
        add     ax, [bp+10]
        mov     di, ax

        mov     ax, [bp+6]
        mov     [sprite_cols_left], ax
        mov     word [sprite_draw_col], 0
.pixel:
        ; Map the destination column to one of the sprite's 16 source columns.
        mov     ax, [sprite_draw_col]
        mov     bx, 16
        mul     bx
        div     word [bp+6]
        cmp     byte [player_facing], 0
        je      .column_direction_ready
        mov     bx, 15
        sub     bx, ax                  ; mirror source column: 15,14,...,0
        mov     ax, bx
.column_direction_ready:
        add     ax, [sprite_source_row_offset]
        mov     si, mario_sprite
        add     si, ax
        mov     al, [si]
        test    al, al
        jz      .transparent_pixel
        mov     [es:di], al
.transparent_pixel:
        inc     di
        inc     word [sprite_draw_col]
        dec     word [sprite_cols_left]
        jnz     .pixel

        inc     word [sprite_draw_row]
        dec     word [sprite_rows_left]
        jnz     .row
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        pop     bp
        ret     8
