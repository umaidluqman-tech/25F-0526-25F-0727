; ============================================================
; player.inc - Mario: horizontal/vertical movement, landing, pits, camera, damage
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; ------------------------------------------------------------
; Procedure : UpdatePlayerX
; Purpose   : Move character left or right by a few pixels
; Inputs    : AL=ASCII key and AH=scan code from ReadKey
; ------------------------------------------------------------
UpdatePlayerX:
        cmp     al, 0
        je      .check_direction
        ret                             ; arrow keys have AL=0
.check_direction:
        cmp     ah, KEY_RIGHT
        je      .right
        cmp     ah, KEY_LEFT
        je      .left
        ret
.right:
        call    StopHorizontalOnPit
        jnc     .right_pit_clear       ; short branch stays within range
        jmp     .done                   ; near jump handles the distant exit
.right_pit_clear:
        mov     byte [player_facing], 0 ; 0=right, 1=left
        mov     byte [last_move_dir], 1
        mov     ax, 4
        test    byte [input_flags], 10h
        jz      .right_step_ready
        mov     ax, 8
.right_step_ready:
        add     ax, [player_x]
        cmp     ax, PLAYER_MAX_X
        jbe     .right_candidate_ready
        mov     ax, PLAYER_MAX_X
.right_candidate_ready:
        mov     [player_candidate_x], ax
        call    CheckPipeCollision
        jc      .done                   ; a pipe is a wall unless Mario is above it
        call    CheckStairCollision
        jc      .done                   ; stairs are solid; jump above each step
        call    CheckBlockCollision
        jc      .hit_block              ; bricks and "?" blocks are solid walls
        mov     ax, [player_candidate_x]
        mov     [player_x], ax
        ret
.left:
        call    StopHorizontalOnPit
        jc      .done
        mov     byte [player_facing], 1
        mov     byte [last_move_dir], 0FFh
        mov     ax, 4
        test    byte [input_flags], 10h
        jz      .left_step_ready
        mov     ax, 8
.left_step_ready:
        mov     bx, [player_x]
        sub     bx, ax
        jnc     .left_not_wrapped
        xor     bx, bx
.left_not_wrapped:
        cmp     bx, [camera_x]
        jae     .left_camera_ready
        mov     bx, [camera_x]
.left_camera_ready:
        mov     [player_candidate_x], bx
        call    CheckPipeCollision
        jc      .done
        call    CheckStairCollision
        jc      .done
        call    CheckBlockCollision
        jc      .hit_block
        mov     ax, [player_candidate_x]
        mov     [player_x], ax
.done:
        ret
.hit_block:
        cmp     word [player_vy], 0
        jge     .block_stop             ; falling or standing: just stay outside the block
        mov     word [player_vy], 0     ; rising into the side of a block: stop the jump
        mov     byte [player_y_frac], 0 ; gravity now pulls Mario back down to the grass
.block_stop:
        ret

; ------------------------------------------------------------
; Procedure : UpdatePlayerY
; Purpose   : Apply jump/gravity and detect the three gaps in the grass
; ------------------------------------------------------------
UpdatePlayerY:
        call    ApplyJumpCutoff
        mov     ax, [player_y]
        mov     [player_old_y], ax       ; keep the position before gravity
        ; 8.8 gravity: 1/8 pixel per frame, terminal speed from the table.
        add     word [player_vy], 0020h
        cmp     word [player_vy], MAX_FALL_SPEED
        jle     .velocity_ok
        mov     word [player_vy], MAX_FALL_SPEED
.velocity_ok:
        mov     ax, [player_vy]
        add     byte [player_y_frac], al
        mov     al, ah
        cbw                             ; sign-extend whole-pixel movement
        adc     word [player_y], ax    ; include fraction carry/borrow

        ; Keep Mario below the black HUD strip at screen row 16.
        cmp     word [player_y], 16
        jae     .below_hud
        mov     word [player_y], 16
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
        mov     byte [on_ground], 0
.below_hud:
        ; Resolve platform landings before pit checks can drop Mario through them.
        call    TryLandOnBlocks
        cmp     word [player_vy], 0
        je      .landed_on_platform

        ; Check all three gaps. If Mario overlaps one, let him fall.
        call    IsPlayerOverPit
        jc      .falling_in_pit
        jmp     .on_solid_ground
.falling_in_pit:
        mov     byte [on_ground], 0
        cmp     word [player_y], 192     ; row 12 is below the map
        jl      .done
        call    LoseLife
        ret

