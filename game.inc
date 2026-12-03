; ============================================================
; game.inc - Game flow: entry point, main loop, reset/restart, lives, timer, flag, exit
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

start:
        ; Free most of the COM program's DOS memory block, then reserve
        ; 64 KB for a hidden screen buffer (320 x 200 = 64,000 bytes).
        mov     ax, cs
        mov     es, ax
        mov     bx, 1000h
        mov     ah, 4Ah
        int     21h
        jnc     .resize_ok
        jmp     MemoryError
.resize_ok:
        mov     bx, 1000h
        mov     ah, 48h
        int     21h
        jnc     .allocate_ok
        jmp     MemoryError
.allocate_ok:
        mov     [fb_seg], ax
        call    TitleMenu
        jnc     .start_menu_ok
        jmp     ExitGame
.start_menu_ok:
        jmp     StartGame                 ; modules are merged; do not fall through

StartGame:

        mov     ax, 0013h               ; BIOS: set VGA mode 13h (320x200, 256 colours)
        int     10h
        call    SetPalette              ; load our own colours (after the mode switch)
        mov     ax, [fb_seg]            ; ES = hidden screen buffer for drawing
        mov     es, ax
        mov     word [player_x], PLAYER_START_X
        mov     byte [player_facing], 0
        mov     word [camera_x], 0
        mov     word [player_y], PLAYER_START_Y
        mov     word [player_vy], 0
        mov     word [player_width], PLAYER_W
        mov     word [player_height], PLAYER_H
        mov     word [lives], 3         ; start with three lives
        mov     word [score], 0
        mov     byte [reward_flags], 3Fh ; six question blocks: four coins and two mushrooms
        mov     byte [brick_flags], 0FFh  ; eight breakable bricks start intact
        mov     byte [goomba_flags], 0Fh
        mov     byte [stomp_chain], 0
        mov     byte [koopa_state], 0
        mov     word [shell_x], KOOPA_X
        mov     byte [shell_dir], 1
        call    ResetEnemyMovement
        mov     byte [last_move_dir], 0
        mov     word [coin_count], 0
        mov     word [total_coins], 0
        mov     word [coin_flags], 03FFh    ; ten free coins start in the level
        mov     byte [score_popup_frames], 0
        mov     byte [mushroom_active], 0
        mov     byte [input_flags], 0
        mov     byte [jump_armed], 1
        mov     byte [jump_idle_frames], 12
        mov     byte [jump_cut_pending], 0
        mov     byte [jump_cut_timer], 0
        mov     byte [game_paused], 0
        mov     byte [level_complete], 0
        mov     byte [goal_slide_active], 0
        mov     word [goal_wait_ticks], 0
        mov     byte [death_active], 0
        mov     byte [death_frames], 0
        mov     byte [game_over], 0
        mov     word [invuln_frames], 0
        mov     word [time_left], TIMER_START
        mov     byte [level_complete], 0
        mov     word [tick_count], 0
        call    ReadBiosTicks
        mov     [last_tick_low], dx
        mov     [last_tick_high], cx
        jmp     main_loop                 ; begin rendering and game updates

main_loop:
        ; Render continuously. BIOS clock ticks are checked separately so
        ; the 300-second timer does not depend on the faster render rate.
        call    ReadBiosTicks
        cmp     dx, [last_tick_low]
        jne     .new_tick
        cmp     cx, [last_tick_high]
        je      .read_input
.new_tick:
        mov     [last_tick_low], dx
        mov     [last_tick_high], cx
        cmp     byte [level_complete], 0
        jne     .finish_wait_tick
        call    UpdateTimer
        jmp     .read_input
.finish_wait_tick:
        cmp     word [goal_wait_ticks], 0
        je      .read_input
        dec     word [goal_wait_ticks]
.read_input:
        call    ReadControls            ; accepts Right + Up together
        cmp     byte [game_over], 0
        je      .not_game_over
        jmp     .game_over_frame
.not_game_over:
        cmp     byte [death_active], 0
        je      .not_death_frame
        jmp     .death_frame
.not_death_frame:
        cmp     byte [game_paused], 0
        je      .play_frame
        call    DrawBackground          ; pause: draw the same frozen game frame
        call    DrawHUD
        call    DrawPlayer
        call    DrawPauseOverlay
        call    WaitVBlank
        call    ShowFrame
        jmp     main_loop
