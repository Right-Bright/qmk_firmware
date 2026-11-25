/*******************************************************************************
 * Size: 8 px
 * Bpp: 1
 * Opts: --bpp 1 --size 8 --no-compress --stride 1 --align 1 --font VT323-Regular.ttf --range 32-255 --format lvgl -o lv_font_vt323_8.c
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif



#ifndef LV_FONT_VT323_8
#define LV_FONT_VT323_8 1
#endif

#if LV_FONT_VT323_8

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xf0,

    /* U+0022 "\"" */
    0xc0,

    /* U+0023 "#" */
    0xfb, 0x80,

    /* U+0024 "$" */
    0x5d, 0xbe, 0x80,

    /* U+0025 "%" */
    0xe9, 0xd0,

    /* U+0026 "&" */
    0x4e, 0xb0,

    /* U+0027 "'" */
    0x80,

    /* U+0028 "(" */
    0x78,

    /* U+0029 ")" */
    0x78,

    /* U+002A "*" */
    0x5f, 0x80,

    /* U+002B "+" */
    0x5d, 0x0,

    /* U+002C "," */
    0xc0,

    /* U+002D "-" */
    0x80,

    /* U+002E "." */
    0x80,

    /* U+002F "/" */
    0x29, 0x29, 0x0,

    /* U+0030 "0" */
    0xbe,

    /* U+0031 "1" */
    0xab,

    /* U+0032 "2" */
    0xe9, 0x70,

    /* U+0033 "3" */
    0xe9, 0x70,

    /* U+0034 "4" */
    0x77, 0x90,

    /* U+0035 "5" */
    0xfc, 0xf0,

    /* U+0036 "6" */
    0x5a, 0xa0,

    /* U+0037 "7" */
    0xe5, 0x20,

    /* U+0038 "8" */
    0xee,

    /* U+0039 "9" */
    0xec, 0xb0,

    /* U+003A ":" */
    0x90,

    /* U+003B ";" */
    0x98,

    /* U+003C "<" */
    0xeb,

    /* U+003D "=" */
    0xf0,

    /* U+003E ">" */
    0xba,

    /* U+003F "?" */
    0xe9, 0x20,

    /* U+0040 "@" */
    0x57, 0xd6,

    /* U+0041 "A" */
    0x55, 0xd0,

    /* U+0042 "B" */
    0xfe, 0xf0,

    /* U+0043 "C" */
    0x72, 0x30,

    /* U+0044 "D" */
    0xf6, 0xe0,

    /* U+0045 "E" */
    0xfb,

    /* U+0046 "F" */
    0xfa,

    /* U+0047 "G" */
    0x76, 0xb0,

    /* U+0048 "H" */
    0xbe, 0xd0,

    /* U+0049 "I" */
    0xf0,

    /* U+004A "J" */
    0x69, 0x60,

    /* U+004B "K" */
    0xbb, 0x50,

    /* U+004C "L" */
    0xab,

    /* U+004D "M" */
    0xbf, 0xf0,

    /* U+004E "N" */
    0xbe, 0xd0,

    /* U+004F "O" */
    0x76, 0xa0,

    /* U+0050 "P" */
    0xfe, 0x40,

    /* U+0051 "Q" */
    0x76, 0xa2,

    /* U+0052 "R" */
    0xfb, 0x50,

    /* U+0053 "S" */
    0xec, 0xf0,

    /* U+0054 "T" */
    0xe9, 0x20,

    /* U+0055 "U" */
    0xb6, 0xb0,

    /* U+0056 "V" */
    0xb7, 0x20,

    /* U+0057 "W" */
    0xfd, 0xd0,

    /* U+0058 "X" */
    0xab, 0x50,

    /* U+0059 "Y" */
    0xb5, 0x20,

    /* U+005A "Z" */
    0xed, 0x70,

    /* U+005B "[" */
    0xfc,

    /* U+005C "\\" */
    0x91, 0x24, 0x40,

    /* U+005D "]" */
    0xfc,

    /* U+005E "^" */
    0x5a, 0x80,

    /* U+005F "_" */
    0xe0,

    /* U+0060 "`" */
    0xc0,

    /* U+0061 "a" */
    0x4f, 0x80,

    /* U+0062 "b" */
    0x9e, 0xf0,

    /* U+0063 "c" */
    0x71, 0x80,

    /* U+0064 "d" */
    0x2e, 0xb0,

    /* U+0065 "e" */
    0x7d, 0x80,

    /* U+0066 "f" */
    0xfa,

    /* U+0067 "g" */
    0x75, 0xa0,

    /* U+0068 "h" */
    0x9e, 0xd0,

    /* U+0069 "i" */
    0xab,

    /* U+006A "j" */
    0x78,

    /* U+006B "k" */
    0x97, 0x50,

    /* U+006C "l" */
    0xab,

    /* U+006D "m" */
    0xff, 0x80,

    /* U+006E "n" */
    0xf6, 0x80,

    /* U+006F "o" */
    0x55, 0x0,

    /* U+0070 "p" */
    0xf7, 0x40,

    /* U+0071 "q" */
    0x75, 0x90,

    /* U+0072 "r" */
    0xf3, 0x0,

    /* U+0073 "s" */
    0xe9, 0x80,

    /* U+0074 "t" */
    0x5d, 0x30,

    /* U+0075 "u" */
    0xb5, 0x80,

    /* U+0076 "v" */
    0xb9, 0x0,

    /* U+0077 "w" */
    0xee, 0x80,

    /* U+0078 "x" */
    0xaa, 0x80,

    /* U+0079 "y" */
    0xb9, 0x20,

    /* U+007A "z" */
    0xeb, 0x80,

    /* U+007B "{" */
    0x6a, 0x90,

    /* U+007C "|" */
    0xfc,

    /* U+007D "}" */
    0xa6, 0xa0,

    /* U+007E "~" */
    0x7c,

    /* U+00A0 " " */
    0x0,

    /* U+00A1 "¡" */
    0xf0,

    /* U+00A2 "¢" */
    0x4e, 0xd6, 0x80,

    /* U+00A3 "£" */
    0x7a, 0x70,

    /* U+00A4 "¤" */
    0xf7, 0x80,

    /* U+00A5 "¥" */
    0xb9, 0x70,

    /* U+00A6 "¦" */
    0xd8,

    /* U+00A7 "§" */
    0xee, 0xb4,

    /* U+00A8 "¨" */
    0x40,

    /* U+00A9 "©" */
    0x5f, 0xde, 0x80,

    /* U+00AA "ª" */
    0x9b, 0xc0,

    /* U+00AB "«" */
    0xba, 0x80,

    /* U+00AC "¬" */
    0xe4,

    /* U+00AD "­" */
    0x80,

    /* U+00AE "®" */
    0x5f, 0xf2, 0x80,

    /* U+00AF "¯" */
    0xc0,

    /* U+00B0 "°" */
    0xb8,

    /* U+00B1 "±" */
    0x5d, 0x70,

    /* U+00B2 "²" */
    0xe0,

    /* U+00B3 "³" */
    0xe0,

    /* U+00B4 "´" */
    0xc0,

    /* U+00B5 "µ" */
    0xb7, 0xc0,

    /* U+00B6 "¶" */
    0x6f, 0xb6, 0xc0,

    /* U+00B7 "·" */
    0x80,

    /* U+00B8 "¸" */
    0xc0,

    /* U+00B9 "¹" */
    0xe0,

    /* U+00BA "º" */
    0xba, 0xc0,

    /* U+00BB "»" */
    0xb6, 0x80,

    /* U+00BC "¼" */
    0x99, 0x92,

    /* U+00BD "½" */
    0x99, 0xa2,

    /* U+00BE "¾" */
    0xdb, 0x92,

    /* U+00BF "¿" */
    0x4a, 0x54,

    /* U+00C0 "À" */
    0x41, 0x57, 0x40,

    /* U+00C1 "Á" */
    0x41, 0x57, 0x40,

    /* U+00C2 "Â" */
    0x61, 0x57, 0x40,

    /* U+00C3 "Ã" */
    0xe1, 0x57, 0x40,

    /* U+00C4 "Ä" */
    0x21, 0x57, 0x40,

    /* U+00C5 "Å" */
    0x4c, 0x2a, 0xe8,

    /* U+00C6 "Æ" */
    0x77, 0x50,

    /* U+00C7 "Ç" */
    0x72, 0xb4,

    /* U+00C8 "È" */
    0x8f, 0xb0,

    /* U+00C9 "É" */
    0x8f, 0xb0,

    /* U+00CA "Ê" */
    0xcf, 0xb0,

    /* U+00CB "Ë" */
    0x4f, 0xb0,

    /* U+00CC "Ì" */
    0xbc,

    /* U+00CD "Í" */
    0xbc,

    /* U+00CE "Î" */
    0xca, 0xa0,

    /* U+00CF "Ï" */
    0x4a, 0xa0,

    /* U+00D0 "Ð" */
    0xfe, 0xe0,

    /* U+00D1 "Ñ" */
    0xe2, 0xfb, 0x40,

    /* U+00D2 "Ò" */
    0x41, 0xda, 0x80,

    /* U+00D3 "Ó" */
    0x41, 0xda, 0x80,

    /* U+00D4 "Ô" */
    0x61, 0xda, 0x80,

    /* U+00D5 "Õ" */
    0xe1, 0xda, 0x80,

    /* U+00D6 "Ö" */
    0x21, 0xda, 0x80,

    /* U+00D7 "×" */
    0xe9,

    /* U+00D8 "Ø" */
    0x2e, 0xf5, 0x0,

    /* U+00D9 "Ù" */
    0x42, 0xda, 0xc0,

    /* U+00DA "Ú" */
    0x42, 0xda, 0xc0,

    /* U+00DB "Û" */
    0x62, 0xda, 0xc0,

    /* U+00DC "Ü" */
    0x22, 0xda, 0xc0,

    /* U+00DD "Ý" */
    0x42, 0xd4, 0x80,

    /* U+00DE "Þ" */
    0xd6, 0xe0,

    /* U+00DF "ß" */
    0x76, 0xd0,

    /* U+00E0 "à" */
    0x49, 0x3e,

    /* U+00E1 "á" */
    0x9, 0x3e,

    /* U+00E2 "â" */
    0x45, 0x3e,

    /* U+00E3 "ã" */
    0x79, 0x3e,

    /* U+00E4 "ä" */
    0x29, 0xf0,

    /* U+00E5 "å" */
    0x55, 0x27, 0xc0,

    /* U+00E6 "æ" */
    0x6f, 0x80,

    /* U+00E7 "ç" */
    0x75, 0xa0,

    /* U+00E8 "è" */
    0x49, 0xf6,

    /* U+00E9 "é" */
    0x9, 0xf6,

    /* U+00EA "ê" */
    0x4d, 0xf6,

    /* U+00EB "ë" */
    0x2f, 0xb0,

    /* U+00EC "ì" */
    0xaa, 0xc0,

    /* U+00ED "í" */
    0x2a, 0xc0,

    /* U+00EE "î" */
    0x9a, 0xc0,

    /* U+00EF "ï" */
    0x6b,

    /* U+00F0 "ð" */
    0x29, 0xba, 0xc0,

    /* U+00F1 "ñ" */
    0x7b, 0xda,

    /* U+00F2 "ò" */
    0x49, 0x54,

    /* U+00F3 "ó" */
    0x9, 0x54,

    /* U+00F4 "ô" */
    0x45, 0x54,

    /* U+00F5 "õ" */
    0x79, 0x54,

    /* U+00F6 "ö" */
    0x2a, 0xa0,

    /* U+00F7 "÷" */
    0xb2,

    /* U+00F8 "ø" */
    0x2b, 0xa8,

    /* U+00F9 "ù" */
    0x4a, 0xd6,

    /* U+00FA "ú" */
    0xa, 0xd6,

    /* U+00FB "û" */
    0x46, 0xd6,

    /* U+00FC "ü" */
    0x36, 0xb0,

    /* U+00FD "ý" */
    0xa, 0xe4, 0x80,

    /* U+00FE "þ" */
    0x9e, 0xe8,

    /* U+00FF "ÿ" */
    0x37, 0x24
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 51, .box_w = 1, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2, .adv_w = 51, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 3, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 5, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 8, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 10, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 12, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 13, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 14, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 15, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 17, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 19, .adv_w = 51, .box_w = 1, .box_h = 2, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 20, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 21, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 25, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 26, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 27, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 29, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 31, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 33, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 35, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 37, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 39, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 40, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 42, .adv_w = 51, .box_w = 1, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 43, .adv_w = 51, .box_w = 1, .box_h = 5, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 44, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 45, .adv_w = 51, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 46, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 47, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 49, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 51, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 53, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 55, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 57, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 59, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 60, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 61, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 65, .adv_w = 51, .box_w = 1, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 66, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 68, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 70, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 71, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 73, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 75, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 77, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 79, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 81, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 83, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 85, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 87, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 89, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 91, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 93, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 95, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 97, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 99, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 100, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 103, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 104, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 106, .adv_w = 51, .box_w = 3, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 107, .adv_w = 51, .box_w = 1, .box_h = 2, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 108, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 110, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 112, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 114, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 116, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 118, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 119, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 121, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 123, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 124, .adv_w = 51, .box_w = 1, .box_h = 5, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 125, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 127, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 128, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 130, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 132, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 134, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 136, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 138, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 140, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 142, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 144, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 146, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 148, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 150, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 152, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 154, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 158, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 159, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 161, .adv_w = 51, .box_w = 3, .box_h = 2, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 162, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 163, .adv_w = 51, .box_w = 1, .box_h = 4, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 164, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 167, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 169, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 171, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 173, .adv_w = 51, .box_w = 1, .box_h = 5, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 174, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 176, .adv_w = 51, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 177, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 180, .adv_w = 51, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 182, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 184, .adv_w = 51, .box_w = 3, .box_h = 2, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 185, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 186, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 189, .adv_w = 51, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 190, .adv_w = 51, .box_w = 2, .box_h = 3, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 191, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 193, .adv_w = 51, .box_w = 1, .box_h = 3, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 194, .adv_w = 51, .box_w = 1, .box_h = 3, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 195, .adv_w = 51, .box_w = 1, .box_h = 2, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 196, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 198, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 201, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 202, .adv_w = 51, .box_w = 1, .box_h = 2, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 203, .adv_w = 51, .box_w = 1, .box_h = 3, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 204, .adv_w = 51, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 206, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 208, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 210, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 212, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 214, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 216, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 219, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 222, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 225, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 228, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 231, .adv_w = 51, .box_w = 3, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 234, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 236, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 238, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 240, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 242, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 244, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 247, .adv_w = 51, .box_w = 1, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 248, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 250, .adv_w = 51, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 252, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 254, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 257, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 260, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 263, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 266, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 269, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 272, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 273, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 276, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 279, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 282, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 285, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 288, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 291, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 293, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 295, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 297, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 299, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 301, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 303, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 305, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 308, .adv_w = 51, .box_w = 3, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 310, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 312, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 314, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 316, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 318, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 320, .adv_w = 51, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 322, .adv_w = 51, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 324, .adv_w = 51, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 326, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 327, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 330, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 332, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 334, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 336, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 338, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 340, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 342, .adv_w = 51, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 343, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 345, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 347, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 349, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 351, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 353, .adv_w = 51, .box_w = 3, .box_h = 6, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 356, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 358, .adv_w = 51, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -1}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 160, .range_length = 96, .glyph_id_start = 96,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 2,
    .bpp = 1,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif

};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t lv_font_vt323_8 = {
#else
lv_font_t lv_font_vt323_8 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 8,          /*The maximum line height required by the font*/
    .base_line = 1,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 0,
#endif
    //.static_bitmap = 0,
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if LV_FONT_VT323_8*/
