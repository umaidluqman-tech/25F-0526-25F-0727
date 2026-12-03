; ============================================================
; items.inc - Blocks and pickups: question blocks, bricks, coins, mushroom
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

; Input AX/BX = block position, CL = reward bit, kind 0=coin / 1=mushroom.
TryHitQuestionBlock:
        mov     [check_block_x], ax
        mov     [check_block_y], bx
        mov     [check_block_mask], cl
        mov     al, [reward_flags]
        mov     dl, [check_block_mask]
        test    al, dl
        jz      .used_block
        mov     byte [check_reward_available], 1
        jmp     .check_overlap
.used_block:
        ; A paid-out question block is still solid from underneath.
        mov     byte [check_reward_available], 0

.check_overlap:
        ; Check horizontal overlap with Mario.
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [check_block_x]
        ja      .question_x_right
        ret
.question_x_right:
        mov     ax, [check_block_x]
        add     ax, 16
        cmp     [player_x], ax
        jb      .question_x_overlap
        ret
.question_x_overlap:

        ; Check vertical overlap from below.
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [check_block_y]
        ja      .question_y_lower
        ret
.question_y_lower:
        mov     ax, [check_block_y]
        add     ax, 16
        cmp     [player_y], ax
        jb      .question_hit
        ret
.question_hit:
        ; Hitting from below always stops Mario. Used blocks pay nothing.
        cmp     byte [check_reward_available], 0
        je      .stop_player
        ; A mushroom block stays ready if the previous mushroom is still out.
        cmp     byte [check_question_kind], 1
        jne     .claim_reward
        cmp     byte [mushroom_active], 0
        jne     .stop_player
.claim_reward:
        ; Consume the one-time reward but keep the block solid.
        mov     al, [check_block_mask]
        not     al
        and     byte [reward_flags], al
        cmp     byte [check_question_kind], 0
        jne     .release_mushroom

        ; Coin question block: +200 score and one coin.
        call    AwardCoin
        ; Show the same +200 awarded by AwardCoin above this block.
        mov     ax, [check_block_x]
        add     ax, 1
        mov     [score_popup_x], ax
        mov     ax, [check_block_y]
        sub     ax, 10
        mov     [score_popup_y], ax
        mov     byte [score_popup_frames], 30
        mov     ax, [check_block_x]
        add     ax, 4
        mov     [coin_pop_x], ax
        mov     ax, [check_block_y]
        sub     ax, 12
        mov     [coin_pop_y], ax
        mov     byte [coin_pop_frames], 12
        jmp     .stop_player

.release_mushroom:
        mov     ax, [check_block_x]
        mov     [mushroom_x], ax
        mov     ax, [check_block_y]
        sub     ax, 16                      ; start just above the block
        mov     [mushroom_y], ax
        shl     ax, 8                       ; store vertical position as 8.8
        mov     [mushroom_y_fp], ax
        mov     word [mushroom_vy], MUSHROOM_POP_SPEED
        mov     byte [mushroom_active], 1
.stop_player:
        ; Stop the upward movement so Mario does not pass through the block.
        mov     ax, [check_block_y]
        add     ax, 16
        mov     [player_y], ax
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
.done:
        ret

; Procedure : TryHitQuestionBlocks
; Purpose   : Give 200 points once for each question block hit below
; ------------------------------------------------------------
TryHitQuestionBlocks:
        cmp     word [player_vy], 0
        jge     .done

        ; Four coin blocks: each one pays once and becomes an empty block.
        mov     ax, 104
        mov     bx, 96
        mov     cl, 1
        mov     byte [check_question_kind], 0
        call    TryHitQuestionBlock
        mov     ax, 176
        mov     bx, 96
        mov     cl, 2
        mov     byte [check_question_kind], 0
        call    TryHitQuestionBlock
        mov     ax, 208
        mov     bx, 96
        mov     cl, 4
        mov     byte [check_question_kind], 0
        call    TryHitQuestionBlock
        mov     ax, 400
        mov     bx, 96
        mov     cl, 8
        mov     byte [check_question_kind], 0
        call    TryHitQuestionBlock

        ; Two mushroom blocks: the first is early in the level.
        mov     ax, 192
        mov     bx, 48
        mov     cl, 16
        mov     byte [check_question_kind], 1
        call    TryHitQuestionBlock
        mov     ax, 368
        mov     bx, 96
        mov     cl, 32
        mov     byte [check_question_kind], 1
        call    TryHitQuestionBlock
.done:
        ret

; Check a breakable brick at X=AX, Y=BX with mask CL.
TryHitBrick:
        mov     [check_block_x], ax
        mov     [check_block_y], bx
        mov     [check_block_mask], cl
        mov     al, [brick_flags]
        mov     dl, [check_block_mask]
        test    al, dl
        jz      .done
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [check_block_x]
        jbe     .done
        mov     ax, [check_block_x]
        add     ax, 16
        cmp     [player_x], ax
        jb      .goomba_x_overlap
        ret
.goomba_x_overlap:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [check_block_y]
        jbe     .done
        mov     ax, [check_block_y]
        add     ax, 16
        cmp     [player_y], ax
        jae     .done

        ; Small Mario bumps the brick. Super Mario breaks it for 50 points.
        cmp     word [player_width], BIG_PLAYER_W
        jne     .stop_under_brick
        mov     al, [check_block_mask]
        not     al
        and     byte [brick_flags], al
        add     word [score], 50
.stop_under_brick:
        ; Both forms stop below the tile instead of passing through it.
        mov     ax, [check_block_y]
        add     ax, 16
        mov     [player_y], ax
        mov     byte [player_y_frac], 0
        mov     word [player_vy], 0
.done:
        ret

