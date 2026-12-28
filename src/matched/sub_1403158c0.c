extern char g_140fe6110[];
#pragma code_seg(".aux")
struct String { char data[0x18]; ~String(); };
struct Pair {
    void *vt;
    char pad[0x10];
    String first;
    char gap[8];
    String second;
    __forceinline ~Pair() { vt = g_140fe6110; }
};
#pragma code_seg()
struct Object { void *head; Pair pair; ~Object(); };
Object::~Object() {}
