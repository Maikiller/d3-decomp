/* flags: /O2 /GS- */
extern void *g_obj; extern void init_obj(void);
void *sub_140a4fe20(void){ if(!g_obj) init_obj(); return g_obj; }
