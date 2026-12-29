struct Block { unsigned __int64 lo, hi; };
char *sub_14010e1b0(char *, unsigned __int64 *);
void sub_140a5f6f0(struct Block, char *);
inline char *Get(char *p) { unsigned __int64 v; return sub_14010e1b0(p, &v); }
void sub_140a74420(char *p) { sub_140a5f6f0(*(struct Block *)(p + 0x38), Get(p + 0x48)); }
