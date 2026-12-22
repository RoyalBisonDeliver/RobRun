extern int esp_on;
extern int aim_on;
extern int spider_on;
extern float aim_fov;

void esp_frame(void* swap, world* w);
void aim_tick(world* w);
void spider_tick(world* w);
void loot_tick(world* w);
void craft_tick(world* w);

u64 best_target(world* w, float* out_fov);
vec2 project(vec3 world_pos, float* matrix);
int on_screen(vec2 p);
