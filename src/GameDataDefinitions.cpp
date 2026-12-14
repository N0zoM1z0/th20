// Original TH20 data definitions that the reconstructed sources declare but
// did not define yet: shared .rdata constants and strings, initialized
// .data tables and the zero-initialized .bss globals. Values are the
// original initial contents. Definitions stay in native address order so
// adjacent tables keep their original contiguous layout. Names that are
// further views of the same storage are bound by the game link.
#include <windows.h>
#include <cstdint>
#include "ArchiveOwner.hpp"
#include "DialogueText.hpp"
#include "GameRandom.hpp"
#include "Matrix4.hpp"
#include "NativeGlyphPixelFormat.hpp"
#include "PlayerStorage.hpp"
#include "ReplayRecords.hpp"
#include "TrophyText.hpp"
#include "Vector3.hpp"

// The original indexes player_names past its own two entries
// (player_names[character * 9 + shot]), reading the tables that follow it.
// Grouped .data$ sections make the linker keep these eight objects
// contiguous and in their original order, independent of emission order.
#pragma section(".data$th20names_a", read, write)
#pragma section(".data$th20names_b", read, write)
#pragma section(".data$th20names_c", read, write)
#pragma section(".data$th20names_d", read, write)
#pragma section(".data$th20names_e", read, write)
#pragma section(".data$th20names_f", read, write)
#pragma section(".data$th20names_g", read, write)
#pragma section(".data$th20names_h", read, write)

