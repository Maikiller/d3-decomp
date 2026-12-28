struct N { N* next; unsigned __int64 key; };
struct Map {
    void* a; unsigned __int64 size; N** tab;
    __forceinline N* find(unsigned __int64 k) {
        if (!tab) return 0;
        unsigned __int64 h = k;
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL;
        h ^= h >> 33;
        N** pp = &tab[h & (size - 1)];
        for (N* n = *pp; n; n = n->next) {
            if (k == n->key) break;
            pp = (N**)n;
        }
        return *pp;
    }
};
extern "C" bool sub_1405dcaa0(Map* m, unsigned __int64 k)
{
    return m->find(k) != 0;
}
