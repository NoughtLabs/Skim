#ifndef SKIM_RENDER_H
#define SKIM_RENDER_H

#include <stdbool.h>

// -- Rendering stuff. Mostly boring.
bool render_init(int width, int height, const char *title);
void render_shutdown(void);
bool render_should_close(void);
void render_set_fps(int fps);
float render_frame_time(void);

void render_camera_set(float x, float y, float z, float yaw, float pitch, bool tilted_left, bool tilted_right);
void render_camera_fov(float degrees);
void render_camera_clip(float near_plane, float far_plane);

void render_begin(void);
void render_end(void);

void render_world_begin(void);
void render_world_end(void);
void render_ground(float size);
void render_box(float x, float y, float z, float w, float h, float d);

void render_crosshair(void);
void render_fps(void);
void render_text(int x, int y, const char *text);

#endif