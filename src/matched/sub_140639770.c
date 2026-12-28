struct V { int x,y,z; };
struct K { int x,y,z,w; };
void sub_1401fe9f0(K*);
void sub_140642a90(void*, K*, void*);
void sub_140639770(char* o, V* v, int w, void* d){ K k; sub_1401fe9f0(&k); k.x=v->x; k.y=v->y; k.z=v->z; k.w=w; sub_140642a90(o+0x128,&k,d); }
