int spider_on = 0;

static int near_wall(world* w)
{
    vec3 p;
    vec3 dir;

    p = player_pos(w->local);
    dir = forward_vec();

    for (int i = 1; i < 4; i++)
    {
        vec3 probe = add(p, mul(dir, (float)i * 0.35f));
        if (solid_at(probe)) return 1;
    }

    return 0;
}

void spider_tick(world* w)
{
    if (!w || !spider_on) return;
    if (!on_ground(w->local)) return;
    if (!near_wall(w)) return;
    jump_force(w, 0.6f);
}

void loot_tick(world* w)
{
    if (!w->loaded) return;
    if (!key_down(0x46)) return;
    collector_pulse(w);
}

void craft_tick(world* w)
{
    if (!w->loaded) return;
    if (!craft_open()) return;
    set_craft_speed(50);
}
