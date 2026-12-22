typedef unsigned int uint;
typedef unsigned long long u64;
typedef struct vec3 { float x; float y; float z; } vec3;

handle drv_open(char* name);
void drv_close(handle d);
int rd(handle d, u64 addr, void* buf, uint size);
int wr(handle d, u64 addr, void* buf, uint size);
u64 drv_base(handle d, char* module);

int world_init(world* w)
{
    w->drv = drv_open("RustClient.exe");
    if (!w->drv) return 0;
    w->base = drv_base(w->drv, "GameAssembly.dll");
    if (!w->base) return 0;
    w->loaded = 1;
    return 1;
}

int world_update(world* w)
{
    u64 local = 0;
    uint n = 0;

    if (!w->loaded) return 0;
    rd(w->drv, w->base + 0x2C7F1E0, &local, 8);
    rd(w->drv, w->base + 0x2D8C450, &n, 4);
    if (n > 200) return 0;

    w->local = local;
    w->ents = n;
    return 1;
}

int ent_read(world* w, uint index, ent* e)
{
    u64 list = 0;
    u64 addr = 0;

    rd(w->drv, w->base + 0x2D8C450 + 8 + index * 8, &list, 8);
    if (!list) return 0;

    rd(w->drv, list + 0x30, &addr, 8);
    if (!addr) return 0;

    e->addr = addr;
    rd(w->drv, addr + 0x2C, &e->hp, 4);
    rd(w->drv, addr + 0x1F0, &e->pos, 12);
    return 1;
}

float dist3(vec3 a, vec3 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
