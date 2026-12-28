typedef unsigned short u16;
char *sub_1408e2ad0(char *t, u16 *i, char **e){
 if (*i == 0xffff) { *i = 0; *e = *(char**)(t+0x120); } else { *e += 0x28; ++*i; }
 if (*(u16*)(t+0x108) != 0xffff && *i <= *(u16*)(t+0x108)) {
  do { if (*(int*)*e != -1) return *e; *e += 0x28; ++*i; } while (*i <= *(u16*)(t+0x108)); }
 return 0; }
