#include <string.h>
struct Ctx;
struct Vt { void* p[15]; long (*fn)(Ctx*, void*, int, int, void*); };
struct Ctx { Vt* v; };
void g(void*, void*);
void rel(void*, int);
void f(char* self, char* a){
  char* o = *(char**)(a+0x228);
  if (*(void**)(o+0x120)) {
    *(int*)(o+0x118) = *(int*)(o+0x12c);
    Ctx* c = *(Ctx**)(self+0x98);
    long hr = c->v->fn(c, *(void**)(o+0x120), *(int*)(o+0x128), 0, o+0x690);
    if (hr >= 0) {
      g(o+0x120, *(void**)(a+0x210));
      memcpy(*(void**)(o+0x110), o+0x130, 0x560);
    }
    rel(*(void**)(o+0x120), 0);
    *(void**)(o+0x120) = 0;
  }
}
