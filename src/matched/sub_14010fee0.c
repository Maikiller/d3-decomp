typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
static __inline bool sep(char c) { return c == '/' || c == '\\'; }
extern "C" const char *sub_14010fee0(const char *s, u64 n)
{
 const char *r, *end;
 char c;
 if (!s) return 0;
 r = 0;
 end = s + n;
 while (s != end && (c = *s) != 0) {
  const char *p = s;
  if (sep(c) == true) r = p;
  s++;
 }
 return r;
}
