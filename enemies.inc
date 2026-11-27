; ============================================================
; enemies.inc - Enemies: Goombas, Koopa, kicked shell and enemy collisions
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; Update every walking enemy once per active game frame.
UpdateEnemyMovement:
        call    UpdateGoombas
        call    UpdateKoopa
        ret

; Add the Goomba's 8.8 speed to its fractional byte. Each carry moves it
; one pixel, producing the specified average speed of one-half pixel/frame.
UpdateGoombas:
        push    ax
        push    bx
        push    cx
        push    di
        xor     bx, bx                  ; word-table offset: 0, 2, 4, 6
        xor     di, di                  ; byte-table offset: 0, 1, 2, 3
        mov     cx, 4
.next_goomba:
        mov     al, [goomba_fraction+di]
        add     al, (GOOMBA_SPEED & 00FFh)
        mov     [goomba_fraction+di], al
        jnc     .next_entry
        cmp     byte [goomba_direction+di], 1
        jne     .move_left
        inc     word [goomba_x_table+bx]
        mov     ax, [goomba_x_table+bx]
        call    CheckEnemyPit
        jc      .bounce_right
        mov     ax, [goomba_x_table+bx]
        cmp     ax, [goomba_max_table+bx]
        jbe     .next_entry
        mov     ax, [goomba_max_table+bx]
        mov     [goomba_x_table+bx], ax
        mov     byte [goomba_direction+di], 0FFh
        mov     byte [goomba_fraction+di], 0
        jmp     .next_entry
.bounce_right:
        dec     word [goomba_x_table+bx]
        mov     byte [goomba_direction+di], 0FFh
        mov     byte [goomba_fraction+di], 0
        jmp     .next_entry
.move_left:
        dec     word [goomba_x_table+bx]
        mov     ax, [goomba_x_table+bx]
        call    CheckEnemyPit
        jc      .bounce_left
        mov     ax, [goomba_x_table+bx]
        cmp     ax, [goomba_min_table+bx]
        jae     .next_entry
        mov     ax, [goomba_min_table+bx]
        mov     [goomba_x_table+bx], ax
        mov     byte [goomba_direction+di], 1
        mov     byte [goomba_fraction+di], 0
        jmp     .next_entry
.bounce_left:
        inc     word [goomba_x_table+bx]
        mov     byte [goomba_direction+di], 1
        mov     byte [goomba_fraction+di], 0
.next_entry:
        add     bx, 2
        inc     di
        dec     cx
        jz      .finished
        jmp     .next_goomba
.finished:
        pop     di
        pop     cx
        pop     bx
        pop     ax
        ret

; Carry=1 when a 16-pixel enemy at AX would overlap one of the three pits.
CheckEnemyPit:
        push    ax
        push    bx
        mov     bx, ax
        add     ax, ENEMY_W
        cmp     ax, PIT_LEFT
        jbe     .check_pit_two
        cmp     bx, PIT_RIGHT
        jb      .pit_blocked
.check_pit_two:
        mov     ax, bx
        add     ax, ENEMY_W
        cmp     ax, PIT2_LEFT
        jbe     .check_pit_three
        cmp     bx, PIT2_RIGHT
        jb      .pit_blocked
.check_pit_three:
        mov     ax, bx
        add     ax, ENEMY_W
        cmp     ax, PIT3_LEFT
        jbe     .pit_clear
        cmp     bx, PIT3_RIGHT
        jb      .pit_blocked
.pit_clear:
        clc
        pop     bx
        pop     ax
        ret
.pit_blocked:
        stc
        pop     bx
        pop     ax
        ret

; The Koopa uses a 0xC0 fractional increment: three-quarters of a pixel/frame.
UpdateKoopa:
        push    ax
        cmp     byte [koopa_state], 0
        jne     .done
        mov     al, [koopa_fraction]
        add     al, (KOOPA_SPEED & 00FFh)
        mov     [koopa_fraction], al
        jnc     .done
        cmp     byte [koopa_direction], 1
        jne     .move_left
        inc     word [koopa_x]
        mov     ax, [koopa_x]
        call    CheckEnemyPit
        jc      .bounce_right
        cmp     word [koopa_x], KOOPA_X+KOOPA_PATROL_RANGE
        jbe     .done
        mov     word [koopa_x], KOOPA_X+KOOPA_PATROL_RANGE
        mov     byte [koopa_direction], 0FFh
        mov     byte [koopa_fraction], 0
        jmp     .done
