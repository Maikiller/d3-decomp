extern unsigned g_141707b10;
extern __declspec(dllimport) void ***sub_140fc18f0(unsigned);
extern void *sub_14077a320(void *, unsigned);

struct Tab { void *sub_14077a320(unsigned short); };
struct A { char pad[0x90]; Tab *table; };
struct R { char pad[0x180]; A *a; };
struct T { R *root; };
void *sub_14077d270(unsigned id)
{
    T **t = (T **)sub_140fc18f0(g_141707b10);
    return (*t)->root->a->table->sub_14077a320((unsigned short)id);
}
