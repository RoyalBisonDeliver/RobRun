static world w;
static int running = 0;

int aether_start(void)
{
    if (running) return 1;
    if (!world_init(&w)) return 0;
    if (!overlay_create()) return 0;
    running = 1;
    return 1;
}

void aether_frame(void)
{
    if (!running) return;
    if (!world_update(&w)) return;

    esp_frame(0, &w);
    aim_tick(&w);
    spider_tick(&w);
    craft_tick(&w);
    loot_tick(&w);
    if (menu_open()) menu_frame();
}

void aether_stop(void)
{
    if (!running) return;
    overlay_destroy();
    drv_close(w.drv);
    running = 0;
}
