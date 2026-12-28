typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140a06990(const u8 *p, const u8 **end){ u8 t = *(++p);
 for (++p; *p != 0; p++) {
  if (*p == '\\' && (p[1] == ']' || p[1] == '\\')) p++;
  else if ((*p == '[' && p[1] == t) || *p == ']') return 0;
  else if (*p == t && p[1] == ']') { *end = p; return 1; } }
 return 0; }
