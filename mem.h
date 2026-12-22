typedef unsigned int uint;
typedef unsigned long long u64;
typedef void* handle;

typedef struct vec3 { float x; float y; float z; } vec3;
typedef struct vec2 { float x; float y; } vec2;

typedef struct ent
{
    u64 addr;
    uint id;
    uint hp;
    uint flags;
    vec3 pos;
    int kind;
} ent;

typedef struct world
{
    handle drv;
    u64 base;
    u64 local;
    uint ents;
    int loaded;
} world;
