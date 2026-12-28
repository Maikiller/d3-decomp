extern "C" void sub_140175be0(void *);
#pragma code_seg(".aux")
struct String {
    char *ptr;
    char pad[8];
    __int64 capacity;
    char local[0x10];
    __forceinline ~String()
    {
        if (capacity >= 0)
            sub_140175be0(ptr);
    }
};
struct Object { String a, b, c; ~Object(); };
#pragma code_seg()
Object::~Object() {}
