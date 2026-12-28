struct N { N* next; int key; };
unsigned int sub_140175420(unsigned int k);
struct Map {
    unsigned __int64 size; N** tab;
    __forceinline __int64 find(const int& k) {
        if (tab) {
            int key = k;
            for (N* n = tab[sub_140175420(key) & (size - 1)]; n; n = n->next)
                if (key == n->key) return 1;
        }
        return 0;
    }
};
extern "C" bool sub_1405731d0(char* o, int* k)
{
    return ((Map*)(o + 0xc78))->find(*k) != 0;
}
