/* Original Fplay panel assets, with the native window retaining its title bar. */
enum {
    PANEL_CORNER = 8, PROGRESS_X = 8, PROGRESS_W = WIDTH - 2*PROGRESS_X,
    PROGRESS_Y = VIDEO_HEIGHT + 7, PROGRESS_H = 10,
    PLAY_X = WIDTH/2 - 16, PLAY_Y = VIDEO_HEIGHT + 19,
    STOP_X = WIDTH/2 - 44, STOP_Y = VIDEO_HEIGHT + 23,
    VOLUME_X = 8, VOLUME_Y = VIDEO_HEIGHT + 28, VOLUME_TRACK = 96,
    OPEN_X = WIDTH - 100, FULL_X = WIDTH - 32
};

#define SKIN_ASSET(name) extern const unsigned name[] __attribute__((visibility("hidden")))
SKIN_ASSET(skin_panel);
SKIN_ASSET(skin_left);
SKIN_ASSET(skin_right);
SKIN_ASSET(skin_play);
SKIN_ASSET(skin_pause);
SKIN_ASSET(skin_stop);
SKIN_ASSET(skin_progress);
SKIN_ASSET(skin_level);
SKIN_ASSET(skin_slider);
SKIN_ASSET(skin_volume);
SKIN_ASSET(skin_full);
#undef SKIN_ASSET

static void blit_art(const unsigned *asset, unsigned x, unsigned y, unsigned w, unsigned h) {
    for (unsigned row = 0; row < h; ++row)
        for (unsigned col = 0; col < w; ++col)
            frame[(y+row)*WIDTH+x+col] = asset[row*w+col];
}

static void show_controls(void) {
    if (full_width) return;
    for (unsigned y = 0; y < PANEL_HEIGHT; ++y)
        rect(PANEL_CORNER, VIDEO_HEIGHT+y, WIDTH-2*PANEL_CORNER, 1, skin_panel[y]);
    blit_art(skin_left, 0, VIDEO_HEIGHT, PANEL_CORNER, PANEL_HEIGHT);
    blit_art(skin_right, WIDTH-PANEL_CORNER, VIDEO_HEIGHT, PANEL_CORNER, PANEL_HEIGHT);
    unsigned progress = movie.count > 1 ? frame_time(current)*PROGRESS_W/frame_time(movie.count-1) : 0;
    for (unsigned y = 0; y < PROGRESS_H; ++y) {
        rect(PROGRESS_X, PROGRESS_Y+y, PROGRESS_W, 1, skin_progress[y]);
        rect(PROGRESS_X, PROGRESS_Y+y, progress, 1, skin_level[y]);
    }
    blit_art(playing ? skin_pause : skin_play, PLAY_X, PLAY_Y, 32, 32);
    blit_art(skin_stop, STOP_X, STOP_Y, 24, 24);
    rect(VOLUME_X, VOLUME_Y, VOLUME_TRACK+12, 11, 0x1c1c1c);
    blit_art(skin_volume, VOLUME_X+6, VOLUME_Y+4, VOLUME_TRACK, 4);
    unsigned level = mute ? 0 : volume*VOLUME_TRACK/10;
    blit_art(skin_slider, VOLUME_X+level, VOLUME_Y, 12, 11);
    draw_text(OPEN_X, VIDEO_HEIGHT+25, 0xe9edf2, "Open");
    blit_art(skin_full, FULL_X, VIDEO_HEIGHT+24, 18, 18);
    present(WIDTH, HEIGHT);
}

static unsigned position_on_track(int x) {
    if (x < PROGRESS_X) return 0;
    return time_frame(min((unsigned)(x-PROGRESS_X), PROGRESS_W-1)*
                      frame_time(movie.count-1)/(PROGRESS_W-1));
}
