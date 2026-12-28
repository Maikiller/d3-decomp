struct R { unsigned s; unsigned char m, b, c, d; };
extern R sub_140c15ec0(void);
unsigned sub_140c1bfa0(void) { R t = sub_140c15ec0(); return t.m * 60 + t.s; }
