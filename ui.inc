; ============================================================
; ui.inc - Screens and text: title menu, HUD, number/text output, overlays, end screens
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

TitleMenu:
        mov     byte [menu_selection], 0
.refresh:
        mov     ax, 0003h
        int     10h
        call    ClearBlueTextScreen

        mov     dh, 0                   ; outer frame around the whole title screen
        mov     dl, 0
        mov     ch, 22
        mov     cl, 80
        mov     bl, 1Bh                 ; cyan frame on blue
        call    DrawFrameBox
        mov     bp, title_banner
        mov     cx, title_banner_end-title_banner
        mov     dh, 3
        mov     dl, 29
        mov     bl, 1Eh                 ; yellow title
        call    WriteTextAt
        mov     bp, title_subtitle
        mov     cx, title_subtitle_end-title_subtitle
        mov     dh, 5
        mov     dl, 24
        mov     bl, 1Bh
        call    WriteTextAt

        mov     dh, 9                   ; menu box in the middle of the screen
        mov     dl, 29
        mov     ch, 7
        mov     cl, 22
        mov     bl, 1Fh
        call    DrawFrameBox

        cmp     byte [menu_selection], 0
        jne     .start_unselected
        mov     bp, title_start_selected
        mov     cx, title_start_selected_end-title_start_selected
        mov     bl, 4Fh                 ; white on red selection bar
        jmp     .print_start
.start_unselected:
        mov     bp, title_start_normal
        mov     cx, title_start_normal_end-title_start_normal
        mov     bl, 1Fh
.print_start:
        mov     dh, 11
        mov     dl, 31
        call    WriteTextAt

        cmp     byte [menu_selection], 1
        jne     .exit_unselected
        mov     bp, title_exit_selected
        mov     cx, title_exit_selected_end-title_exit_selected
        mov     bl, 4Fh
        jmp     .print_exit
.exit_unselected:
        mov     bp, title_exit_normal
        mov     cx, title_exit_normal_end-title_exit_normal
        mov     bl, 1Fh
.print_exit:
        mov     dh, 13
        mov     dl, 31
        call    WriteTextAt

        mov     bp, title_menu_hint
        mov     cx, title_menu_hint_end-title_menu_hint
        mov     dh, 17
        mov     dl, 24
        mov     bl, 1Fh
        call    WriteTextAt
        mov     bp, title_controls
        mov     cx, title_controls_end-title_controls
        mov     dh, 19
        mov     dl, 17
        mov     bl, 1Eh
        call    WriteTextAt
        mov     bp, title_grass         ; grass and soil strips under the frame
        mov     cx, title_grass_end-title_grass
        mov     dh, 22
        mov     dl, 0
        mov     bl, 12h                 ; green on blue
        call    WriteTextAt
        mov     bp, title_dirt
        mov     cx, title_dirt_end-title_dirt
        mov     dh, 23
        mov     dl, 0
        mov     bl, 16h                 ; brown on blue
        call    WriteTextAt
.wait_key:
        xor     ah, ah
        int     16h
        cmp     ah, KEY_UP
        je      .toggle
        cmp     ah, 50h                  ; Down Arrow scan code
        je      .toggle
        cmp     ah, KEY_ESCAPE
        je      .exit
        cmp     al, 13                   ; Enter
        jne     .wait_key
        cmp     byte [menu_selection], 0
        jne     .exit
        clc                             ; Start selected
        ret
.toggle:
        xor     byte [menu_selection], 1
        jmp     .refresh
.exit:
        stc                             ; Exit selected or Escape
        ret

; Stay on the blue result screen until Enter or Escape is pressed.
GameOverScreen:
        call    DrawGameOverScreen
.wait_key:
        xor     ah, ah
        int     16h
        cmp     al, 13
        je      .return_to_title
        cmp     ah, KEY_ESCAPE
        jne     .wait_key
.return_to_title:
        call    TitleMenu
        jc      ExitGame
        jmp     StartGame

