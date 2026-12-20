/*
 * cvs_fonts.h  Text in the game's own lettering, one for each style found in its screens' textures. A style's
 * letters are cut into a texture of their own from the screens' files: call host_style_load as a screen opens (it
 * reads the disc the first time), then draw.
 */
#ifndef CVS_FONTS_H
#define CVS_FONTS_H

enum {
    CVS_FONT_SERIF,     /* the option screen's headings */
    CVS_FONT_OPTION,    /* the option screens' labels */
    CVS_FONT_TITLE,     /* the slanted titles: PLAYER SELECT, the stages' names */
    CVS_FONT_NAME,      /* the character name plates: black, slanted */
    CVS_FONT_MESSAGE,   /* the fight's messages */
    CVS_FONT_NET,       /* the network screen's set, both cases */
    CVS_FONT_HUD,       /* the fight's large digits */
    CVS_FONT_HUDSMALL,  /* and its small ones */
    CVS_FONT_HOLLOW,    /* outlined digits */
    CVS_FONT_GOLD,      /* "Groove Point Ranking" */
    CVS_FONT_PLAIN,     /* TITLE's, NAME's and HUD's letters and digits alone, white for the caller's colour */
    CVS_FONT_COUNT
};

/* the slanted styles' Roman I, II and III, each one character: the I's apart, joined by bars a little wider than them */
#define CVS_ROMAN_1 "\001"
#define CVS_ROMAN_2 "\002"
#define CVS_ROMAN_3 "\003"

void host_style_load(int style);    /* home_menu.c: host_style_build with the game's reader of a screen's texture */
void host_style_build(int style, void (*read)(int scene, int texture, int slot));
/* str's capitals height pixels high, their tops at y, from x. argb tints (0xffffffff: as on the disc). A style
   without a letter takes the other case's, else leaves a space. z: the smaller the nearer. Returns the width. */
/* a card turning over: what is drawn is narrowed to k of its width about x = at. k is 1 but while one is drawn */
extern float host_turn_at, host_turn_k;
float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb);
float host_style_width(int style, const char* str, float height);
/* the fight's number n + 1 of an EX groove's name, its middle at cx and its top at y, a texel of it wide by high (PLAIN
   loaded) */
void host_ex_number(int n, float cx, float y, float z, float wide, float high);
/* the fight's assist types, dot for dot: type 0 to 2 for I to III, big 0 the teammates' bars' (9 high) and 1 the groove
   name's (13), its left and top at x and y within its black edge of two. Type 3, at the small size, is the word OK */
void host_assist_mark(int big, int type, int x, int y, float z, unsigned argb);
int host_assist_mark_width(int big, int type);
/* the command list's fist, its own outline off and a black edge of two round it: FIST_SIZE across and down within that
   edge. Load it as the fight's screens are read; argb tints it */
#define FIST_SIZE 19
void host_fist_load(void);          /* home_menu.c: host_fist_build with the game's reader of a screen's texture */
void host_fist_build(void (*read)(int scene, int texture, int slot));
void host_fist(int x, int y, float z, unsigned argb);

#endif
