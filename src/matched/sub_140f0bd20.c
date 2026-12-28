/* flags: /O2 /GS- */
extern void *g_obj; extern void init_obj(void);
void *sub_140f0bd20(void){ if(!g_obj) init_obj(); return g_obj; }
