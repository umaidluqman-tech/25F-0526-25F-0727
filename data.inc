; ============================================================
; data.inc - Game variables (changing state): player, enemies, items, flags, scratch values
; Part of the Super Mario DOS game; included from mario.asm
; ============================================================

player_x: dw      PLAYER_START_X
player_facing: db      0                    ; 0=right-facing, 1=left-facing
player_candidate_x: dw      0              ; proposed X used by pipe collision
camera_x: dw      0
player_y: dw      PLAYER_START_Y
player_old_y: dw      PLAYER_START_Y
player_y_frac: db      0
player_vy: dw      0
lives: dw      3
time_left: dw      TIMER_START
tick_count: dw      0
tick_phase: db      0
last_tick_low: dw      0
last_tick_high: dw      0
on_ground: db      1
game_paused: db      0
death_active: db      0
death_frames: db      0
game_over: db      0
level_complete: db      0
goal_slide_active: db      0
goal_wait_ticks: dw      0                    ; three-second flag celebration
menu_selection: db      0
fb_seg: dw      0
tile_x: dw      0
tile_y: dw      0
screen_x: dw      0
sprite_rows_left: dw      0
sprite_cols_left: dw      0
sprite_draw_row: dw      0
sprite_draw_col: dw      0
sprite_source_row_offset: dw      0
player_width: dw      PLAYER_W
player_height: dw      PLAYER_H
score: dw      0
reward_flags: db      3Fh                    ; six question blocks: four coins, two mushrooms
brick_flags: db      0FFh                   ; eight breakable bricks
check_block_x: dw      0
check_block_y: dw      0
check_block_mask: db      0
check_reward_available: db      0
check_question_kind: db      0                    ; 0=coin reward, 1=mushroom reward
platform_x: dw      0
platform_y: dw      0
coin_count: dw      0
total_coins: dw      0                    ; lifetime coins, kept through level restarts
coin_flags: dw      03FFh                  ; ten free coins in the level
mushroom_active: db      0
mushroom_x: dw      0
mushroom_y: dw      0
mushroom_y_fp: dw      0                    ; vertical position in 8.8 fixed-point
mushroom_vy: dw      0                      ; signed 8.8 vertical velocity
mushroom_screen_y: dw      0
input_flags: db      0
jump_armed: db      1
jump_idle_frames: db      48
jump_cut_pending: db      0
jump_cut_timer: db      0
invuln_frames: dw      0
goomba_flags: db      7
goomba_x_table: dw      ENEMY_X, ENEMY2_X, ENEMY3_X, ENEMY4_X
goomba_fraction: db      0, 0, 0, 0
goomba_direction: db      1, 1, 1, 1           ; 1=right, FFh=left
koopa_x: dw      KOOPA_X
koopa_fraction: db      0
koopa_direction: db      1
stomp_chain: db      0
check_enemy_x: dw      0
check_enemy_mask: db      0
koopa_state: db      0                    ; 0=walking, 1=stationary shell, 2=moving
shell_x: dw      KOOPA_X
shell_dir: db      1
last_move_dir: db      0
check_coin_x: dw      0
check_coin_y: dw      0
check_coin_mask: dw      0
coin_loop_mask: dw      1
coin_draw_mask: dw      1
coin_loop_count: db      0
coin_pop_frames: db      0
coin_pop_x: dw      0
coin_pop_y: dw      0
score_popup_frames: db      0
score_popup_x: dw      0                    ; world X where the awarded coin points appear
score_popup_y: dw      0                    ; world Y; rises while the popup is visible
brick_loop_mask: db      1
brick_draw_mask: db      1
brick_loop_count: db      0
platform_loop_count: db      0
stair_loop_count: db      0
pit_draw_left: dw      0
pit_draw_right: dw      0
pipe_x: dw      0
pipe_top_y: dw      0
digit_value: db      0
digit_x: dw      0
digit_y: dw      0
number_remainder: dw      0
font_row: db      0
font_col: db      0
font_bits: db      0
pixel_x: dw      0
box_row: db 0
box_col: db 0
box_height: db 0
box_width: db 0
box_attr: db 0
print_row: db 0
print_column: db 0
print_attribute: db 0
number_text: times 5 db 0
