/*
 * utils.h
 *
 *  Created on: Aug 21, 2026
 *      Author: andre
 */

#ifndef UTILS_H_
#define UTILS_H_

#include <raylib.h>
#include <stddef.h>

void* ugh_malloc(const size_t size);
void* ugh_calloc(const size_t num, const size_t size);
void* ugh_realloc(void* oldPtr, const size_t size);

/*static const char keycode_to_ascii[KEY_KB_MENU + 1] = {
    [KEY_NULL]       = '\0',

    [KEY_APOSTROPHE] = '\'',
    [KEY_COMMA]      = ',',
    [KEY_MINUS]      = '-',
    [KEY_PERIOD]     = '.',
    [KEY_SLASH]      = '/',
    [KEY_ZERO]       = '0',
    [KEY_ONE]        = '1',
    [KEY_TWO]        = '2',
    [KEY_THREE]      = '3',
    [KEY_FOUR]       = '4',
    [KEY_FIVE]       = '5',
    [KEY_SIX]        = '6',
    [KEY_SEVEN]      = '7',
    [KEY_EIGHT]      = '8',
    [KEY_NINE]       = '9',
    [KEY_SEMICOLON]  = ';',
    [KEY_EQUAL]      = '=',

    [KEY_A]          = 'a',
    [KEY_B]          = 'b',
    [KEY_C]          = 'c',
    [KEY_D]          = 'd',
    [KEY_E]          = 'e',
    [KEY_F]          = 'f',
    [KEY_G]          = 'g',
    [KEY_H]          = 'h',
    [KEY_I]          = 'i',
    [KEY_J]          = 'j',
    [KEY_K]          = 'k',
    [KEY_L]          = 'l',
    [KEY_M]          = 'm',
    [KEY_N]          = 'n',
    [KEY_O]          = 'o',
    [KEY_P]          = 'p',
    [KEY_Q]          = 'q',
    [KEY_R]          = 'r',
    [KEY_S]          = 's',
    [KEY_T]          = 't',
    [KEY_U]          = 'u',
    [KEY_V]          = 'v',
    [KEY_W]          = 'w',
    [KEY_X]          = 'x',
    [KEY_Y]          = 'y',
    [KEY_Z]          = 'z',

    [KEY_LEFT_BRACKET]  = '[',
    [KEY_BACKSLASH]     = '\\',
    [KEY_RIGHT_BRACKET] = ']',
    [KEY_GRAVE]         = '`',

    [KEY_SPACE]       = ' ',
    [KEY_TAB]         = '\t',
    [KEY_ENTER]       = '\n',
    [KEY_BACKSPACE]   = '\b',
};*/

#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

#endif /* UTILS_H_ */