.bounce_right:
        dec     word [koopa_x]
        mov     byte [koopa_direction], 0FFh
        mov     byte [koopa_fraction], 0
        jmp     .done
.move_left:
        dec     word [koopa_x]
        mov     ax, [koopa_x]
        call    CheckEnemyPit
        jc      .bounce_left
        cmp     word [koopa_x], KOOPA_X-KOOPA_PATROL_RANGE
        jae     .done
        mov     word [koopa_x], KOOPA_X-KOOPA_PATROL_RANGE
        mov     byte [koopa_direction], 1
        mov     byte [koopa_fraction], 0
        jmp     .done
.bounce_left:
        inc     word [koopa_x]
        mov     byte [koopa_direction], 1
        mov     byte [koopa_fraction], 0
.done:
        pop     ax
        ret

; Move a kicked shell and award 500 for each Goomba it hits.
UpdateShell:
        cmp     byte [koopa_state], 2
        jne     .done
        cmp     byte [shell_dir], 1
        jne     .move_left
        add     word [shell_x], (SHELL_SIDE_SPEED >> 8)
        cmp     word [shell_x], LEVEL_W-ENEMY_W
        jbe     .check_goombas
        mov     word [shell_x], LEVEL_W-ENEMY_W
        mov     byte [koopa_state], 1
        jmp     .check_goombas
.move_left:
        cmp     word [shell_x], (SHELL_SIDE_SPEED >> 8)
        jae     .subtract_left
        mov     word [shell_x], 0
        mov     byte [koopa_state], 1
        jmp     .check_goombas
.subtract_left:
        sub     word [shell_x], (SHELL_SIDE_SPEED >> 8)
.check_goombas:
        mov     ax, [goomba_x_table]
        mov     cl, 1
        call    TryShellHitGoomba
        mov     ax, [goomba_x_table+2]
        mov     cl, 2
        call    TryShellHitGoomba
        mov     ax, [goomba_x_table+4]
        mov     cl, 4
        call    TryShellHitGoomba
        mov     ax, [goomba_x_table+6]
        mov     cl, 8
        call    TryShellHitGoomba
.done:
        ret

TryShellHitGoomba:
        mov     [check_enemy_x], ax
        mov     [check_enemy_mask], cl
        mov     al, [goomba_flags]
        test    al, cl
        jz      .done
        mov     ax, [shell_x]
        add     ax, ENEMY_W
        cmp     ax, [check_enemy_x]
        jbe     .done
        mov     ax, [check_enemy_x]
        add     ax, ENEMY_W
        cmp     [shell_x], ax
        jae     .done
        mov     al, [check_enemy_mask]
        not     al
        and     byte [goomba_flags], al
        add     word [score], 500
.done:
        ret

; Check a Goomba at AX with active-bit mask CL.
TryTouchGoomba:
        mov     [check_enemy_x], ax
        mov     [check_enemy_mask], cl
        mov     al, [goomba_flags]
        test    al, cl
        jnz     .goomba_alive
        ret                             ; already stomped
.goomba_alive:
        cmp     word [invuln_frames], 0
        je      .goomba_can_be_hit
        ret                             ; blinking Mario cannot be hurt
.goomba_can_be_hit:

        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [check_enemy_x]
        ja      .goomba_x_right
        ret
.goomba_x_right:
        mov     ax, [check_enemy_x]
        add     ax, ENEMY_W
        cmp     [player_x], ax
        jae     .done
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, ENEMY_Y
        ja      .goomba_feet_lower
        ret
.goomba_feet_lower:
        mov     ax, [player_y]
        cmp     ax, ENEMY_Y+ENEMY_H
        jb      .goomba_vertical_overlap
        ret
.goomba_vertical_overlap:

        ; A downward hit from above stomps the Goomba and bounces Mario.
        cmp     word [player_vy], 0
        jle     .side_hit
        cmp     word [player_y], ENEMY_Y
        jae     .side_hit
        mov     al, [check_enemy_mask]
        not     al
        and     byte [goomba_flags], al
        inc     byte [stomp_chain]
        cmp     byte [stomp_chain], 3
        jae     .chain_bonus
        add     word [score], 100
        jmp     .bounce
