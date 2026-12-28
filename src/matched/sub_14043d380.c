/* 0x14043d380 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*Fn)(void *, int, int);
typedef struct { void *a; Fn *vt; } S;
void sub_14043d380(S *s) { (*s->vt)((char *)s + 0x10, 0, 0); }
