static uint esp_color = 0xFF4FA3F7;
static uint esp_text = 0xFFFFFFFF;

void draw_player_box(vec2 screen, float height)
{
    float w = height * 0.42f;

    overlay_box((int)(screen.x - w / 2), (int)screen.y, (int)w, (int)height, esp_color);
    overlay_line((int)(screen.x - w / 2), (int)screen.y, (int)(screen.x + w / 2), (int)screen.y, esp_color);
}

void esp_frame(void* swap, world* w)
{
    float matrix[16];
    ent e;
    vec2 p;

    if (!w || !esp_on) return;
    if (!view_matrix(w, matrix)) return;

    overlay_begin();

    for (uint i = 0; i < w->ents; i++)
    {
        if (!ent_read(w, i, &e)) continue;
        if (e.hp == 0 || e.addr == w->local) continue;

        p = project(e.pos, matrix);
        if (!on_screen(p)) continue;

        draw_player_box(p, screen_dist(p));
        overlay_text((int)p.x, (int)p.y - 14, name_of(e.addr), esp_text);
    }

    overlay_end();
}
