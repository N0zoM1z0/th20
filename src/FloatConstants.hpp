#pragma once
// Floating-point constants the original code loads from .rdata.
// The compiler folds a literal into the expression (x / 2.0f becomes
// x * 0.5f), so values the original read from memory stay named loads.
// A name states the meaning when every use shares one (playfield size,
// screen size, the -999 "unset" marker); otherwise it states the value.
// The comment gives the original address.
// Some share their address with a compiler literal in the original; the
// rebuilt game keeps them as separate read-only copies.
namespace th20 {
namespace constants {
extern const double one_double;  // 0x0056C468
extern const double sixty_double;  // 0x0056C470
extern const float one;  // 0x0056C8CC
extern const float two;  // 0x0056C8D0
extern const float three;  // 0x0056C8D8
extern const float three_and_a_half;  // 0x0056C8DC
extern const float four;  // 0x0056C8E0
extern const double zero_double;  // 0x0056CD50
extern const double scheduler_poll_interval;  // 0x0056CD58
extern const double scheduler_refresh_interval;  // 0x0056CD60
extern const double frame_sleep_threshold;  // 0x0056CD70
extern const double scheduler_bias;  // 0x0056CD78
extern const double window_pacing_bias;  // 0x0056CD80
extern const double one_thousand_double;  // 0x0056CD88
extern const float sixteen;  // 0x0056CD90
extern const float thirty_two;  // 0x0056CD94
extern const float one_hundred_twenty_eight;  // 0x0056CD98
extern const float two_hundred_fifty_five;  // 0x0056CD9C
extern const float two_hundred_fifty_six;  // 0x0056CDA0
extern const float playfield_width;  // 0x0056CDA4
extern const float screen_height;  // 0x0056CDA8
extern const float screen_width;  // 0x0056CDAC
extern const float one_thousand_twenty_four;  // 0x0056CDB4
extern const float negative_five_hundred_twelve;  // 0x0056CDC0
extern const float eight;  // 0x0056D7BC
extern const float playfield_height;  // 0x0056D7C0
extern const float sixty;  // 0x0056E048
extern const float zero;  // 0x0056E0E8
extern const float half;  // 0x0056E0EC
extern const float pi;  // 0x0056E0F0
extern const float negative_one;  // 0x0056E0F4
extern const float negative_pi;  // 0x0056E0F8
extern const float one_hundredth;  // 0x0056E1A0
extern const float negative_two_hundred_fifty_six;  // 0x0056E1A4
extern const float ten;  // 0x0056E734
extern const float twenty;  // 0x0056EC8C
extern const float two_hundred;  // 0x0056EC98
extern const float fifty_eight;  // 0x0056ED10
extern const float half_playfield_height;  // 0x0056ED14
extern const float five;  // 0x0056EDD4
extern const float fifty_nine;  // 0x0056EE48
extern const float one_tenth;  // 0x0056EF28
extern const float six;  // 0x0056F00C
extern const float five_hundred_twelve;  // 0x0056F114
extern const float thirty;  // 0x0056F280
extern const float seven;  // 0x0056F7A0
extern const float nine;  // 0x0056F7A4
extern const float twelve;  // 0x0056F7A8
extern const float fourteen;  // 0x0056F7AC
extern const float twenty_three;  // 0x0056F7B0
extern const float twenty_four;  // 0x0056F7B4
extern const float thirty_five;  // 0x0056F7B8
extern const float forty_seven;  // 0x0056F7BC
extern const float negative_four;  // 0x0056F7C0
extern const float two_point_one;  // 0x0056FA20
extern const float four_point_seven;  // 0x0056FA24
extern const float sixty_four;  // 0x0056FA28
extern const float seventy;  // 0x0056FA2C
extern const float eighty;  // 0x0056FA30
extern const float one_hundred_ten;  // 0x0056FA34
extern const float eight_hundred;  // 0x0056FA3C
extern const float one_thousand_two_hundred;  // 0x0056FA40
extern const float two_thousand;  // 0x0056FA44
extern const float two_thousand_forty_eight;  // 0x0056FA48
extern const float stage_cull_distance;  // 0x0056FA4C
extern const float four_thousand_eight_hundred;  // 0x0056FA50
extern const float negative_ten;  // 0x0056FA54
extern const float negative_fifteen;  // 0x0056FA58
extern const float negative_twenty;  // 0x0056FA5C
extern const float negative_thirty;  // 0x0056FA60
extern const float negative_forty;  // 0x0056FA64
extern const float negative_fifty;  // 0x0056FA68
extern const float negative_half_playfield_width;  // 0x0056FA6C
extern const float forty_eight;  // 0x0056FB7C
extern const float one_fifth;  // 0x0056FBF8
extern const float two_point_two;  // 0x0056FD34
extern const float twenty_eight;  // 0x0056FD48
extern const float negative_sixty_four;  // 0x0056FD68
extern const float negative_playfield_width;  // 0x0056FD6C
extern const float negative_playfield_height;  // 0x0056FD70
extern const float unset_origin_limit;  // 0x0056FD74
extern const float unset_value_limit;  // 0x0056FD78
extern const float unset_value;  // 0x0056FD7C
extern const double card_tick_seconds;  // 0x0056FE60
extern const double two_double;  // 0x0056FE68
extern const double one_hundred_double;  // 0x0056FE70
extern const float ninety_six;  // 0x0056FE7C
extern const float forty;  // 0x00570560
extern const float three_quarters;  // 0x00571788
extern const float four_fifths;  // 0x00573160
extern const float negative_thirty_two;  // 0x00576360
extern const float one_hundred_twelve;  // literal 0x42e00000
extern const float one_hundred_ninety_one;  // literal 0x433f0000
extern const float one_hundred_sixty;  // literal 0x43200000
extern const float fifty_six;  // literal 0x42600000
extern const float one_hundred_ninety_two;  // literal 0x43400000
extern const float nineteen_twentieths;  // literal 0x3f733333
} // namespace constants
} // namespace th20