; Only Super Mario can break a plain brick by hitting it from below.
TryHitBricks:
        cmp     word [player_vy], 0
        jge     .done

        ; Check bricks for both forms. Small Mario only bumps; Super breaks.
        mov     si, brick_x_table
        mov     byte [brick_loop_mask], 1
        mov     byte [brick_loop_count], 8
.check_next_brick:
        mov     ax, [si]
        mov     bx, 96
        mov     cl, [brick_loop_mask]
        call    TryHitBrick
        add     si, 2
        shl     byte [brick_loop_mask], 1
        dec     byte [brick_loop_count]
        jnz     .check_next_brick
.done:
        ret

; Input AX=coin world X, DX=coin world Y, BX=one-bit coin mask.
TryCollectCoin:
        mov     [check_coin_x], ax
        mov     [check_coin_y], dx
        mov     [check_coin_mask], bx
        mov     ax, [coin_flags]
        test    ax, bx
        jz      .done

        ; Rectangle overlap between Mario and this 8x14 coin.
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [check_coin_x]
        jbe     .done
        mov     ax, [check_coin_x]
        add     ax, 8
        cmp     [player_x], ax
        jb      .goomba_x_overlap
        ret
.goomba_x_overlap:
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [check_coin_y]
        jbe     .done
        mov     ax, [check_coin_y]
        add     ax, 14
        cmp     [player_y], ax
        jae     .done

        ; Remove this coin from the working level state.
        mov     ax, [check_coin_mask]
        not     ax
        and     [coin_flags], ax
        call    AwardCoin
        ; A collected map coin awards 200 points; anchor the popup to that coin.
        mov     ax, [check_coin_x]
        sub     ax, 8
        mov     [score_popup_x], ax
        mov     ax, [check_coin_y]
        sub     ax, 8
        mov     [score_popup_y], ax
        mov     byte [score_popup_frames], 30
.done:
        ret

; Procedure : TryCollectCoins
; Purpose   : Collect any of the ten map coins touching Mario
; ------------------------------------------------------------
TryCollectCoins:
        mov     si, coin_x_table
        mov     di, coin_y_table
        mov     word [coin_loop_mask], 1
        mov     byte [coin_loop_count], 10
.check_next_coin:
        mov     ax, [si]
        mov     dx, [di]
        mov     bx, [coin_loop_mask]
        call    TryCollectCoin
        add     si, 2
        add     di, 2
        shl     word [coin_loop_mask], 1
        dec     byte [coin_loop_count]
        jnz     .check_next_coin
        ret

; Add the reward for any coin, including one released by a question block.
AwardCoin:
        add     word [score], 200
        inc     word [coin_count]
        inc     word [total_coins]
        cmp     word [coin_count], 100
        jb      .done
        mov     word [coin_count], 0
        cmp     word [lives], 99
        jae     .done
        inc     word [lives]
.done:
        ret

UpdateCoinPop:
        cmp     byte [coin_pop_frames], 0
        je      .done
        dec     byte [coin_pop_frames]
        sub     word [coin_pop_y], 2
.done:
        ret

; Keep the +200 text briefly visible, rising from the coin or question block.
UpdateScorePopup:
        cmp     byte [score_popup_frames], 0
        je      .done
        dec     byte [score_popup_frames]
        dec     word [score_popup_y]
.done:
        ret

UpdateMushroom:
        cmp     byte [mushroom_active], 0
        je      .done

        ; The power-up moves right at 1 px/frame while its vertical velocity
        ; changes under gravity. Negative velocity makes it pop up first.
        add     word [mushroom_x], (MUSHROOM_SPEED >> 8)
        cmp     word [mushroom_x], LEVEL_W-16
        jbe     .x_in_range
        mov     byte [mushroom_active], 0
        ret
.x_in_range:
        mov     ax, [mushroom_vy]
        add     ax, MUSHROOM_GRAVITY
        cmp     ax, MAX_FALL_SPEED
        jle     .velocity_ready
        mov     ax, MUSHROOM_MAX_FALL
.velocity_ready:
        mov     [mushroom_vy], ax
        add     [mushroom_y_fp], ax        ; integrate 8.8 vertical position

        ; The high byte is the visible integer Y coordinate used by drawing
        ; and pickup collision. Stop the mushroom at the ground surface.
        mov     ax, [mushroom_y_fp]
        mov     al, ah
        xor     ah, ah
        mov     [mushroom_y], ax
        cmp     ax, GROUND_Y-16
        jb      .done
        mov     word [mushroom_y], GROUND_Y-16
        mov     word [mushroom_y_fp], (GROUND_Y-16)*256
        mov     word [mushroom_vy], 0
.done:
        ret

; ------------------------------------------------------------
; Procedure : TryCollectMushroom
; Purpose   : Pick up the mushroom and change Mario to big size
; ------------------------------------------------------------
; Collect the moving mushroom and grow while keeping Mario's feet in place.
TryCollectMushroom:
        cmp     byte [mushroom_active], 0
        je      .done
        mov     ax, [player_x]
        add     ax, [player_width]
        cmp     ax, [mushroom_x]
        jbe     .done
        mov     ax, [mushroom_x]
        add     ax, 16
        cmp     [player_x], ax
        jae     .done
        mov     ax, [player_y]
        add     ax, [player_height]
        cmp     ax, [mushroom_y]
        jbe     .done
        mov     ax, [mushroom_y]
        add     ax, 16
        cmp     [player_y], ax
        jae     .done

        mov     byte [mushroom_active], 0
        add     word [score], 1000
        cmp     word [player_width], BIG_PLAYER_W
        je      .done                   ; Super Mario gets points only
        mov     word [player_width], BIG_PLAYER_W
        mov     word [player_height], BIG_PLAYER_H
        sub     word [player_y], 8      ; feet stay fixed while Mario grows
.done:
        ret