.play_frame:
        cmp     byte [level_complete], 0
        je      .level_still_active
        jmp     .complete_frame
.level_still_active:
        call    UpdateJumpLock
        call    UpdateCamera            ; scroll right after Mario passes screen center
        call    UpdatePlayerY
        cmp     byte [death_active], 0
        je      .after_vertical_update
        jmp     .death_frame
.after_vertical_update:
        call    TryHitQuestionBlocks
        call    TryHitBricks
        cmp     byte [on_ground], 1
        jne     .stomp_chain_active
        mov     byte [stomp_chain], 0
.stomp_chain_active:
        call    TryCollectCoins
        call    UpdateCoinPop
        call    UpdateScorePopup
        call    UpdateMushroom
        call    TryCollectMushroom
        call    UpdateEnemyMovement
        call    CheckEnemyCollision     ; Goomba can shrink or hurt Mario
        cmp     byte [death_active], 0
        je      .after_goomba_check
        jmp     .death_frame
.after_goomba_check:
        call    CheckKoopaCollision     ; stomp Koopa or kick its shell
        cmp     byte [death_active], 0
        je      .after_koopa_check
        jmp     .death_frame
.after_koopa_check:
        call    UpdateShell             ; a moving shell can clear Goombas
        call    UpdateInvulnerability
        call    TryTouchFlag
        cmp     byte [level_complete], 0
        je      .not_complete
        jmp     .complete_frame
.not_complete:
        cmp     word [lives], 0
        jne     .lives_remain
        mov     byte [game_over], 1
        jmp     .game_over_frame
.lives_remain:

        call    DrawBackground
        call    DrawHUD
        call    DrawPlayer
        call    WaitVBlank              ; synchronize the buffer copy with the screen
        call    ShowFrame               ; copy the finished image to VGA memory
        jmp     main_loop
.complete_frame:
        call    UpdateGoalSlide
        call    DrawBackground
        call    DrawHUD
        call    DrawPlayer
        call    WaitVBlank
        call    ShowFrame
        cmp     word [goal_wait_ticks], 0
        je      .show_scoreboard
        jmp     main_loop
.show_scoreboard:
        jmp     LevelCompleteScreen
.death_frame:
        call    UpdateDeathAnimation
        call    DrawBackground
        call    DrawHUD
        call    DrawPlayer
        call    DrawDeathOverlay
        call    WaitVBlank
        call    ShowFrame
        jmp     main_loop
.game_over_frame:
        jmp     GameOverScreen

; Restart at the beginning after the death animation, preserving score/lives.
ResetLevel:
        mov     word [player_x], PLAYER_START_X
        mov     byte [player_facing], 0
        mov     word [camera_x], 0
        mov     word [player_y], PLAYER_START_Y
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
        mov     word [player_width], PLAYER_W
        mov     word [player_height], PLAYER_H
        mov     byte [on_ground], 1
        mov     word [time_left], TIMER_START
        mov     word [tick_count], 0
        mov     byte [tick_phase], 0
        mov     word [coin_flags], 03FFh
        mov     byte [mushroom_active], 0
        mov     byte [coin_pop_frames], 0
        mov     byte [score_popup_frames], 0
        mov     byte [reward_flags], 3Fh
        mov     byte [brick_flags], 0FFh
        mov     word [invuln_frames], 0
        mov     byte [goomba_flags], 0Fh
        mov     byte [stomp_chain], 0
        mov     byte [koopa_state], 0
        mov     word [shell_x], KOOPA_X
        mov     byte [shell_dir], 1
        call    ResetEnemyMovement
        mov     byte [last_move_dir], 0
        mov     byte [jump_armed], 1
        mov     byte [jump_idle_frames], 48
        mov     byte [jump_cut_pending], 0
        mov     byte [jump_cut_timer], 0
        mov     byte [game_paused], 0
        mov     byte [game_over], 0
        mov     byte [level_complete], 0
        mov     byte [goal_slide_active], 0
        mov     word [goal_wait_ticks], 0
        mov     byte [death_active], 0
        mov     byte [death_frames], 0
        ret

