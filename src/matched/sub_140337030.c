struct Base { void *data; Base(); ~Base(); };
struct Entry : Base { Entry(); int length; const char *name; };
extern "C" int sub_140175420(const char *);
extern "C" const char g_140341290[];

Entry::Entry()
{
    length = sub_140175420(g_140341290);
    name = g_140341290;
}
