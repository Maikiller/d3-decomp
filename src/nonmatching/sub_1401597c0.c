struct Obj { char pad[0x158]; char name[1]; };
Obj* obj_get(const char*, bool);
void* mgr();
struct Node { char pad[0x14]; int next; };
Node* mgr_find(void*, const char*, int);
bool test_flag(int, unsigned, int*);
void set_lvl(int);
char* fmt(char*, const char*, ...);
void msg(int, const char*, int);
bool obj_check(Obj*);
bool obj_release(Obj*);
extern const char kFmt[];
bool f(const char* name)
{
    Obj* o = obj_get(name, true);
    if (!o) return false;
    int* p = (int*)((char*)mgr_find(mgr(), name, 0) + 0x14);
    int i = *p;
    while (i >= 0) {
        if (test_flag(i, 0x80000000, p)) {
            unsigned char r = obj_check(o);
            return obj_release(o) & r;
        }
        i = *p;
    }
    char buf[0x400];
    set_lvl(6);
    msg(6, fmt(buf, kFmt, o->name), 4);
    return obj_release(o);
}
