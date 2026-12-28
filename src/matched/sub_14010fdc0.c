extern const char sub_140fc6ead;

const char *f(const char *name, int offset)
{
    const char *result = 0;
    if (!name)
        return &sub_140fc6ead;
    for (; *name; ++name) {
        switch (*name) {
        case '.': result = name + offset; break;
        case '/':
        case 92: result = 0; break;
        }
    }
    return result ? result : name;
}
