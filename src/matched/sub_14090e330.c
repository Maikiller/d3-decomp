struct Map { __declspec(noalias) void **sub_14090de70(const int &); };
extern Map *g_141808028;
int sub_140134650(void *);
int sub_14090e330(int id) {
    if (!id) return 1;
    return sub_140134650(*g_141808028->sub_14090de70(id));
}
