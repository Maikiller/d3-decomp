/* flags: /O2 /GS- */
extern void *g_p; extern void h(void*, int);
void sub_140831230(void){ h(g_p,0); g_p=0; }