; ------------------------------------------------------------
; Procedure : LoseLife
; Purpose   : Remove one life and restart character at start position
; ------------------------------------------------------------
LoseLife:
        cmp     byte [death_active], 1
        je      .done                   ; one life is removed only once per fall
        cmp     word [lives], 0
        je      .begin_animation
        dec     word [lives]
.begin_animation:
        mov     byte [death_active], 1
        mov     byte [death_frames], 30
        mov     word [player_vy], -0300h
        mov     byte [on_ground], 0
        mov     word [tick_count], 0
        ret
.done:
        ret

; Let the character rise briefly, then restart or show Game Over.
UpdateDeathAnimation:
        cmp     byte [death_active], 1
        jne     .done
        cmp     byte [death_frames], 0
        je      .finish
        dec     byte [death_frames]
        sub     word [player_y], 2
        cmp     byte [death_frames], 0
        jne     .done
.finish:
        mov     byte [death_active], 0
        cmp     word [lives], 0
        je      .game_over
        call    ResetLevel
        ret
.game_over:
        mov     byte [game_over], 1
.done:
        ret

; Award a flagpole finish once; reaching it high earns the larger style score.
TryTouchFlag:
        cmp     byte [level_complete], 0
        jne     .done
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, GOAL_X
        jb      .done
        cmp     word [player_y], 100
        jae     .low_touch
        add     word [score], 5000
        jmp     .time_bonus
.low_touch:
        add     word [score], 100
.time_bonus:
        mov     ax, [time_left]
        mov     bx, 50
        mul     bx
        add     word [score], ax
        mov     byte [level_complete], 1
        mov     byte [goal_slide_active], 1
        mov     word [goal_wait_ticks], 55 ; about three seconds at BIOS tick rate
.done:
        ret

; Slide Mario down the pole after the flag has been touched.
UpdateGoalSlide:
        cmp     byte [goal_slide_active], 0
        je      .done
        mov     ax, GROUND_Y
        sub     ax, [player_height]
        cmp     [player_y], ax
        jae     .finish
        add     word [player_y], 2
        cmp     [player_y], ax
        jbe     .done
        mov     [player_y], ax
.finish:
        mov     byte [goal_slide_active], 0
.done:
        ret

; ------------------------------------------------------------
; Procedure : UpdateTimer
; Purpose   : Count down from 300 seconds using BIOS clock ticks
; ------------------------------------------------------------
UpdateTimer:
        cmp     byte [game_paused], 1
        je      .done                   ; pause freezes the clock as well
        cmp     byte [level_complete], 1
        je      .done                   ; stop time after the goal is reached
        cmp     byte [death_active], 1
        je      .done                   ; do not expire the timer during death animation
        cmp     byte [game_over], 1
        je      .done
        inc     word [tick_count]
        ; Four seconds use 18 ticks; the fifth uses 19. This averages
        ; 18.2 BIOS ticks per second, close to the real BIOS clock rate.
        cmp     byte [tick_phase], 4
        je      .long_second
        cmp     word [tick_count], TICKS_PER_SEC
        jb      .done
        jmp     .one_second
.long_second:
        cmp     word [tick_count], TICKS_PER_SEC+1
        jb      .done
.one_second:
        mov     word [tick_count], 0
        inc     byte [tick_phase]
        cmp     byte [tick_phase], 5
        jb      .phase_ok
        mov     byte [tick_phase], 0
.phase_ok:
        cmp     word [time_left], 0
        je      .time_expired
        dec     word [time_left]
        cmp     word [time_left], 0
        jne     .done
.time_expired:
        call    LoseLife                ; timer reached zero: lose one life
.done:
        ret

ReadBiosTicks:
        mov     ah, 00h
        int     1Ah
        ret

ReturnToTitle:
        pop     ax                      ; discard ReadControls' return address
        mov     ax, 0003h
        int     10h
        call    TitleMenu
        jnc     .restart_from_title
        jmp     ExitGame
.restart_from_title:
        jmp     StartGame

ExitGame:
        mov     ax, 0003h               ; back to 80x25 text mode
        int     10h
        mov     ax, 4C00h               ; DOS: end program, return code 0
        int     21h

MemoryError:
        mov     ax, 0003h               ; return to text mode if buffer allocation fails
        int     10h
        mov     ax, 4C01h
        int     21h
