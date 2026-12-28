/* flags: /O2 /GS- */
extern int a(int); extern void *g_p; extern void *b(void*, int, int);
void *sub_140745e60(void){ int x=a(0x3fb); return b(g_p, x, 0); }
