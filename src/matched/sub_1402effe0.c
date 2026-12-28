struct Base { void *data; Base(); ~Base(); };
struct Entry : Base { Entry(); int length; const char *name; };
extern "C" int sub_140175420(const char *);
extern "C" const char g_1402f32e0[];

Entry::Entry()
{
    length = sub_140175420(g_1402f32e0);
    name = g_1402f32e0;
}