; The flag ends the level. Show a framed scoreboard centred on the 80x25 text screen:
; heading rows 5-6, stats rows 9/11/13/15 (labels column 26, values column 48), rank row 17.
LevelCompleteScreen:
        mov     ax, 0003h
        int     10h
        call    ClearBlueTextScreen
        mov     dh, 3                   ; double-line frame: rows 3-20, columns 17-62
        mov     dl, 17
        mov     ch, 18
        mov     cl, 46
        mov     bl, 1Eh
        call    DrawFrameBox
        mov     bp, victory_heading
        mov     cx, victory_heading_end-victory_heading
        mov     dh, 5
        mov     dl, 25
        mov     bl, 1Eh
        call    WriteTextAt
        mov     bp, victory_subheading
        mov     cx, victory_subheading_end-victory_subheading
        mov     dh, 6
        mov     dl, 30
        mov     bl, 1Bh
        call    WriteTextAt
        mov     bp, victory_divider
        mov     cx, victory_divider_end-victory_divider
        mov     dh, 7
        mov     dl, 19
        mov     bl, 1Bh
        call    WriteTextAt
        mov     bp, victory_score_label
        mov     cx, victory_score_label_end-victory_score_label
        mov     dh, 9
        mov     dl, 26
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [score]
        mov     dh, 9
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber
        mov     bp, victory_coins_label
        mov     cx, victory_coins_label_end-victory_coins_label
        mov     dh, 11
        mov     dl, 26
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [total_coins]
        mov     dh, 11
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber
        mov     bp, victory_lives_label
        mov     cx, victory_lives_label_end-victory_lives_label
        mov     dh, 13
        mov     dl, 26
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [lives]
        mov     dh, 13
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber
        mov     bp, victory_time_label
        mov     cx, victory_time_label_end-victory_time_label
        mov     dh, 15
        mov     dl, 26
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [time_left]
        mov     dh, 15
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber
        mov     bp, victory_divider
        mov     cx, victory_divider_end-victory_divider
        mov     dh, 16
        mov     dl, 19
        mov     bl, 1Bh
        call    WriteTextAt

        ; Rank from the final score: GOLD at 20000 or more, SILVER at 12000 or more.
        cmp     word [score], 20000
        jae     .rank_gold
        cmp     word [score], 12000
        jae     .rank_silver
        mov     bp, victory_rank_bronze
        mov     cx, victory_rank_bronze_end-victory_rank_bronze
        mov     dl, 34
        jmp     .print_rank
.rank_silver:
        mov     bp, victory_rank_silver
        mov     cx, victory_rank_silver_end-victory_rank_silver
        mov     dl, 34
        jmp     .print_rank
.rank_gold:
        mov     bp, victory_rank_gold
        mov     cx, victory_rank_gold_end-victory_rank_gold
        mov     dl, 35
.print_rank:
        mov     dh, 17
        mov     bl, 1Eh
        call    WriteTextAt
        mov     bp, victory_prompt
        mov     cx, victory_prompt_end-victory_prompt
        mov     dh, 19
        mov     dl, 25
        mov     bl, 1Ah                 ; bright green prompt
        call    WriteTextAt
.wait_key:
        xor     ah, ah
        int     16h
        cmp     al, 13
        jne     .wait_key
        call    TitleMenu
        jnc     .restart_game
        jmp     ExitGame
.restart_game:
        jmp     StartGame

DrawGameOverScreen:
        mov     ax, 0003h
        int     10h
        call    ClearBlueTextScreen

        ; Outer cyan frame gives the leaderboard a dedicated result-screen feel.
        mov     dh, 2
        mov     dl, 12
        mov     ch, 21
        mov     cl, 56
        mov     bl, 1Bh
        call    DrawFrameBox

        ; Gold inner frame highlights the score card.
        mov     dh, 4
        mov     dl, 18
        mov     ch, 15
        mov     cl, 44
        mov     bl, 1Eh
        call    DrawFrameBox

        mov     bp, gameover_heading
        mov     cx, gameover_heading_end-gameover_heading
        mov     dh, 3
        mov     dl, 34
        mov     bl, 1Eh
        call    WriteTextAt

        mov     bp, gameover_subheading
        mov     cx, gameover_subheading_end-gameover_subheading
        mov     dh, 5
        mov     dl, 30
        mov     bl, 1Fh
        call    WriteTextAt

        mov     bp, gameover_divider
        mov     cx, gameover_divider_end-gameover_divider
        mov     dh, 6
        mov     dl, 20
        mov     bl, 1Bh
        call    WriteTextAt

        mov     bp, gameover_score_label
        mov     cx, gameover_score_label_end-gameover_score_label
        mov     dh, 8
        mov     dl, 24
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [score]
        mov     dh, 8
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber

        mov     bp, gameover_coins_label
        mov     cx, gameover_coins_label_end-gameover_coins_label
        mov     dh, 10
        mov     dl, 24
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [total_coins]
        mov     dh, 10
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber

        mov     bp, gameover_lives_label
        mov     cx, gameover_lives_label_end-gameover_lives_label
        mov     dh, 12
        mov     dl, 24
        mov     bl, 1Fh
        call    WriteTextAt
        mov     ax, [lives]
        mov     dh, 12
        mov     dl, 48
        mov     bl, 1Eh
        call    PrintNumber

        mov     bp, gameover_divider
        mov     cx, gameover_divider_end-gameover_divider
        mov     dh, 14
        mov     dl, 20
        mov     bl, 1Bh
        call    WriteTextAt

        ; Rank badge is based on the same score thresholds as the victory screen.
        cmp     word [score], 20000
        jae     .rank_gold
        cmp     word [score], 12000
        jae     .rank_silver
        mov     bp, gameover_rank_bronze
        mov     cx, gameover_rank_bronze_end-gameover_rank_bronze
        mov     dl, 34
        mov     bl, 1Fh
        jmp     .print_rank
