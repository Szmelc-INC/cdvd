// Windows pieces of cdvd: a monotonic clock, UTF-8 decoding that does not
// depend on the console code page, and wcwidth, which the Windows C runtime
// lacks. Kept apart so that <windows.h> never meets <curses.h>.
#ifdef _WIN32
#include <windows.h>
#include <stdlib.h>
#include <wchar.h>

double cdvd_now(void) {
    static LARGE_INTEGER freq;
    LARGE_INTEGER t;
    if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart / (double)freq.QuadPart;
}

wchar_t *cdvd_utf8_to_wide(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    if (n <= 0) return NULL;
    wchar_t *w = calloc((size_t)n, sizeof(wchar_t));
    if (w && MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n) <= 0) { free(w); return NULL; }
    return w;
}

// Columns a character takes in a terminal: 0 for combining and zero-width
// marks, 2 for East Asian wide and fullwidth forms, -1 for controls.
int cdvd_wcwidth(wchar_t c) {
    if (c == 0) return 0;
    if (c < 32 || (c >= 0x7f && c < 0xa0)) return -1;
    if ((c >= 0x0300 && c <= 0x036f) || (c >= 0x1ab0 && c <= 0x1aff) || (c >= 0x1dc0 && c <= 0x1dff) ||
        (c >= 0x200b && c <= 0x200f) || (c >= 0x20d0 && c <= 0x20ff) || c == 0x2060 ||
        (c >= 0xfe00 && c <= 0xfe0f) || (c >= 0xfe20 && c <= 0xfe2f) || c == 0xfeff)
        return 0;
    if ((c >= 0xd800 && c <= 0xdfff)) return 1; // half of a pair: wchar_t is 16 bits here
    if ((c >= 0x1100 && c <= 0x115f) || (c >= 0x2e80 && c <= 0x303e) || (c >= 0x3041 && c <= 0x33ff) ||
        (c >= 0x3400 && c <= 0x4dbf) || (c >= 0x4e00 && c <= 0x9fff) || (c >= 0xa000 && c <= 0xa4cf) ||
        (c >= 0xac00 && c <= 0xd7a3) || (c >= 0xf900 && c <= 0xfaff) || (c >= 0xfe30 && c <= 0xfe4f) ||
        (c >= 0xff00 && c <= 0xff60) || (c >= 0xffe0 && c <= 0xffe6))
        return 2;
    return 1;
}

int cdvd_wcswidth(const wchar_t *s, size_t n) {
    int w = 0;
    for (size_t i = 0; i < n && s[i]; i++) {
        int c = cdvd_wcwidth(s[i]);
        if (c < 0) return -1;
        w += c;
    }
    return w;
}
#endif