.chain_bonus:
        add     word [score], 200
.bounce:
        mov     word [player_vy], STOMP_BOUNCE_SPEED
        mov     byte [on_ground], 0
        ret

        ; Side or underside collision: Big becomes Small; Small loses a life.
.side_hit:
        call    DamageMario
.done:
        ret

; Stomp a walking Koopa to make a stationary shell; touch a shell while
; moving to kick it. A moving shell can hurt Mario.
CheckKoopaCollision:
        cmp     word [invuln_frames], 0
        je      .can_collide
        ret
.can_collide:
        cmp     byte [koopa_state], 2
        jne     .stationary_or_walking
        jmp     .moving_shell
.stationary_or_walking:
        mov     ax, [koopa_x]
        cmp     byte [koopa_state], 1
        jne     .check_overlap
        mov     ax, [shell_x]
.check_overlap:
        mov     [check_enemy_x], ax
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [check_enemy_x]
        ja      .horizontal_left_ok
        ret
.horizontal_left_ok:
        mov     ax, [check_enemy_x]
        add     ax, ENEMY_W
        cmp     [player_x], ax
        jb      .horizontal_right_ok
        ret
.horizontal_right_ok:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, KOOPA_Y
        ja      .vertical_top_ok
        ret
.vertical_top_ok:
        mov     ax, [player_y]
        cmp     ax, KOOPA_Y+ENEMY_H
        jb      .vertical_bottom_ok
        ret
.vertical_bottom_ok:
        cmp     byte [koopa_state], 1
        je      .kick_shell
        cmp     word [player_vy], 0
        jle     .hurt_by_koopa
        cmp     word [player_y], KOOPA_Y
        jae     .hurt_by_koopa
        mov     byte [koopa_state], 1
        mov     ax, [koopa_x]
        mov     [shell_x], ax
        mov     word [player_vy], STOMP_BOUNCE_SPEED
        mov     byte [on_ground], 0
        jmp     .done
.kick_shell:
        cmp     byte [last_move_dir], 0
        je      .done
        mov     byte [koopa_state], 2
        mov     al, [last_move_dir]
        mov     [shell_dir], al
        add     word [score], 400
        jmp     .done
.hurt_by_koopa:
        call    DamageMario
        jmp     .done
.moving_shell:
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [shell_x]
        jbe     .done
        mov     ax, [shell_x]
        add     ax, ENEMY_W
        cmp     [player_x], ax
        jae     .done
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, KOOPA_Y
        jbe     .done
        mov     ax, [player_y]
        cmp     ax, KOOPA_Y+ENEMY_H
        jae     .done
        call    DamageMario
.done:
        ret

; ------------------------------------------------------------
; Procedure : CheckEnemyCollision
; Purpose   : Big Mario shrinks on a Goomba hit; small Mario loses a life
; ------------------------------------------------------------
CheckEnemyCollision:
        mov     ax, [goomba_x_table]
        mov     cl, 1
        call    TryTouchGoomba
        mov     ax, [goomba_x_table+2]
        mov     cl, 2
        call    TryTouchGoomba
        mov     ax, [goomba_x_table+4]
        mov     cl, 4
        call    TryTouchGoomba
        mov     ax, [goomba_x_table+6]
        mov     cl, 8
        call    TryTouchGoomba
        ret

; Restore the initial patrol positions after a new game or lost life.
ResetEnemyMovement:
        mov     word [goomba_x_table], ENEMY_X
        mov     word [goomba_x_table+2], ENEMY2_X
        mov     word [goomba_x_table+4], ENEMY3_X
        mov     word [goomba_x_table+6], ENEMY4_X
        mov     byte [goomba_fraction], 0
        mov     byte [goomba_fraction+1], 0
        mov     byte [goomba_fraction+2], 0
        mov     byte [goomba_fraction+3], 0
        mov     byte [goomba_direction], 1
        mov     byte [goomba_direction+1], 1
        mov     byte [goomba_direction+2], 1
        mov     byte [goomba_direction+3], 1
        mov     word [koopa_x], KOOPA_X
        mov     byte [koopa_fraction], 0
        mov     byte [koopa_direction], 1
        ret