namespace th20 {

// 0x0056C768
extern const float native_text_sizes_56c768[16] = {8.0f, 10.0f, 12.0f, 14.0f, 16.0f, 18.0f, 20.0f, 22.0f, 24.0f, 30.0f, 32.0f, 16.0f, 12.0f, 16.0f, 20.0f, 24.0f};
// 0x0056C8D4
extern const float native_font_size_56c8d4 = 2.5f;
// 0x0056CAAC
extern const char native_snapshot_subdir_56caac[9] = "snapshot";
// 0x0056CABC
extern const char native_snapshot_pattern_56cabc[14] = "th20_%.3d.png";
// 0x0056CD58
extern const double native_scheduler_poll_56cd58 = 0.013;
// 0x0056CD60
extern const double native_scheduler_refresh_56cd60 = 0.019;
// 0x0056CD70
extern const double native_frame_sleep_threshold_56cd70 = 1.5;
// 0x0056CD78
extern const double native_scheduler_bias_56cd78 = 2.5;
// 0x0056CD80
extern const double native_window_pacing_bias_56cd80 = 3.5;
// 0x0056D5A8
extern const char original_directinput_create_error[] = "DirectInput \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
// 0x0056D5C8
extern const char original_keyboard_format_error[] = "DirectInput SetDataFormat \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
// 0x0056D5F8
extern const char original_keyboard_cooperative_error[] = "DirectInput SetCooperativeLevel \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
// 0x0056D62C
extern const char original_directinput_started[] = "DirectInput \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n";
// 0x0056D654
extern const char original_directinput_pad_attached_message[] = "\x97L\x8c\xf8\x82\xc8\x83p\x83" "b\x83h\x82\xf0\x94\xad\x8c\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n";
// 0x0056E068
extern const Matrix4 identity_matrix = Matrix4::identity_value();
// 0x0056E100
extern const Matrix4 native_projection_identity = Matrix4::identity_value();
// 0x0056E1A4
extern const float native_negative_256 = -256.0f;
// 0x0056E378
extern const char native_anm_preload_format_56e378[] = "::preloadAnim : %s\n";
// 0x0056E38C
extern const char native_anm_slots_error_56e38c[] = "\x83" "e\x83N\x83X\x83`\x83\x83\x8ai\x94[\x90\xe6\x82\xaa\x91\xab\x82\xe8\x82\xdc\x82\xb9\x82\xf1\r\n";
// 0x0056E584
extern const char native_spawn_bad_name_hint[] = "\x8a\xfa\x91\xd2\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x83X\x83v\x83\x89\x83" "C\x83g\x82\xc6\x83X\x83v\x83\x89\x83" "C\x83g\x83O\x83\x8b\x81[\x83v\x82\xaa\x88\xd9\x82\xc8\x82\xe8\x82\xdc\x82\xb7\n";
// 0x0056EC30
extern const std::uint8_t native_particle_grid_marker_56ec30[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effchargepoint.cpp:40 EffectChargePointInf";
// 0x0056ECC0
extern const std::uint8_t native_ribbon_solo_marker_56ecc0[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\efffanspark.cpp:131 EffectFanSparkInf";
// 0x0056ED38
extern const std::uint8_t native_ribbon_trail_pink_marker_56ed38[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effline.cpp:70 EffectLineEffectInf";
// 0x0056ED88
extern const std::uint8_t native_ribbon_trail_gray_marker_56ed88[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effline.cpp:154 EffectLineEffectInf";
// 0x0056EDF8
extern const std::uint8_t native_ribbon_type_marker_56edf8[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\efflinespark.cpp:125 EffectLineSparkInf";
// 0x0056EE48
extern const float native_fifty_nine = 59.0f;
// 0x0056EE68
extern const std::uint8_t native_polygon_type_marker_56ee68[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\efflinespark2.cpp:135 EffectLineSpark2Inf";
// 0x0056F610
extern const char native_front_resource_error_56f610[] = "\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n";
// 0x0056FD30
extern const float native_velocity_threshold = 9.99999975e-05f;
// 0x0056FD68
extern const float native_floor_margin = -64.0f;
// 0x0056FD70
extern const float native_minus_448 = -448.0f;
// 0x0056FD78
extern const float native_minus_998 = -998.0f;
// 0x0056FE60
extern const double native_card_tick_seconds_56fe60 = 0.0167;
// 0x0056FE68
extern const double native_card_double_two_56fe68 = 2.0;
// 0x0056FE78
extern const float native_card_y_37_56fe78 = 37.0f;
// 0x0056FE80
extern const float native_card_x_266_56fe80 = 266.0f;
// 0x0056FE84
extern const float native_card_x_282_56fe84 = 282.0f;
// 0x005704B4
extern const char ecl_duplicate_file_format[] = "%s is skiped.\n";
// 0x005704C4
extern const char ecl_cached_file_format[] = "%s was loaded in 1P.\n";
// 0x00570614
extern const float native_frame_minimum_fps_570614 = 57.0f;
// 0x00570618
extern const float native_frame_maximum_fps_570618 = 65.0f;
// 0x005706F8
extern const char front_dialogue_allocator_label_5706f8[] = "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\front.cpp:1199 MsgInf";
// 0x00570B10
extern const char native_game_controller_diagnostic_570b10[] = "initialize GameTaskInf\n";
// 0x00571068
extern const Vector3 native_curve_zero_velocity_571068 = {0.0f, 0.0f, 0.0f};
// 0x00571B14
extern const char sound_command_name_571b14[] = "dummy";
// 0x00571E48
extern const char graphics_worker_close_message_571e48[] = "SyncCloseSubThread\n";
// 0x00571EA0
extern const float native_camera_max_z_571ea0 = 10000.0f;
// 0x00571F5C
extern const char trophy_load_failure[] = "\x89\xe6\x96\xca\x8d\\\x90\xac\x83" "f\x81[\x83^\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81" "B\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n";
// 0x00573164
extern const float native_boost_factor = 3.5999999046325684f;
// 0x005739F8
extern const float popup_bonus_line_step_5739f8 = 11.0f;
// 0x005750A0
const char* title_menu_labels[10] = {
    "Game Start",
    "Extra Start",
    "Practice",
    "Spell Practice",
    "Replay",
    "Player Data",
    "Music Room",
    "Option",
    "Manual",
    "Quit"};
// 0x00575A1C
extern const float blue_reimu2_phase_follow_rate = 0.03999999910593033f;
// 0x00576360
extern const float native_screen_negative_32_576360 = -32.0f;
// 0x005767D4
std::uint32_t archive_seek_start = 0;
// 0x005AE000
ArchiveCipherParameters archive_member_parameters[8] = {
    {0x1b, 0x73, 0xaa, 0x100, 0x3800},
    {0x12, 0x43, 0xff, 0x200, 0x3e00},
    {0x35, 0x79, 0x11, 0x400, 0x3c00},
    {0x03, 0x91, 0xdd, 0x80, 0x6400},
    {0xab, 0xdc, 0xee, 0x80, 0x7000},
    {0x51, 0x9e, 0xbb, 0x100, 0x4000},
    {0xc1, 0x15, 0xcc, 0x400, 0x2c00},
    {0x99, 0x7d, 0x77, 0x80, 0x4400}};
// 0x005AE060
void* game_file_handle = INVALID_HANDLE_VALUE;
// 0x005AE078
extern const NativeGlyphPixelFormat native_glyph_pixel_formats_5ae078[7] = {
    {22, 32, 0x00000000, 0x00ff0000, 0x0000ff00, 0x000000ff},
    {21, 32, 0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff},
    {24, 16, 0x00000000, 0x00007c00, 0x000003e0, 0x0000001f},
    {23, 16, 0x00000000, 0x0000f800, 0x000007e0, 0x0000001f},
    {25, 16, 0x00008000, 0x00007c00, 0x000003e0, 0x0000001f},
    {26, 16, 0x0000f000, 0x00000f00, 0x000000f0, 0x0000000f},
    {-1, 0, 0x00000000, 0x00000000, 0x00000000, 0x00000000}};
// 0x005AE120
float native_font_outline_scale_5ae120 = 1.0f;
// 0x005AF058
std::int32_t progress_spell_defaults[114] = {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0};
// 0x005AF220
extern const std::int32_t title_spell_groups[8][13][5] = {0, 1, 2, 3, -1, 4, 5, 6, 7, -1, 8, 9, 10, 11, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 13, 14, 15, -1, 16, 17, 18, 19, -1, 20, 21, 22, 23, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 25, 26, 27, -1, 28, 29, 30, 31, -1, 32, 33, 34, 35, -1, 36, 37, 38, 39, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 41, 42, 43, -1, 44, 45, 46, 47, -1, 48, 49, 50, 51, -1, 52, 53, 54, 55, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 57, 58, 59, -1, 60, 61, 62, 63, -1, 64, 65, 66, 67, -1, 68, 69, 70, 71, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 73, 74, 75, -1, 76, 77, 78, 79, -1, 80, 81, 82, 83, -1, 84, 85, 86, 87, -1, 88, 89, 90, 91, -1, 92, 93, 94, 95, -1, 96, 97, 98, 99, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, -1, 0, 0, 0, 101, -1, 0, 0, 0, 102, -1, 0, 0, 0, 103, -1, 0, 0, 0, 104, -1, 0, 0, 0, 105, -1, 0, 0, 0, 106, -1, 0, 0, 0, 107, -1, 0, 0, 0, 108, -1, 0, 0, 0, 109, -1, 0, 0, 0, 110, -1, 0, 0, 0, 111, -1, 0, 0, 0, 112, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
// 0x005AFCFC
std::int32_t native_starting_mode_5afcfc = -1;
// 0x005AFF7C
__declspec(allocate(".data$th20names_a")) const char* name_entry_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";
// 0x005AFF80
__declspec(allocate(".data$th20names_b")) const char* player_names[2] = {
    "Reimu ",
    "Marisa"};
// 0x005AFF88
__declspec(allocate(".data$th20names_c")) const char* player_full_names[2] = {
    "\x94\x8e\x97\xed \x97\xec\x96\xb2",
    "\x96\xb6\x89J \x96\x82\x97\x9d\x8d\xb9"};
// 0x005AFF90
__declspec(allocate(".data$th20names_d")) const char* difficulty_names[6] = {
    "Easy   ",
    "Normal ",
    "Hard   ",
    "Lunatic",
    "Extra  ",
    "O.D.   "};
// 0x005AFFA8
__declspec(allocate(".data$th20names_e")) const char* stage_names[10] = {
    "test   ",
    "Stage 1",
    "Stage 2",
    "Stage 3",
    "Stage 4",
    "Stage 5",
    "Stage 6",
    "Extra  ",
    "Clear  ",
    "ExClear"};
// 0x005AFFD0
__declspec(allocate(".data$th20names_f")) const char* stage_short_names[11] = {
    "tst",
    "St1",
    "St2",
    "St3",
    "All",
    "St4",
    "St5",
    "St6",
    "Ex ",
    "All",
    "ExA"};
// 0x005AFFFC
__declspec(allocate(".data$th20names_g")) const char* shot_names[8] = {
    "Red    ",
    "Red2   ",
    "Blue   ",
    "Blue2  ",
    "Yellow ",
    "Yellow2",
    "Green  ",
    "Green2 "};
// 0x005B001C
__declspec(allocate(".data$th20names_h")) const char* replay_result_difficulty_names[7] = {
    "E ",
    "N ",
    "H ",
    "L ",
    "EX",
    "OD",
    nullptr};
// 0x005B0A50
std::int32_t title_last_selection = -1;
// 0x005B0A54
std::int32_t title_resume_selection = -1;
// 0x005B0A58
std::int32_t title_spell_selection = -1;
// 0x005B0A5C
std::int32_t title_spell_row = -1;
// 0x005B0A60
std::int32_t title_saved_difficulty = 1;
// 0x005B0A64
const char* title_demo_replays[4] = {
    "demo/demo1.rpy",
    "demo/demo2.rpy",
    "demo/demo3.rpy",
    "demo/demo4.rpy"};
// 0x005B0A74
const char* title_replay_formats[5] = {
    "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %s %2.1f%%",
    "No.%.2d -------- --/--/-- --:-- ------ ------- ------- --- ---%%",
    "%s  %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s%s %s %2.1f%%",
    "User  -------- --/--/-- --:-- ------ ------- ------- --- ---%%",
    "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s SpellPr %3d %2.1f%%"};
// 0x005B0A88
const char* title_music_spoiler_warning[8] = {
    "\x81@",
    "\x81@\x81@\x81\x96\x81\x96\x91I\x91\xf0\x82\xb5\x82\xbd\x8b\xc8\x82\xcd\x82\xdc\x82\xbe\x83Q\x81[\x83\x80\x92\x86\x82\xc5\x8d\xc4\x90\xb6\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x96\x81\x96",
    " ",
    "\x81@\x81@\x81@\x81@\x8b\xc8\x82\xcc\x83R\x83\x81\x83\x93\x83g\x82\xaa\x83l\x83^\x83o\x83\x8c\x82\xc9\x82\xc8\x82\xe9\x8b\xb0\x82\xea\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb7\x81" "B",
    "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xbb\x82\xea\x82\xc5\x82\xe0\x8d\xc4\x90\xb6\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H",
    "\x81@",
    "\x81@\x81@\x81@\x8d\xc4\x90\xb6\x82\xb5\x82\xbd\x82\xa2\x95\xfb\x82\xcd\x81" "A\x82\xe0\x82\xa4\x88\xea\x93x\x8c\x88\x92\xe8\x83{\x83^\x83\x93\x82\xf0\x89\x9f\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B",
    "\x81@\x81@\x81@\x8d\xc4\x90\xb6\x82\xb5\x82\xbd\x82\xad\x82\xc8\x82\xa2\x95\xfb\x82\xcd\x81" "A\x83J\x81[\x83\\\x83\x8b\x82\xf0\x88\xda\x93\xae\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B"};
// 0x005B0AF8
const char* archive_read_mode = "r";
// 0x005B66C8
ArchiveOwner archive_owner;
// 0x005BA4E0
GameRandom native_random_5ba4e0(2);
// 0x005BA4FC
GameRandom native_random_5ba4fc(3);
// 0x005BA518
std::int32_t native_screen_stopped_5ba518 = 0;
// 0x005C0018
Vector3 native_projection_world_position;
// 0x005C49D8
std::int32_t enemy_script_globals[4] = {};
// 0x005C49EC
std::uint32_t previous_enemy_generation = 0;
// 0x005C49F0
std::uint32_t current_enemy_generation = 0;
// 0x005C4A20
char dialogue_text::decoded_text[256] = {};
// 0x005C4B20
char native_replay_filename_5c4b20[256] = {};
// 0x005C4D30
void (*graphics_scene_draw_hook)() = nullptr;
// 0x005C4D34
void (*graphics_overlay_draw_hook)() = nullptr;
// 0x005C60F0
PlayerShotData* carried_shot_data = nullptr;
// 0x005C60FC
ReplayInf* current_replay_record = nullptr;
// 0x005C6128
std::int32_t native_stage_entry_mode_5c6128 = 0;
// 0x005C6134
std::int32_t title_saved_character = 0;
// 0x005C6138
std::int32_t title_saved_shot = 0;
// 0x005C6140
std::int32_t title_next_selection = 0;
// 0x005C6144
std::int32_t title_profile_selection = 0;
// 0x005C6148
std::uint8_t title_keyboard_keys[256] = {};
// 0x005C685C
trophy_text::Message* trophy_text::messages = nullptr;

} // namespace th20