.rank_silver:
        mov     bp, gameover_rank_silver
        mov     cx, gameover_rank_silver_end-gameover_rank_silver
        mov     dl, 34
        mov     bl, 1Eh
        jmp     .print_rank
.rank_gold:
        mov     bp, gameover_rank_gold
        mov     cx, gameover_rank_gold_end-gameover_rank_gold
        mov     dl, 34
        mov     bl, 1Eh
.print_rank:
        mov     dh, 16
        call    WriteTextAt

        mov     bp, gameover_prompt
        mov     cx, gameover_prompt_end-gameover_prompt
        mov     dh, 20
        mov     dl, 22
        mov     bl, 1Ah
        call    WriteTextAt
        ret

DrawLevelCompleteOverlay:
        push    55
        push    56
        push    210
        push    64
        push    COL_BLOCK_MARK
        call    FillRect
        push    75
        push    76
        push    170
        push    8
        push    COL_QUESTION
        call    FillRect
        push    75
        push    92
        push    170
        push    8
        push    COL_QUESTION
        call    FillRect
        push    75
        push    108
        push    170
        push    8
        push    COL_QUESTION
        call    FillRect
        ret

; A centered pause symbol drawn over the frozen scene.
DrawPauseOverlay:
        push    120
        push    70
        push    80
        push    48
        push    COL_BLOCK_MARK
        call    FillRect
        push    142
        push    81
        push    10
        push    26
        push    COL_QUESTION
        call    FillRect
        push    168
        push    81
        push    10
        push    26
        push    COL_QUESTION
        call    FillRect
        ret

DrawDeathOverlay:
        push    104
        push    72
        push    112
        push    48
        push    COL_BLOCK_MARK
        call    FillRect
        push    130
        push    83
        push    12
        push    24
        push    COL_PLAYER
        call    FillRect
        push    178
        push    83
        push    12
        push    24
        push    COL_PLAYER
        call    FillRect
        ret

; Fill all 80x25 text cells with the same bright-blue background.
ClearBlueTextScreen:
        mov     ax, 0600h
        mov     bh, 1Fh
        xor     cx, cx
        mov     dx, 184Fh
        int     10h
        mov     ax, 0200h
        xor     bx, bx
        xor     dx, dx
        int     10h
        ret

; BIOS write-string helper: DS:BP text, CX length, DH row, DL column, BL colour.
WriteTextAt:
        push    ax
        push    bx
        push    cx
        push    dx
        push    bp
        push    es
        push    ds
        pop     es                      ; BIOS function 13h reads ES:BP
        mov     ax, 1301h
        xor     bh, bh                  ; display page zero
        int     10h
        pop     es
        pop     bp
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret

