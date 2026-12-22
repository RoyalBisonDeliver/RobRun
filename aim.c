int aim_on = 1;
float aim_fov = 4.5f;
float aim_smooth = 5.0f;

static u64 target = 0;
static uint bone = 0;

u64 best_target(world* w, float* out_fov)
{
    ent e;
    vec3 eyes;
    float best = aim_fov;
    u64 found = 0;

    eyes = camera_pos(w);
    *out_fov = best;

    for (uint i = 0; i < w->ents; i++)
    {
        if (!ent_read(w, i, &e)) continue;
        if (e.hp == 0) continue;

        float d = angle_to(eyes, pick_bone(e.addr, random_bone()));
        if (d >= best) continue;

        best = d;
        found = e.addr;
    }

    *out_fov = best;
    return found;
}

void aim_tick(world* w)
{
    vec2 sp;
    vec3 point;
    vec3 ang;

    if (!w || !aim_on) return;

    target = best_target(w, &aim_fov);
    if (!target) return;
    if (visible(w->local, target) == 0) return;

    bone = pick_bone(target, bone);
    point = bone_pos(target, bone);
    ang = calc_angle(camera_pos(w), point);
    ang = smooth(ang, aim_smooth);

    set_angle(ang.x, ang.y);
    recoil_reset(w);
}
