struct N { N* next; char key[1]; };
unsigned int sub_140525c90(void* k);
char sub_140525e20(void* a, void* b);
struct Map {
    unsigned __int64 size; N** tab;
    __forceinline __int64 has(void* k) {
        if (tab) {
            unsigned int h = sub_140525c90(k);
            for (N* n = tab[h & (size - 1)]; n; n = n->next)
                if (sub_140525e20(k, n->key)) return 1;
        }
        return 0;
    }
};
extern "C" int sub_1405ecfb0(char* o, void* k)
{
    return ((Map*)(o + 0x338))->has(k) != 0;
}