; ------------------------------------------------------------
; Procedure : DrawFrameBox
; Purpose   : Draw a filled double-line box on the 80x25 text screen
; Inputs    : DH = top row, DL = left column, CH = height, CL = width, BL = colour
; Outputs   : box drawn with BIOS text services
; Registers : all preserved
; ------------------------------------------------------------
DrawFrameBox:
        push    ax
        push    bx
        push    cx
        push    dx
        mov     [box_row], dh
        mov     [box_col], dl
        mov     [box_height], ch
        mov     [box_width], cl
        mov     [box_attr], bl
        mov     ax, 0600h               ; BIOS scroll with AL=0 clears the window
        mov     bh, bl                  ; to the box colour
        mov     ch, [box_row]
        mov     cl, [box_col]
        mov     dh, [box_row]
        add     dh, [box_height]
        dec     dh
        mov     dl, [box_col]
        add     dl, [box_width]
        dec     dl
        int     10h
        mov     dh, [box_row]           ; top border
        mov     dl, [box_col]
        mov     cx, 1
        mov     al, 0C9h
        call    PutBoxChar
        inc     dl
        mov     cl, [box_width]
        sub     cl, 2
        mov     al, 0CDh
        call    PutBoxChar
        mov     dl, [box_col]
        add     dl, [box_width]
        dec     dl
        mov     cx, 1
        mov     al, 0BBh
        call    PutBoxChar
        mov     dh, [box_row]           ; bottom border
        add     dh, [box_height]
        dec     dh
        mov     dl, [box_col]
        mov     al, 0C8h
        call    PutBoxChar
        inc     dl
        mov     cl, [box_width]
        sub     cl, 2
        mov     al, 0CDh
        call    PutBoxChar
        mov     dl, [box_col]
        add     dl, [box_width]
        dec     dl
        mov     cx, 1
        mov     al, 0BCh
        call    PutBoxChar
        mov     dh, [box_row]           ; left and right sides
.side_row:
        inc     dh
        mov     al, [box_row]
        add     al, [box_height]
        dec     al
        cmp     dh, al
        jae     .done
        mov     al, 0BAh
        mov     dl, [box_col]
        call    PutBoxChar
        mov     dl, [box_col]
        add     dl, [box_width]
        dec     dl
        call    PutBoxChar
        jmp     .side_row
.done:
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret

; Write character AL, CX times, at row DH / column DL using colour [box_attr].
PutBoxChar:
        push    ax
        push    bx
        push    ax                      ; keep the character while the cursor moves
        mov     ah, 02h
        xor     bh, bh
        int     10h
        pop     ax
        mov     ah, 09h
        mov     bl, [box_attr]
        xor     bh, bh
        int     10h
        pop     bx
        pop     ax
        ret

; Print AX as decimal at row DH / column DL in colour BL.
PrintNumber:
        push    ax
        push    bx
        push    cx
        push    dx
        push    di
        push    bp
        mov     [print_row], dh
        mov     [print_column], dl
        mov     [print_attribute], bl
        mov     di, number_text+4
        xor     cx, cx
.convert_digit:
        xor     dx, dx
        mov     bx, 10
        div     bx
        add     dl, '0'
        mov     [di], dl
        dec     di
        inc     cx
        cmp     ax, 0
        jne     .convert_digit
        inc     di
        mov     bp, di
        mov     dh, [print_row]
        mov     dl, [print_column]
        mov     bl, [print_attribute]
        call    WriteTextAt
        pop     bp
        pop     di
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret

; Procedure : DrawHUD
; Purpose   : Show remaining lives, coin count and time in seconds
; ------------------------------------------------------------
DrawHUD:
        ; Draw one red square for each life remaining.
        mov     cx, [lives]
        mov     bx, 0
.life_loop:
        cmp     cx, 0
        je      .numbers
        mov     ax, bx
        shl     ax, 3                   ; life icon x = 8 + (index * 8)
        add     ax, 8
        push    ax
        push    4
        push    6
        push    8
        push    COL_LIFE
        call    FillRect
        inc     bx
        dec     cx
        jmp     .life_loop
.numbers:
        call    DrawNumbers            ; show coins and time as digits
        ret

