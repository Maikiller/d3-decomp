typedef struct { float x, y, z; } V;
V *sub_1407e8530(void *self, V *out, const V *d, const V *n)
{
    float ax = -d->x, ay = -d->y, az = -d->z;
    float nx = n->x, ny = n->y, nz = n->z;
    float k = ny * ay + nx * ax + nz * az;
    float x = nx * k - ax, y = ny * k - ay, z = nz * k - az;
    out->x = x + x + ax;
    out->y = y + y + ay;
    out->z = z + z + az;
    return out;
}
