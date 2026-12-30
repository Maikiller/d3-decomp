int sub_1406e7e50(const void *);
bool sub_1406e81b0(const void *, const void *);
void sub_140174030(void *, void *);
extern "C" void sub_140171830(int, const char *, int, int);
__declspec(noreturn) void sub_140176250(int);
extern char g_140fc6ead[];
struct Node { Node *next; char key[8]; };
struct Map {
    int mask; int count; void *pool; Node **table;
    __forceinline Node *find(const void *key) {
        unsigned m = mask;
        unsigned i = sub_1406e7e50(key) & m;
        for (Node *n = table[i]; n; n = n->next)
            if (sub_1406e81b0(n->key, key)) return n;
        return 0;
    }
    __forceinline void unlink(const void *key, Node *node) {
        Node *next = node->next;
        __int64 m = mask;
        __int64 i = sub_1406e7e50(key) & m;
        Node *prev = 0;
        for (Node *n = table[i]; n; prev = n, n = n->next) {
            if (sub_1406e81b0(n->key, key)) {
                if (!prev) table[i] = next;
                else prev->next = next;
                return;
            }
        }
        sub_140171830(0, g_140fc6ead, 0x31d, 1);
        sub_140176250(1);
    }
};
extern "C" void sub_1405332e0(Map *map, const void *key) {
    Node *node = map->find(key);
    map->unlink(key, node);
    sub_140174030(map->pool, node);
    --map->count;
}