; Draw the coin count and the remaining time in seconds.
DrawNumbers:
        ; Coin count: two digits at the left side of the HUD.
        mov     ax, [coin_count]
        xor     dx, dx
        mov     bx, 10
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 104
        mov     word [digit_y], 4
        call    DrawDigit
        mov     ax, [number_remainder]
        mov     [digit_value], al
        mov     word [digit_x], 112
        call    DrawDigit

        ; Score: five digits so all listed test bonuses can be shown.
        mov     ax, [score]
        xor     dx, dx
        mov     bx, 10000
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 160
        mov     word [digit_y], 4
        call    DrawDigit
        mov     ax, [number_remainder]
        xor     dx, dx
        mov     bx, 1000
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 168
        call    DrawDigit
        mov     ax, [number_remainder]
        xor     dx, dx
        mov     bx, 100
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 176
        call    DrawDigit
        mov     ax, [number_remainder]
        xor     dx, dx
        mov     bx, 10
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 184
        call    DrawDigit
        mov     ax, [number_remainder]
        mov     [digit_value], al
        mov     word [digit_x], 192
        call    DrawDigit

        ; Timer: hundreds, tens and ones of seconds.
        mov     ax, [time_left]
        xor     dx, dx
        mov     bx, 100
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 276
        mov     word [digit_y], 4
        call    DrawDigit
        mov     ax, [number_remainder]
        xor     dx, dx
        mov     bx, 10
        div     bx
        mov     [number_remainder], dx
        mov     [digit_value], al
        mov     word [digit_x], 284
        call    DrawDigit
        mov     ax, [number_remainder]
        mov     [digit_value], al
        mov     word [digit_x], 292
        call    DrawDigit
        ret

; Draw one 3x5 digit as small 2x2 pixel blocks.
DrawDigit:
        push    ax
        push    bx
        push    cx
        push    dx
        push    si
        push    di
        xor     ax, ax
        mov     al, [digit_value]
        mov     bx, 5
        mul     bx                     ; each digit uses five font bytes
        mov     si, digit_font
        add     si, ax
        mov     byte [font_row], 0
.row:
        mov     al, [si]
        mov     [font_bits], al
        mov     byte [font_col], 0
.column:
        mov     al, [font_bits]
        mov     cl, 2
        sub     cl, [font_col]
        shr     al, cl
        test    al, 1
        jz      .next_column

        ; Find this pixel's position in the hidden frame.
        mov     ax, [digit_x]
        xor     bx, bx
        mov     bl, [font_col]
        shl     bx, 1
        add     ax, bx
        mov     [pixel_x], ax
        mov     ax, [digit_y]
        xor     bx, bx
        mov     bl, [font_row]
        shl     bx, 1
        add     ax, bx
        mov     di, ax
        mov     ax, di
        shl     di, 8
        shl     ax, 6
        add     di, ax                 ; row * 320
        add     di, [pixel_x]
        mov     al, COL_HUD_TEXT
        mov     [es:di], al
        mov     [es:di+1], al
        add     di, SCREEN_W
        mov     [es:di], al
        mov     [es:di+1], al
.next_column:
        inc     byte [font_col]
        cmp     byte [font_col], 3
        jne     .column
        inc     byte [font_row]
        inc     si
        cmp     byte [font_row], 5
        jne     .row
        pop     di
        pop     si
        pop     dx
        pop     cx
        pop     bx
        pop     ax
        ret

; Draw +200 beside the coin reward for a short time.
; Position is stored in world coordinates and converted through camera_x.
DrawScorePopup:
        cmp     byte [score_popup_frames], 0
        jne     .popup_active
        ret                             ; no popup to draw
.popup_active:
        mov     ax, [score_popup_x]
        cmp     ax, [camera_x]
        jb      .done
        sub     ax, [camera_x]
        cmp     ax, SCREEN_W-32
        ja      .done                    ; DrawDigit is not clipped at screen edges
        mov     [digit_x], ax
        mov     ax, [score_popup_y]
        cmp     ax, 16
        jb      .done
        cmp     ax, SCREEN_H-10
        ja      .done
        mov     [digit_y], ax
        ; Draw a plus sign from two small bright HUD-colour rectangles.
        mov     ax, [digit_x]
        add     ax, 2
        push    ax
        mov     ax, [digit_y]
        add     ax, 4
        push    ax
        push    4
        push    2
        push    COL_HUD_TEXT
        call    FillRect
        mov     ax, [digit_x]
        add     ax, 3
        push    ax
        mov     ax, [digit_y]
        add     ax, 1
        push    ax
        push    2
        push    8
        push    COL_HUD_TEXT
        call    FillRect
        ; Reuse the existing 3x5 bitmap digit renderer for the score value.
        mov     ax, [digit_x]
        add     ax, 10
        mov     [digit_x], ax
        mov     byte [digit_value], 2
        call    DrawDigit
        add     word [digit_x], 8
        mov     byte [digit_value], 0
        call    DrawDigit
        add     word [digit_x], 8
        call    DrawDigit
.done:
        ret