.on_solid_ground:
        mov     bx, GROUND_Y
        sub     bx, [player_height]     ; ground position depends on character size
        cmp     word [player_y], bx
        jl      .airborne               ; still jumping upward
        mov     [player_y], bx
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
        mov     byte [on_ground], 1
        ret
.airborne:
        mov     byte [on_ground], 0
.done:
        ret
.landed_on_platform:
        ret

; Carry=1 if the proposed player position overlaps a pipe side.
; Standing/jumping above the pipe top is allowed because feet are above it.
CheckPipeCollision:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, 128
        jbe     .check_second_pipe
        mov     ax, [player_candidate_x]
        add     ax, [player_width]
        cmp     ax, PIPE1_X
        jbe     .check_second_pipe
        mov     ax, [player_candidate_x]
        cmp     ax, PIPE1_X+32
        jb      .blocked
.check_second_pipe:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, 112
        jbe     .clear
        mov     ax, [player_candidate_x]
        add     ax, [player_width]
        cmp     ax, PIPE2_X
        jbe     .clear
        mov     ax, [player_candidate_x]
        cmp     ax, PIPE2_X+32
        jae     .clear
.blocked:
        stc
        ret
.clear:
        clc
        ret

; Carry=1 when Mario's proposed rectangle overlaps any stair tile.
; Stair tiles are solid from the side, but their tops remain jumpable platforms.
CheckStairCollision:
        push    ax
        push    bx
        push    cx
        push    si
        mov     si, stair_xy_table
        mov     cx, 10
.next_stair:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [si+2]
        jbe     .skip_stair
        mov     ax, [si+2]
        add     ax, 16
        cmp     [player_y], ax
        jae     .skip_stair
        mov     ax, [player_candidate_x]
        add     ax, [player_width]
        cmp     ax, [si]
        jbe     .skip_stair
        mov     ax, [si]
        add     ax, 16
        cmp     [player_candidate_x], ax
        jb      .stair_blocked
.skip_stair:
        add     si, 4
        loop    .next_stair
        clc
        jmp     .stair_return
.stair_blocked:
        stc
.stair_return:
        pop     si
        pop     cx
        pop     bx
        pop     ax
        ret

; Carry=1 when Mario's proposed rectangle overlaps the side of a "?" block or a brick.
; Active bricks and all "?" blocks are solid walls; their tops remain jumpable platforms.
CheckBlockCollision:
        push    ax
        push    bx
        push    cx
        push    si
        mov     si, solid_platform_table ; first six entries are the "?" blocks
        mov     cx, 6
.next_question:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [si+2]
        jbe     .skip_question          ; feet are on or above the block top
        mov     ax, [si+2]
        add     ax, 16
        cmp     [player_y], ax
        jae     .skip_question          ; head is below the block bottom
        mov     ax, [player_candidate_x]
        add     ax, [player_width]
        cmp     ax, [si]
        jbe     .skip_question
        mov     ax, [si]
        add     ax, 16
        cmp     [player_candidate_x], ax
        jb      .block_blocked
.skip_question:
        add     si, 4
        loop    .next_question
        mov     si, brick_x_table       ; eight bricks, all in the row at y=96
        mov     bl, 1
        mov     cx, 8
.next_brick:
        test    byte [brick_flags], bl
        jz      .skip_brick             ; broken bricks no longer block Mario
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, 96
        jbe     .skip_brick
        cmp     word [player_y], 112
        jae     .skip_brick
        mov     ax, [player_candidate_x]
        add     ax, [player_width]
        cmp     ax, [si]
        jbe     .skip_brick
        mov     ax, [si]
        add     ax, 16
        cmp     [player_candidate_x], ax
        jb      .block_blocked
.skip_brick:
        add     si, 2
        shl     bl, 1
        loop    .next_brick
        clc
        jmp     .block_return
.block_blocked:
        stc
.block_return:
        pop     si
        pop     cx
        pop     bx
        pop     ax
        ret

; Return Carry=1 when Mario overlaps one of the level's pit gaps.
IsPlayerOverPit:
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, PIT_LEFT
        jbe     .check_pit_two
        mov     ax, [player_x]
        cmp     ax, PIT_RIGHT
        jb      .in_pit
.check_pit_two:
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, PIT2_LEFT
        jbe     .check_pit_three
        mov     ax, [player_x]
        cmp     ax, PIT2_RIGHT
        jb      .in_pit
.check_pit_three:
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, PIT3_LEFT
        jbe     .not_in_pit
        mov     ax, [player_x]
        cmp     ax, PIT3_RIGHT
        jb      .in_pit
.not_in_pit:
        clc
        ret
.in_pit:
        stc
        ret

