#include <cstddef>

namespace th20 {

// Native option label and display-mode tables in their original order.
const char* option_labels[6] = {
    "Screen",
    "BGM Vol",
    "SE Vol",
    "Key Config",
    "Default",
    "Quit",
};
const char* option_display_descriptions[10] = {
    "\x83""t\x83""\x8b""\x83""X\x83""N\x83""\x8a""\x81""[\x83""\x93""  640 * 480",
    "\x83""t\x83""\x8b""\x83""X\x83""N\x83""\x8a""\x81""[\x83""\x93""  960 * 720",
    "\x83""t\x83""\x8b""\x83""X\x83""N\x83""\x8a""\x81""[\x83""\x93"" 1280 * 960",
    "\x83""E\x83""B\x83""\x93""\x83""h\x83""E      640 * 480",
    "\x83""E\x83""B\x83""\x93""\x83""h\x83""E      960 * 720",
    "\x83""E\x83""B\x83""\x93""\x83""h\x83""E     1280 * 960",
    "\x83""E\x83""B\x83""\x93""\x83""h\x83""E     1920 * 1440",
    "\x83""E\x83""B\x83""\x93""\x83""h\x83""E     2560 * 1920",
    "\x83""{\x81""[\x83""_\x81""[\x83""\x8c""\x83""X\x83""E\x83""B\x83""\x93""\x83""h\x83""E (Dot by Dot) \x81""\x96""\x82""\xa8""\x82""\xb7""\x82""\xb7""\x82""\xdf""",
    "\x83""{\x81""[\x83""_\x81""[\x83""\x8c""\x83""X\x83""E\x83""B\x83""\x93""\x83""h\x83""E",
};

} // namespace th20
