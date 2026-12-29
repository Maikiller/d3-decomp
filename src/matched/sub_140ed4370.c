extern void sub_140ed44b0(void *);
extern void sub_140ed4090(void *);
extern void sub_140ed43e0(void *);
struct Base { char data[0x20]; ~Base() { sub_140ed43e0(this); } };
struct Part { char data[0x20]; ~Part() { sub_140ed4090(this); } };
struct Last { ~Last() { sub_140ed44b0(this); } };
struct Object : Base { Part a, b; Last c; };
void sub_140ed4370(Object *p) { p->~Object(); }