; Stop walking once Mario is over a gap at (or below) ground height.
; He can still steer during a jump while his feet are above the grass.
StopHorizontalOnPit:
        call    IsPlayerOverPit
        jnc     .allow
        cmp     word [player_vy], 0
        jl      .allow                   ; still rising: allow a jump across
        mov     bx, GROUND_Y
        sub     bx, [player_height]
        cmp     [player_y], bx
        jb      .allow                   ; still above the ground plane
        stc
        ret
.allow:
        clc
        ret

; ------------------------------------------------------------
; Procedure : TryLandOnBlocks
; Purpose   : Let Mario stand on a block when falling onto it
; ------------------------------------------------------------
TryLandOnBlocks:
        cmp     word [player_vy], 0     ; landing only happens while falling
        jle     .done

        ; Try every fixed platform in the table: blocks, pipes and stair tops.
        mov     si, solid_platform_table
        mov     byte [platform_loop_count], 20
.check_platform:
        mov     ax, [si]
        mov     bx, [si+2]
        call    TryLandOnBlock
        cmp     word [player_vy], 0
        je      .done                    ; the first match landed Mario
        add     si, 4
        dec     byte [platform_loop_count]
        jnz     .check_platform

        ; Try each breakable brick only while its active bit is set.
        mov     si, brick_x_table
        mov     byte [brick_loop_mask], 1
        mov     byte [brick_loop_count], 8
.check_brick:
        mov     ax, [si]
        mov     bx, 96
        mov     cl, [brick_loop_mask]
        call    TryLandOnBrick
        cmp     word [player_vy], 0
        je      .done                    ; do not snap to another platform
        add     si, 2
        shl     byte [brick_loop_mask], 1
        dec     byte [brick_loop_count]
        jnz     .check_brick
.done:
        ret

; Check one 16x16 block. Input: AX = left edge, BX = top edge.
TryLandOnBlock:
        mov     [platform_x], ax
        mov     [platform_y], bx

        ; First check that Mario and the block overlap horizontally.
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [platform_x]
        jbe     .done
        mov     ax, [platform_x]
        add     ax, 16
        cmp     [player_x], ax
        jae     .done

        ; Feet must cross the block top while Mario is falling from above.
        ; Allow up to two pixels of rounding from the 8.8 gravity step.
        mov     ax, [player_old_y]
        add     ax, [player_height]
        cmp     ax, [platform_y]
        jbe     .old_position_above
        sub     ax, [platform_y]
        cmp     ax, 2
        ja      .done
.old_position_above:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [platform_y]
        jb      .done

        ; Put Mario exactly on top and stop the fall.
        mov     ax, [platform_y]
        sub     ax, [player_height]
        mov     [player_y], ax
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
        mov     byte [on_ground], 1
.done:
        ret

; ------------------------------------------------------------
; Input: AX/BX are a brick position and CL is its one-bit active mask.
TryLandOnBrick:
        push    ax                      ; keep the brick X coordinate while testing flags
        mov     al, [brick_flags]
        test    al, cl
        pop     ax                      ; restore AX before checking the real brick position
        jz      .done
        call    TryLandOnBlock
.done:
        ret

; A question block stays solid after its one-time reward is collected.
TryLandOnQuestion:
        call    TryLandOnBlock          ; used question blocks remain solid
.done:
        ret

; Keep Mario near the middle once he walks beyond it. Camera only moves right.
UpdateCamera:
        mov     ax, [player_x]
        sub     ax, [camera_x]
        cmp     ax, SCREEN_W/2
        jle     .left_edge
        mov     ax, [player_x]
        sub     ax, SCREEN_W/2
        cmp     ax, LEVEL_W-SCREEN_W
        jbe     .set_camera
        mov     ax, LEVEL_W-SCREEN_W
.set_camera:
        mov     [camera_x], ax
.left_edge:
        mov     ax, [camera_x]
        cmp     [player_x], ax
        jae     .done
        mov     [player_x], ax
.done:
        ret

; Apply one enemy hit using the same Super-to-Small rule for shell contact.
DamageMario:
        cmp     word [player_width], BIG_PLAYER_W
        jne     .small_hit
        mov     word [player_width], PLAYER_W
        mov     word [player_height], PLAYER_H
        add     word [player_y], 8
        mov     word [invuln_frames], INVULN_FRAMES
        ret
.small_hit:
        call    LoseLife
        ret

; Count down blinking protection once per rendered frame.
UpdateInvulnerability:
        cmp     word [invuln_frames], 0
        je      .done
        dec     word [invuln_frames]
.done:
        ret
