; ============================================================
; input.inc - Keyboard input: read keys, jump trigger, jump-hold detection
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; ------------------------------------------------------------
; Procedure : ReadKey
; Purpose   : Read one key if available; never waits
; Outputs   : AL = ASCII key, AH = scan code; AL=0 if no key
; ------------------------------------------------------------
ReadKey:
        mov     ah, 01h                 ; BIOS keyboard status check
        int     16h
        jz      .no_key
        xor     ah, ah                  ; BIOS read key function
        int     16h
        ret
.no_key:
        xor     ax, ax
        ret

; Read several queued keys so Right and Up can be used together.
ReadControls:
        mov     byte [input_flags], 0
        mov     cx, 8                  ; read at most eight queued keys this frame
.read_key:
        call    ReadKey
        or      ax, ax
        jnz     .key_available
        jmp     .apply_controls        ; no more keys waiting
.key_available:
        cmp     ah, KEY_ESCAPE
        jne     .check_arrow
        jmp     ReturnToTitle
.check_arrow:
        cmp     al, 13
        jne     .check_pause_key
        cmp     byte [game_over], 1
        jne     .enter_ignored
        jmp     ReturnToTitle
.enter_ignored:
        jmp     .next_key
.check_pause_key:
        cmp     al, 'p'
        je      .toggle_pause
        cmp     al, 'P'
        jne     .check_f1
.toggle_pause:
        xor     byte [game_paused], 1
        jmp     .next_key
.check_f1:
        cmp     ah, KEY_F1
        jne     .check_f2
        mov     word [time_left], 1     ; F1: debug the timer-expiry test
        mov     word [tick_count], TICKS_PER_SEC
        jmp     .next_key
.check_f2:
        cmp     ah, KEY_F2
        jne     .check_arrow_key
        mov     word [coin_count], 99   ; F2: one collected coin grants an extra life
        mov     word [coin_flags], 03FFh
        jmp     .next_key
.check_arrow_key:
        cmp     ah, KEY_SPACE_SCAN
        jne     .arrow_key_only
        or      byte [input_flags], 8
        jmp     .next_key
.arrow_key_only:
        cmp     al, 0                 ; arrow keys have ASCII value zero
        jne     .next_key
        cmp     ah, KEY_LEFT
        jne     .check_right
        or      byte [input_flags], 1
        jmp     .next_key
.check_right:
        cmp     ah, KEY_RIGHT
        jne     .check_up
        or      byte [input_flags], 2
        jmp     .next_key
.check_up:
        cmp     ah, KEY_UP
        jne     .next_key
        or      byte [input_flags], 4
.next_key:
        dec     cx
        jz      .apply_controls
        jmp     .read_key
.apply_controls:
        cmp     byte [death_active], 0
        jne     .done
        cmp     byte [game_over], 0
        jne     .done
        cmp     byte [game_paused], 0
        jne     .done
        cmp     byte [level_complete], 0
        jne     .done
        mov     ah, 02h                 ; BIOS: read left/right Shift state
        int     16h
        test    al, 3
        jz      .walk_mode
        or      byte [input_flags], 10h ; Shift + arrow means run
.walk_mode:
        ; Move horizontally once per frame, even if keys were repeated.
        test    byte [input_flags], 2
        jz      .try_left
        xor     ax, ax
        mov     ah, KEY_RIGHT
        call    UpdatePlayerX
        jmp     .try_jump
.try_left:
        test    byte [input_flags], 1
        jz      .try_jump
        xor     ax, ax
        mov     ah, KEY_LEFT
        call    UpdatePlayerX
.try_jump:
        test    byte [input_flags], 8
        jz      .try_up_arrow
        mov     ax, 3920h               ; AH=Space scan code, AL=space ASCII
        call    TryJump
        jmp     .done
.try_up_arrow:
        test    byte [input_flags], 4
        jz      .done
        xor     ax, ax
        mov     ah, KEY_UP
        call    TryJump
.done:
        ret

; ------------------------------------------------------------
; Procedure : TryJump
; Purpose   : Start a jump when Up Arrow is pressed on the ground
; Inputs    : AH=keyboard scan code from ReadKey
; ------------------------------------------------------------
TryJump:
        cmp     al, KEY_SPACE_ASCII
        je      .space_key
        cmp     al, 0                   ; Up Arrow also remains supported
        jne     .done
        cmp     ah, KEY_UP
        jne     .done
        cmp     byte [on_ground], 1
        jne     .done
        cmp     byte [jump_armed], 1
        jne     .done
        mov     byte [jump_armed], 0
        jmp     .start_jump
.space_key:
        cmp     ah, KEY_SPACE_SCAN
        jne     .done
        cmp     byte [on_ground], 1
        jne     .hold_jump
        cmp     byte [jump_armed], 1
        jne     .done
        mov     byte [jump_armed], 0
.start_jump:
        mov     word [player_vy], JUMP_START_SPEED
        mov     byte [jump_cut_pending], 1
        mov     byte [jump_cut_timer], 12
        mov     byte [on_ground], 0
        ret
.hold_jump:
        ; BIOS key events repeat while Space is held; refresh the cutoff grace.
        cmp     word [player_vy], 0
        jge     .done
        mov     byte [jump_cut_timer], 12
.done:
        ret

; ------------------------------------------------------------
; Re-arm after a short quiet period. A repeated held-key event disarms again.
UpdateJumpLock:
        test    byte [input_flags], 0Ch
        jnz     .pressed
        cmp     byte [jump_idle_frames], 12
        jae     .armed
        inc     byte [jump_idle_frames]
        cmp     byte [jump_idle_frames], 12
        jb      .done
.armed:
        mov     byte [jump_armed], 1
.done:
        ret
.pressed:
        mov     byte [jump_armed], 0
        mov     byte [jump_idle_frames], 0
        ret

; BIOS gives key-press/repeat events, not key-up events. A short quiet window
; approximates release; on release, cap upward speed at the table's -2.0 value.
ApplyJumpCutoff:
        cmp     byte [jump_cut_pending], 1
        jne     .done
        test    byte [input_flags], 0Ch  ; Up or Space event means jump is held
        jnz     .held
        cmp     byte [jump_cut_timer], 0
        je      .cut_now
        dec     byte [jump_cut_timer]
        jnz     .done
.cut_now:
        cmp     word [player_vy], 0
        jge     .clear_pending
        cmp     word [player_vy], JUMP_CUT_SPEED
        jge     .clear_pending           ; already slower than the cutoff
        mov     word [player_vy], JUMP_CUT_SPEED
.clear_pending:
        mov     byte [jump_cut_pending], 0
        ret
.held:
        mov     byte [jump_cut_timer], 12
.done:
        ret
