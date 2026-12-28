struct Base { void *data; Base(); ~Base(); };
struct Entry : Base { Entry(); int length; const char *name; };
extern "C" int sub_140175420(const char *);
extern "C" const char g_14021e370[];

Entry::Entry()
{
    length = sub_140175420(g_14021e370);
    name = g_14021e370;
}
