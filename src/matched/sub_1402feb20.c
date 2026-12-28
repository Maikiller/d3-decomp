struct Base { void *data; Base(); ~Base(); };
struct Entry : Base { Entry(); int length; const char *name; };
extern "C" int sub_140175420(const char *);
extern "C" const char g_140303aa0[];

Entry::Entry()
{
    length = sub_140175420(g_140303aa0);
    name = g_140303aa0;
}
