#include "BulletStyle.hpp"

namespace th20 {
// The native shared palette is mutable, file-backed data. The style
// aggregate reads these entries during dynamic initialization.
std::uint32_t bullet_palette[16] = {
    0x808080u, 0xff0000u, 0xff8080u, 0xff00ffu,
    0xff80ffu, 0x0000ffu, 0x8080ffu, 0x0080ffu,
    0x80d0ffu, 0x00ff00u, 0x80ff80u, 0xd0ffd0u,
    0xffff00u, 0xffff80u, 0xffd080u, 0xffffffu,
};

// Preserve the physical type and color order, including the native
// zero-filled tails and the disabled script entries. Palette expressions
// are intentional runtime reads rather than copied packed colors.
BulletStyle bullet_styles[50];

namespace {
// Populate the BSS owner during C++ static initialization, before any
// consumer runs. The separate object prevents partial static initialization
// of the first record by newer MSVC versions.
struct BulletStyleInitializer {
    BulletStyleInitializer() {
        // Type 0
        bullet_styles[0] = { 37, {
            {{0, 323, 336, 164, bullet_palette[0]}},
            {{1, 324, 337, 167, bullet_palette[1]}},
            {{2, 324, 338, 170, bullet_palette[2]}},
            {{3, 325, 339, 173, bullet_palette[3]}},
            {{4, 325, 340, 176, bullet_palette[4]}},
            {{5, 326, 341, 179, bullet_palette[5]}},
            {{6, 326, 342, 182, bullet_palette[6]}},
            {{7, 327, 343, 185, bullet_palette[7]}},
            {{8, 327, 344, 188, bullet_palette[8]}},
            {{9, 328, 345, 191, bullet_palette[9]}},
            {{10, 328, 346, 194, bullet_palette[10]}},
            {{11, 328, 347, 197, bullet_palette[11]}},
            {{12, 329, 348, 200, bullet_palette[12]}},
            {{13, 329, 349, 203, bullet_palette[13]}},
            {{14, 329, 350, 206, bullet_palette[14]}},
            {{15, 330, 351, 209, bullet_palette[15]}},
        }, 2.4f, 5, BulletCancelBehavior::color_entry_script, 6, 114 };
        // Type 1
        bullet_styles[1] = { 38, {
            {{0, 323, 336, 164, bullet_palette[0]}},
            {{1, 324, 337, 167, bullet_palette[1]}},
            {{2, 324, 338, 170, bullet_palette[2]}},
            {{3, 325, 339, 173, bullet_palette[3]}},
            {{4, 325, 340, 176, bullet_palette[4]}},
            {{5, 326, 341, 179, bullet_palette[5]}},
            {{6, 326, 342, 182, bullet_palette[6]}},
            {{7, 327, 343, 185, bullet_palette[7]}},
            {{8, 327, 344, 188, bullet_palette[8]}},
            {{9, 328, 345, 191, bullet_palette[9]}},
            {{10, 328, 346, 194, bullet_palette[10]}},
            {{11, 328, 347, 197, bullet_palette[11]}},
            {{12, 329, 348, 200, bullet_palette[12]}},
            {{13, 329, 349, 203, bullet_palette[13]}},
            {{14, 329, 350, 206, bullet_palette[14]}},
            {{15, 330, 351, 209, bullet_palette[15]}},
        }, 2.4f, 5, BulletCancelBehavior::color_entry_script, 6, 114 };
        // Type 2
        bullet_styles[2] = { 39, {
            {{16, 323, 336, 212, bullet_palette[0]}},
            {{17, 324, 337, 215, bullet_palette[1]}},
            {{18, 324, 338, 218, bullet_palette[2]}},
            {{19, 325, 339, 221, bullet_palette[3]}},
            {{20, 325, 340, 224, bullet_palette[4]}},
            {{21, 326, 341, 227, bullet_palette[5]}},
            {{22, 326, 342, 230, bullet_palette[6]}},
            {{23, 327, 343, 233, bullet_palette[7]}},
            {{24, 327, 344, 236, bullet_palette[8]}},
            {{25, 328, 345, 239, bullet_palette[9]}},
            {{26, 328, 346, 242, bullet_palette[10]}},
            {{27, 328, 347, 245, bullet_palette[11]}},
            {{28, 329, 348, 248, bullet_palette[12]}},
            {{29, 329, 349, 251, bullet_palette[13]}},
            {{30, 329, 350, 254, bullet_palette[14]}},
            {{31, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 5, BulletCancelBehavior::color_entry_script, 6, 114 };
        // Type 3
        bullet_styles[3] = { 40, {
            {{48, 323, 336, 212, bullet_palette[0]}},
            {{49, 324, 337, 215, bullet_palette[1]}},
            {{50, 324, 338, 218, bullet_palette[2]}},
            {{51, 325, 339, 221, bullet_palette[3]}},
            {{52, 325, 340, 224, bullet_palette[4]}},
            {{53, 326, 341, 227, bullet_palette[5]}},
            {{54, 326, 342, 230, bullet_palette[6]}},
            {{55, 327, 343, 233, bullet_palette[7]}},
            {{56, 327, 344, 236, bullet_palette[8]}},
            {{57, 328, 345, 239, bullet_palette[9]}},
            {{58, 328, 346, 242, bullet_palette[10]}},
            {{59, 328, 347, 245, bullet_palette[11]}},
            {{60, 329, 348, 248, bullet_palette[12]}},
            {{61, 329, 349, 251, bullet_palette[13]}},
            {{62, 329, 350, 254, bullet_palette[14]}},
            {{63, 330, 351, 257, bullet_palette[15]}},
        }, 2.0f, 5, BulletCancelBehavior::color_entry_script, 6, 114 };
        // Type 4
        bullet_styles[4] = { 41, {
            {{64, 323, 336, 212, bullet_palette[0]}},
            {{65, 324, 337, 215, bullet_palette[1]}},
            {{66, 324, 338, 218, bullet_palette[2]}},
            {{67, 325, 339, 221, bullet_palette[3]}},
            {{68, 325, 340, 224, bullet_palette[4]}},
            {{69, 326, 341, 227, bullet_palette[5]}},
            {{70, 326, 342, 230, bullet_palette[6]}},
            {{71, 327, 343, 233, bullet_palette[7]}},
            {{72, 327, 344, 236, bullet_palette[8]}},
            {{73, 328, 345, 239, bullet_palette[9]}},
            {{74, 328, 346, 242, bullet_palette[10]}},
            {{75, 328, 347, 245, bullet_palette[11]}},
            {{76, 329, 348, 248, bullet_palette[12]}},
            {{77, 329, 349, 251, bullet_palette[13]}},
            {{78, 329, 350, 254, bullet_palette[14]}},
            {{79, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 5
        bullet_styles[5] = { 42, {
            {{80, 323, 336, 212, bullet_palette[0]}},
            {{81, 324, 337, 215, bullet_palette[1]}},
            {{82, 324, 338, 218, bullet_palette[2]}},
            {{83, 325, 339, 221, bullet_palette[3]}},
            {{84, 325, 340, 224, bullet_palette[4]}},
            {{85, 326, 341, 227, bullet_palette[5]}},
            {{86, 326, 342, 230, bullet_palette[6]}},
            {{87, 327, 343, 233, bullet_palette[7]}},
            {{88, 327, 344, 236, bullet_palette[8]}},
            {{89, 328, 345, 239, bullet_palette[9]}},
            {{90, 328, 346, 242, bullet_palette[10]}},
            {{91, 328, 347, 245, bullet_palette[11]}},
            {{92, 329, 348, 248, bullet_palette[12]}},
            {{93, 329, 349, 251, bullet_palette[13]}},
            {{94, 329, 350, 254, bullet_palette[14]}},
            {{95, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 6
        bullet_styles[6] = { 43, {
            {{96, 323, 336, 212, bullet_palette[0]}},
            {{97, 324, 337, 215, bullet_palette[1]}},
            {{98, 324, 338, 218, bullet_palette[2]}},
            {{99, 325, 339, 221, bullet_palette[3]}},
            {{100, 325, 340, 224, bullet_palette[4]}},
            {{101, 326, 341, 227, bullet_palette[5]}},
            {{102, 326, 342, 230, bullet_palette[6]}},
            {{103, 327, 343, 233, bullet_palette[7]}},
            {{104, 327, 344, 236, bullet_palette[8]}},
            {{105, 328, 345, 239, bullet_palette[9]}},
            {{106, 328, 346, 242, bullet_palette[10]}},
            {{107, 328, 347, 245, bullet_palette[11]}},
            {{108, 329, 348, 248, bullet_palette[12]}},
            {{109, 329, 349, 251, bullet_palette[13]}},
            {{110, 329, 350, 254, bullet_palette[14]}},
            {{111, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 7
        bullet_styles[7] = { 44, {
            {{112, 323, 336, 212, bullet_palette[0]}},
            {{113, 324, 337, 215, bullet_palette[1]}},
            {{114, 324, 338, 218, bullet_palette[2]}},
            {{115, 325, 339, 221, bullet_palette[3]}},
            {{116, 325, 340, 224, bullet_palette[4]}},
            {{117, 326, 341, 227, bullet_palette[5]}},
            {{118, 326, 342, 230, bullet_palette[6]}},
            {{119, 327, 343, 233, bullet_palette[7]}},
            {{120, 327, 344, 236, bullet_palette[8]}},
            {{121, 328, 345, 239, bullet_palette[9]}},
            {{122, 328, 346, 242, bullet_palette[10]}},
            {{123, 328, 347, 245, bullet_palette[11]}},
            {{124, 329, 348, 248, bullet_palette[12]}},
            {{125, 329, 349, 251, bullet_palette[13]}},
            {{126, 329, 350, 254, bullet_palette[14]}},
            {{127, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 8
        bullet_styles[8] = { 45, {
            {{128, 323, 336, 212, bullet_palette[0]}},
            {{129, 324, 337, 215, bullet_palette[1]}},
            {{130, 324, 338, 218, bullet_palette[2]}},
            {{131, 325, 339, 221, bullet_palette[3]}},
            {{132, 325, 340, 224, bullet_palette[4]}},
            {{133, 326, 341, 227, bullet_palette[5]}},
            {{134, 326, 342, 230, bullet_palette[6]}},
            {{135, 327, 343, 233, bullet_palette[7]}},
            {{136, 327, 344, 236, bullet_palette[8]}},
            {{137, 328, 345, 239, bullet_palette[9]}},
            {{138, 328, 346, 242, bullet_palette[10]}},
            {{139, 328, 347, 245, bullet_palette[11]}},
            {{140, 329, 348, 248, bullet_palette[12]}},
            {{141, 329, 349, 251, bullet_palette[13]}},
            {{142, 329, 350, 254, bullet_palette[14]}},
            {{143, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 9
        bullet_styles[9] = { 46, {
            {{160, 323, 336, 212, bullet_palette[0]}},
            {{161, 324, 337, 215, bullet_palette[1]}},
            {{162, 324, 338, 218, bullet_palette[2]}},
            {{163, 325, 339, 221, bullet_palette[3]}},
            {{164, 325, 340, 224, bullet_palette[4]}},
            {{165, 326, 341, 227, bullet_palette[5]}},
            {{166, 326, 342, 230, bullet_palette[6]}},
            {{167, 327, 343, 233, bullet_palette[7]}},
            {{168, 327, 344, 236, bullet_palette[8]}},
            {{169, 328, 345, 239, bullet_palette[9]}},
            {{170, 328, 346, 242, bullet_palette[10]}},
            {{171, 328, 347, 245, bullet_palette[11]}},
            {{172, 329, 348, 248, bullet_palette[12]}},
            {{173, 329, 349, 251, bullet_palette[13]}},
            {{174, 329, 350, 254, bullet_palette[14]}},
            {{175, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 10
        bullet_styles[10] = { 47, {
            {{176, 323, 336, 212, bullet_palette[0]}},
            {{177, 324, 337, 215, bullet_palette[1]}},
            {{178, 324, 338, 218, bullet_palette[2]}},
            {{179, 325, 339, 221, bullet_palette[3]}},
            {{180, 325, 340, 224, bullet_palette[4]}},
            {{181, 326, 341, 227, bullet_palette[5]}},
            {{182, 326, 342, 230, bullet_palette[6]}},
            {{183, 327, 343, 233, bullet_palette[7]}},
            {{184, 327, 344, 236, bullet_palette[8]}},
            {{185, 328, 345, 239, bullet_palette[9]}},
            {{186, 328, 346, 242, bullet_palette[10]}},
            {{187, 328, 347, 245, bullet_palette[11]}},
            {{188, 329, 348, 248, bullet_palette[12]}},
            {{189, 329, 349, 251, bullet_palette[13]}},
            {{190, 329, 350, 254, bullet_palette[14]}},
            {{191, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 11
        bullet_styles[11] = { 48, {
            {{208, 323, 336, 212, bullet_palette[0]}},
            {{209, 324, 337, 215, bullet_palette[1]}},
            {{210, 324, 338, 218, bullet_palette[2]}},
            {{211, 325, 339, 221, bullet_palette[3]}},
            {{212, 325, 340, 224, bullet_palette[4]}},
            {{213, 326, 341, 227, bullet_palette[5]}},
            {{214, 326, 342, 230, bullet_palette[6]}},
            {{215, 327, 343, 233, bullet_palette[7]}},
            {{216, 327, 344, 236, bullet_palette[8]}},
            {{217, 328, 345, 239, bullet_palette[9]}},
            {{218, 328, 346, 242, bullet_palette[10]}},
            {{219, 328, 347, 245, bullet_palette[11]}},
            {{220, 329, 348, 248, bullet_palette[12]}},
            {{221, 329, 349, 251, bullet_palette[13]}},
            {{222, 329, 350, 254, bullet_palette[14]}},
            {{223, 330, 351, 257, bullet_palette[15]}},
        }, 2.8f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 12
        bullet_styles[12] = { 49, {
            {{224, 323, 336, 212, bullet_palette[0]}},
            {{225, 324, 337, 215, bullet_palette[1]}},
            {{226, 324, 338, 218, bullet_palette[2]}},
            {{227, 325, 339, 221, bullet_palette[3]}},
            {{228, 325, 340, 224, bullet_palette[4]}},
            {{229, 326, 341, 227, bullet_palette[5]}},
            {{230, 326, 342, 230, bullet_palette[6]}},
            {{231, 327, 343, 233, bullet_palette[7]}},
            {{232, 327, 344, 236, bullet_palette[8]}},
            {{233, 328, 345, 239, bullet_palette[9]}},
            {{234, 328, 346, 242, bullet_palette[10]}},
            {{235, 328, 347, 245, bullet_palette[11]}},
            {{236, 329, 348, 248, bullet_palette[12]}},
            {{237, 329, 349, 251, bullet_palette[13]}},
            {{238, 329, 350, 254, bullet_palette[14]}},
            {{239, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 13
        bullet_styles[13] = { 50, {
            {{240, 323, 336, 212, bullet_palette[0]}},
            {{241, 324, 337, 215, bullet_palette[1]}},
            {{242, 324, 338, 218, bullet_palette[2]}},
            {{243, 325, 339, 221, bullet_palette[3]}},
            {{244, 325, 340, 224, bullet_palette[4]}},
            {{245, 326, 341, 227, bullet_palette[5]}},
            {{246, 326, 342, 230, bullet_palette[6]}},
            {{247, 327, 343, 233, bullet_palette[7]}},
            {{248, 327, 344, 236, bullet_palette[8]}},
            {{249, 328, 345, 239, bullet_palette[9]}},
            {{250, 328, 346, 242, bullet_palette[10]}},
            {{251, 328, 347, 245, bullet_palette[11]}},
            {{252, 329, 348, 248, bullet_palette[12]}},
            {{253, 329, 349, 251, bullet_palette[13]}},
            {{254, 329, 350, 254, bullet_palette[14]}},
            {{255, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 14
        bullet_styles[14] = { 51, {
            {{256, 323, 336, 212, bullet_palette[0]}},
            {{257, 324, 337, 215, bullet_palette[1]}},
            {{258, 324, 338, 218, bullet_palette[2]}},
            {{259, 325, 339, 221, bullet_palette[3]}},
            {{260, 325, 340, 224, bullet_palette[4]}},
            {{261, 326, 341, 227, bullet_palette[5]}},
            {{262, 326, 342, 230, bullet_palette[6]}},
            {{263, 327, 343, 233, bullet_palette[7]}},
            {{264, 327, 344, 236, bullet_palette[8]}},
            {{265, 328, 345, 239, bullet_palette[9]}},
            {{266, 328, 346, 242, bullet_palette[10]}},
            {{267, 328, 347, 245, bullet_palette[11]}},
            {{268, 329, 348, 248, bullet_palette[12]}},
            {{269, 329, 349, 251, bullet_palette[13]}},
            {{270, 329, 350, 254, bullet_palette[14]}},
            {{271, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 15
        bullet_styles[15] = { 52, {
            {{272, 323, 336, 212, bullet_palette[0]}},
            {{273, 324, 337, 215, bullet_palette[1]}},
            {{274, 324, 338, 218, bullet_palette[2]}},
            {{275, 325, 339, 221, bullet_palette[3]}},
            {{276, 325, 340, 224, bullet_palette[4]}},
            {{277, 326, 341, 227, bullet_palette[5]}},
            {{278, 326, 342, 230, bullet_palette[6]}},
            {{279, 327, 343, 233, bullet_palette[7]}},
            {{280, 327, 344, 236, bullet_palette[8]}},
            {{281, 328, 345, 239, bullet_palette[9]}},
            {{282, 328, 346, 242, bullet_palette[10]}},
            {{283, 328, 347, 245, bullet_palette[11]}},
            {{284, 329, 348, 248, bullet_palette[12]}},
            {{285, 329, 349, 251, bullet_palette[13]}},
            {{286, 329, 350, 254, bullet_palette[14]}},
            {{287, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 4, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 16
        bullet_styles[16] = { 53, {
            {{288, 323, 336, 212, bullet_palette[0]}},
            {{289, 324, 337, 215, bullet_palette[1]}},
            {{290, 324, 338, 218, bullet_palette[2]}},
            {{291, 325, 339, 221, bullet_palette[3]}},
            {{292, 325, 340, 224, bullet_palette[4]}},
            {{293, 326, 341, 227, bullet_palette[5]}},
            {{294, 326, 342, 230, bullet_palette[6]}},
            {{295, 327, 343, 233, bullet_palette[7]}},
            {{296, 327, 344, 236, bullet_palette[8]}},
            {{297, 328, 345, 239, bullet_palette[9]}},
            {{298, 328, 346, 242, bullet_palette[10]}},
            {{299, 328, 347, 245, bullet_palette[11]}},
            {{300, 329, 348, 248, bullet_palette[12]}},
            {{301, 329, 349, 251, bullet_palette[13]}},
            {{302, 329, 350, 254, bullet_palette[14]}},
            {{303, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 6, 0 };
        // Type 17
        bullet_styles[17] = { 54, {
            {{320, 329, 340, 224, bullet_palette[4]}},
            {{321, 330, 336, 212, bullet_palette[0]}},
            {{322, 324, 337, 215, bullet_palette[1]}},
        }, 4.0f, 3, BulletCancelBehavior::color_index_pair, 6, 0 };
        // Type 18
        bullet_styles[18] = { 74, {
            {{368, 323, 0, 260, bullet_palette[0]}},
            {{369, 324, 0, 263, bullet_palette[2]}},
            {{370, 325, 0, 266, bullet_palette[4]}},
            {{371, 326, 0, 269, bullet_palette[6]}},
            {{372, 327, 0, 272, bullet_palette[8]}},
            {{373, 328, 0, 275, bullet_palette[10]}},
            {{374, 329, 0, 278, bullet_palette[13]}},
            {{375, 330, 0, 281, bullet_palette[15]}},
        }, 8.5f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 19
        bullet_styles[19] = { 75, {
            {{376, 323, 0, 260, bullet_palette[0]}},
            {{377, 324, 0, 263, bullet_palette[2]}},
            {{378, 325, 0, 266, bullet_palette[4]}},
            {{379, 326, 0, 269, bullet_palette[6]}},
            {{380, 327, 0, 272, bullet_palette[8]}},
            {{381, 328, 0, 275, bullet_palette[10]}},
            {{382, 329, 0, 278, bullet_palette[13]}},
            {{383, 330, 0, 281, bullet_palette[15]}},
        }, 8.5f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 20
        bullet_styles[20] = { 76, {
            {{392, 323, 0, 260, bullet_palette[0]}},
            {{393, 324, 0, 263, bullet_palette[2]}},
            {{394, 325, 0, 266, bullet_palette[4]}},
            {{395, 326, 0, 269, bullet_palette[6]}},
            {{396, 327, 0, 272, bullet_palette[8]}},
            {{397, 328, 0, 275, bullet_palette[10]}},
            {{398, 329, 0, 278, bullet_palette[13]}},
            {{399, 330, 0, 281, bullet_palette[15]}},
        }, 6.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 21
        bullet_styles[21] = { 77, {
            {{400, 323, 0, 260, bullet_palette[0]}},
            {{401, 324, 0, 263, bullet_palette[2]}},
            {{402, 325, 0, 266, bullet_palette[4]}},
            {{403, 326, 0, 269, bullet_palette[6]}},
            {{404, 327, 0, 272, bullet_palette[8]}},
            {{405, 328, 0, 275, bullet_palette[10]}},
            {{406, 329, 0, 278, bullet_palette[13]}},
            {{407, 330, 0, 281, bullet_palette[15]}},
        }, 6.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 22
        bullet_styles[22] = { 78, {
            {{408, 323, 0, 260, bullet_palette[0]}},
            {{409, 324, 0, 263, bullet_palette[2]}},
            {{410, 325, 0, 266, bullet_palette[4]}},
            {{411, 326, 0, 269, bullet_palette[6]}},
            {{412, 327, 0, 272, bullet_palette[8]}},
            {{413, 328, 0, 275, bullet_palette[10]}},
            {{414, 329, 0, 278, bullet_palette[13]}},
            {{415, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 23
        bullet_styles[23] = { 79, {
            {{416, 323, 0, 260, bullet_palette[0]}},
            {{417, 324, 0, 263, bullet_palette[2]}},
            {{418, 325, 0, 266, bullet_palette[4]}},
            {{419, 326, 0, 269, bullet_palette[6]}},
            {{420, 327, 0, 272, bullet_palette[8]}},
            {{421, 328, 0, 275, bullet_palette[10]}},
            {{422, 329, 0, 278, bullet_palette[13]}},
            {{423, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 24
        bullet_styles[24] = { 80, {
            {{424, 323, 0, 260, bullet_palette[0]}},
            {{425, 324, 0, 263, bullet_palette[2]}},
            {{426, 325, 0, 266, bullet_palette[4]}},
            {{427, 326, 0, 269, bullet_palette[6]}},
            {{428, 327, 0, 272, bullet_palette[8]}},
            {{429, 328, 0, 275, bullet_palette[10]}},
            {{430, 329, 0, 278, bullet_palette[13]}},
            {{431, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 25
        bullet_styles[25] = { 110, {
            {{0xffffffffu, 0xffffffffu, 0, 266, bullet_palette[4]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 6.0f, 2, BulletCancelBehavior::fixed_red_large_cancel, 12, 0 };
        // Type 26
        bullet_styles[26] = { 111, {
            {{0xffffffffu, 0xffffffffu, 0, 263, bullet_palette[2]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 6.0f, 2, BulletCancelBehavior::fixed_magenta_large_cancel, 12, 0 };
        // Type 27
        bullet_styles[27] = { 112, {
            {{0xffffffffu, 0xffffffffu, 0, 269, bullet_palette[6]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 2, BulletCancelBehavior::fixed_blue_large_cancel, 12, 0 };
        // Type 28
        bullet_styles[28] = { 113, {
            {{0xffffffffu, 0xffffffffu, 0, 278, bullet_palette[13]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 2, BulletCancelBehavior::fixed_yellow_large_cancel, 12, 0 };
        // Type 29
        bullet_styles[29] = { 83, {
            {{444, 323, 0, 260, bullet_palette[0]}},
            {{445, 324, 0, 263, bullet_palette[2]}},
            {{446, 325, 0, 266, bullet_palette[4]}},
            {{447, 326, 0, 269, bullet_palette[6]}},
            {{448, 327, 0, 272, bullet_palette[8]}},
            {{449, 328, 0, 275, bullet_palette[10]}},
            {{450, 329, 0, 278, bullet_palette[13]}},
            {{451, 330, 0, 281, bullet_palette[15]}},
        }, 10.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 30
        bullet_styles[30] = { 81, {
            {{384, 323, 0, 260, bullet_palette[0]}},
            {{385, 324, 0, 263, bullet_palette[2]}},
            {{386, 325, 0, 266, bullet_palette[4]}},
            {{387, 326, 0, 269, bullet_palette[6]}},
            {{388, 327, 0, 272, bullet_palette[8]}},
            {{389, 328, 0, 275, bullet_palette[10]}},
            {{390, 329, 0, 278, bullet_palette[13]}},
            {{391, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 31
        bullet_styles[31] = { 84, {
            {{452, 323, 0, 260, bullet_palette[0]}},
            {{453, 324, 0, 263, bullet_palette[2]}},
            {{454, 325, 0, 266, bullet_palette[4]}},
            {{455, 326, 0, 269, bullet_palette[6]}},
            {{456, 327, 0, 272, bullet_palette[8]}},
            {{457, 328, 0, 275, bullet_palette[10]}},
            {{458, 329, 0, 278, bullet_palette[13]}},
            {{459, 330, 0, 281, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 32
        bullet_styles[32] = { 82, {
            {{432, 0, 0, 284, bullet_palette[2]}},
            {{433, 0, 0, 287, bullet_palette[6]}},
            {{434, 0, 0, 290, bullet_palette[10]}},
            {{435, 0, 0, 293, bullet_palette[13]}},
        }, 14.0f, 0, BulletCancelBehavior::color_entry_script, 60, 0 };
        // Type 33
        bullet_styles[33] = { 318, {
            {{548, 0, 0, 260, bullet_palette[0]}},
            {{549, 0, 0, 263, bullet_palette[2]}},
            {{550, 0, 0, 266, bullet_palette[4]}},
            {{551, 0, 0, 269, bullet_palette[6]}},
            {{552, 0, 0, 272, bullet_palette[8]}},
            {{553, 0, 0, 275, bullet_palette[10]}},
            {{554, 0, 0, 278, bullet_palette[13]}},
            {{555, 0, 0, 281, bullet_palette[15]}},
        }, 12.0f, 2, BulletCancelBehavior::color_entry_script, 60, 0 };
        // Type 34
        bullet_styles[34] = { 109, {
            {{468, 323, 336, 212, bullet_palette[0]}},
            {{469, 324, 337, 215, bullet_palette[1]}},
            {{470, 324, 338, 218, bullet_palette[2]}},
            {{471, 325, 339, 221, bullet_palette[3]}},
            {{472, 325, 340, 224, bullet_palette[4]}},
            {{473, 326, 341, 227, bullet_palette[5]}},
            {{474, 326, 342, 230, bullet_palette[6]}},
            {{475, 327, 343, 233, bullet_palette[7]}},
            {{476, 327, 344, 236, bullet_palette[8]}},
            {{477, 328, 345, 239, bullet_palette[9]}},
            {{478, 328, 346, 242, bullet_palette[10]}},
            {{479, 328, 347, 245, bullet_palette[11]}},
            {{480, 329, 348, 248, bullet_palette[12]}},
            {{481, 329, 349, 251, bullet_palette[13]}},
            {{482, 329, 350, 254, bullet_palette[14]}},
            {{483, 330, 351, 257, bullet_palette[15]}},
        }, 2.4f, 5, BulletCancelBehavior::color_entry_script, 8, 0 };
        // Type 35
        bullet_styles[35] = { 55, {
            {{144, 323, 336, 212, bullet_palette[0]}},
            {{145, 324, 337, 215, bullet_palette[1]}},
            {{146, 324, 338, 218, bullet_palette[2]}},
            {{147, 325, 339, 221, bullet_palette[3]}},
            {{148, 325, 340, 224, bullet_palette[4]}},
            {{149, 326, 341, 227, bullet_palette[5]}},
            {{150, 326, 342, 230, bullet_palette[6]}},
            {{151, 327, 343, 233, bullet_palette[7]}},
            {{152, 327, 344, 236, bullet_palette[8]}},
            {{153, 328, 345, 239, bullet_palette[9]}},
            {{154, 328, 346, 242, bullet_palette[10]}},
            {{155, 328, 347, 245, bullet_palette[11]}},
            {{156, 329, 348, 248, bullet_palette[12]}},
            {{157, 329, 349, 251, bullet_palette[13]}},
            {{158, 329, 350, 254, bullet_palette[14]}},
            {{159, 330, 351, 257, bullet_palette[15]}},
        }, 3.2f, 4, BulletCancelBehavior::color_entry_script, 8, 0 };
        // Type 36
        bullet_styles[36] = { 56, {
            {{192, 323, 336, 212, bullet_palette[0]}},
            {{193, 324, 337, 215, bullet_palette[1]}},
            {{194, 324, 338, 218, bullet_palette[2]}},
            {{195, 325, 339, 221, bullet_palette[3]}},
            {{196, 325, 340, 224, bullet_palette[4]}},
            {{197, 326, 341, 227, bullet_palette[5]}},
            {{198, 326, 342, 230, bullet_palette[6]}},
            {{199, 327, 343, 233, bullet_palette[7]}},
            {{200, 327, 344, 236, bullet_palette[8]}},
            {{201, 328, 345, 239, bullet_palette[9]}},
            {{202, 328, 346, 242, bullet_palette[10]}},
            {{203, 328, 347, 245, bullet_palette[11]}},
            {{204, 329, 348, 248, bullet_palette[12]}},
            {{205, 329, 349, 251, bullet_palette[13]}},
            {{206, 329, 350, 254, bullet_palette[14]}},
            {{207, 330, 351, 257, bullet_palette[15]}},
        }, 3.2f, 4, BulletCancelBehavior::color_entry_script, 8, 0 };
        // Type 37
        bullet_styles[37] = { 57, {
            {{304, 323, 336, 212, bullet_palette[0]}},
            {{305, 324, 337, 215, bullet_palette[1]}},
            {{306, 324, 338, 218, bullet_palette[2]}},
            {{307, 325, 339, 221, bullet_palette[3]}},
            {{308, 325, 340, 224, bullet_palette[4]}},
            {{309, 326, 341, 227, bullet_palette[5]}},
            {{310, 326, 342, 230, bullet_palette[6]}},
            {{311, 327, 343, 233, bullet_palette[7]}},
            {{312, 327, 344, 236, bullet_palette[8]}},
            {{313, 328, 345, 239, bullet_palette[9]}},
            {{314, 328, 346, 242, bullet_palette[10]}},
            {{315, 328, 347, 245, bullet_palette[11]}},
            {{316, 329, 348, 248, bullet_palette[12]}},
            {{317, 329, 349, 251, bullet_palette[13]}},
            {{318, 329, 350, 254, bullet_palette[14]}},
            {{319, 330, 351, 257, bullet_palette[15]}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 8, 0 };
        // Type 38
        bullet_styles[38] = { 161, {
            {{352, 0xffffffffu, 336, 212, 0}},
            {{353, 0xffffffffu, 337, 215, 1}},
            {{354, 0xffffffffu, 338, 218, 2}},
            {{355, 0xffffffffu, 339, 221, 3}},
            {{356, 0xffffffffu, 340, 224, 4}},
            {{357, 0xffffffffu, 341, 227, 5}},
            {{358, 0xffffffffu, 342, 230, 6}},
            {{359, 0xffffffffu, 343, 233, 7}},
            {{360, 0xffffffffu, 344, 236, 8}},
            {{361, 0xffffffffu, 345, 239, 9}},
            {{362, 0xffffffffu, 346, 242, 10}},
            {{363, 0xffffffffu, 347, 245, 11}},
            {{364, 0xffffffffu, 348, 248, 12}},
            {{365, 0xffffffffu, 349, 251, 13}},
            {{366, 0xffffffffu, 350, 254, 14}},
            {{367, 0xffffffffu, 351, 257, 15}},
        }, 4.0f, 2, BulletCancelBehavior::color_entry_script, 30, 0 };
        // Type 39
        bullet_styles[39] = { 320, {
            {{0xffffffffu, 0xffffffffu, 0, 263, bullet_palette[2]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 40
        bullet_styles[40] = { 321, {
            {{0xffffffffu, 0xffffffffu, 0, 269, bullet_palette[6]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 41
        bullet_styles[41] = { 322, {
            {{0xffffffffu, 0xffffffffu, 0, 278, bullet_palette[13]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 42
        bullet_styles[42] = { 323, {
            {{0xffffffffu, 0xffffffffu, 0, 266, bullet_palette[4]}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
            {{0xffffffffu, 0xffffffffu, 0xffffffffu}},
        }, 4.0f, 3, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 43
        bullet_styles[43] = { 324, {
            {{568, 323, 0, 260, bullet_palette[0]}},
            {{569, 324, 0, 263, bullet_palette[2]}},
            {{570, 325, 0, 266, bullet_palette[4]}},
            {{571, 326, 0, 269, bullet_palette[6]}},
            {{572, 327, 0, 272, bullet_palette[8]}},
            {{573, 328, 0, 275, bullet_palette[10]}},
            {{574, 329, 0, 278, bullet_palette[13]}},
            {{575, 330, 0, 281, bullet_palette[15]}},
        }, 5.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 44
        bullet_styles[44] = { 329, {
            {{596, 323, 0, 260, bullet_palette[0]}},
            {{597, 324, 0, 263, bullet_palette[2]}},
            {{598, 325, 0, 266, bullet_palette[4]}},
            {{599, 326, 0, 269, bullet_palette[6]}},
            {{600, 327, 0, 272, bullet_palette[8]}},
            {{601, 328, 0, 275, bullet_palette[10]}},
            {{602, 329, 0, 278, bullet_palette[13]}},
            {{603, 330, 0, 281, bullet_palette[15]}},
        }, 10.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 45
        bullet_styles[45] = { 330, {
            {{604, 323, 0, 260, bullet_palette[0]}},
            {{605, 324, 0, 263, bullet_palette[2]}},
            {{606, 325, 0, 266, bullet_palette[4]}},
            {{607, 326, 0, 269, bullet_palette[6]}},
            {{608, 327, 0, 272, bullet_palette[8]}},
            {{609, 328, 0, 275, bullet_palette[10]}},
            {{610, 329, 0, 278, bullet_palette[13]}},
            {{611, 330, 0, 281, bullet_palette[15]}},
        }, 10.0f, 1, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 46
        bullet_styles[46] = { 331, {
            {{612, 0, 0, 284, 2}},
            {{613, 0, 0, 287, 6}},
            {{614, 0, 0, 290, 10}},
            {{615, 0, 0, 293, 13}},
        }, 28.0f, 0, BulletCancelBehavior::color_entry_script, 60, 0 };
        // Type 47
        bullet_styles[47] = { 332, {
            {{612, 0, 0, 284, 2}},
            {{613, 0, 0, 287, 6}},
            {{614, 0, 0, 290, 10}},
            {{615, 0, 0, 293, 13}},
        }, 28.0f, 0, BulletCancelBehavior::color_entry_script, 60, 0 };
        // Type 48
        bullet_styles[48] = { 325, {
            {{576, 323, 0, 260, bullet_palette[0]}},
            {{577, 324, 0, 263, bullet_palette[2]}},
            {{578, 325, 0, 266, bullet_palette[4]}},
            {{579, 326, 0, 269, bullet_palette[6]}},
            {{580, 327, 0, 272, bullet_palette[8]}},
            {{581, 328, 0, 275, bullet_palette[10]}},
            {{582, 329, 0, 278, bullet_palette[13]}},
            {{583, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
        // Type 49
        bullet_styles[49] = { 326, {
            {{584, 323, 0, 260, bullet_palette[0]}},
            {{585, 324, 0, 263, bullet_palette[2]}},
            {{586, 325, 0, 266, bullet_palette[4]}},
            {{587, 326, 0, 269, bullet_palette[6]}},
            {{588, 327, 0, 272, bullet_palette[8]}},
            {{589, 328, 0, 275, bullet_palette[10]}},
            {{590, 329, 0, 278, bullet_palette[13]}},
            {{591, 330, 0, 281, bullet_palette[15]}},
        }, 7.0f, 2, BulletCancelBehavior::color_entry_script, 12, 0 };
    }
};
BulletStyleInitializer initialize_bullet_styles;
} // namespace

} // namespace th20
