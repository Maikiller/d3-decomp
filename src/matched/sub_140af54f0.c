typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
char sub_140af54f0(char *p){ int s; if (*(int *)(p + 0x30) != 3) return 0; s = *(int *)(p + 0x2c); if (s == 9 || s == 10 || s == 11 || s == 12) return 0; if (!*(char **)(p + 0x70)) return 0; if (!(*(char **)(p + 0x70))[0x3c]) return 0; return 1; }
