#pragma code_seg(".x")
typedef unsigned __int64 u64;
#pragma code_seg()
u64 f(const unsigned char *p) { u64 n = 0; unsigned char c = *p; if (!(c & 0x80)) { if (!c) return n; n = 1; } else if ((c & 0xe0) == 0xc0) n = 2; else if ((c & 0xf0) == 0xe0) n = 3; else if ((c & 0xf8) == 0xf0) n = 4; return n; }
