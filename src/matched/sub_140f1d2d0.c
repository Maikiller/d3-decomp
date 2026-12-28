/* flags: /O2 /GS- */
extern void *g_obj; extern void init_obj(void);
void *sub_140f1d2d0(void){ if(!g_obj) init_obj(); return g_obj; }
