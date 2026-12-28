#include <new>
extern "C" char g_1414124c8;
void sub_140b7b7e0(void *, void *);
struct Base { ~Base(); };
struct Task : Base {
    Task() { sub_140b7b7e0(this, &g_1414124c8); }
};
extern "C" Task *sub_140b807a0(Task *p)
{
    return new (p) Task();
}
