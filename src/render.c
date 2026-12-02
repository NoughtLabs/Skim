#include <skim/skim.h>
#include <raylib.h>
#include <rlgl.h>
#include <math.h>

static Camera3D cam;

static const Color SKY_COLOR    = {  6,   8,  16, 255};
static const Color GROUND_COLOR = { 18,  22,  28, 255};
static const Color BOX_FILL     = { 60,  70,  90, 255};
static const Color BOX_WIRE     = {120, 140, 180, 255};

// ---------------- window ----------------

bool render_init(int width, int height, const char *title) {
    InitWindow(width, height, title);
    if (!IsWindowReady()) return false;

    SetTargetFPS(144);

    cam = (Camera3D){0};
    cam.up         = (Vector3){0.0f, 1.0f, 0.0f};
    cam.target     = (Vector3){0.0f, 0.0f, 1.0f};
    cam.fovy       = 75.0f;
    cam.projection = CAMERA_PERSPECTIVE;
    return true;
}

void render_shutdown(void)         { CloseWindow(); }
bool render_should_close(void)     { return WindowShouldClose(); }
void render_set_fps(int fps)       { SetTargetFPS(fps); }
float render_frame_time(void)      { return GetFrameTime(); }

// ---------------- camera ----------------

#define LEAN_OFFSET 0.35f   // meters the head moves sideways
#define LEAN_ROLL   0.26f   // radians of camera roll (~15 degrees)
#define LEAN_SPEED  6.0f    // visual ease speed, per second

static float lean_visual = 0.0f;

static float approach_f(float cur, float target, float delta) {
    if (cur < target) { cur += delta; if (cur > target) cur = target; }
    else              { cur -= delta; if (cur < target) cur = target; }
    return cur;
}

void render_camera_set(float x, float y, float z, float yaw, float pitch, bool tilted_left, bool tilted_right) {
    float target = (tilted_right ? 1.0f : 0.0f) - (tilted_left ? 1.0f : 0.0f);
    lean_visual = approach_f(lean_visual, target, LEAN_SPEED * GetFrameTime());
    float l = lean_visual;

    float sp = sinf(pitch), cp = cosf(pitch);
    float sy = sinf(yaw),   cy = cosf(yaw);

    Vector3 f = {  cp * sy,  sp,   cp * cy };   // forward
    Vector3 r = { -cy,       0.0f, sy      };   // right (flat)
    Vector3 u = { -sp * sy,  cp,  -sp * cy };   // up

    float roll = l * LEAN_ROLL;

    cam.position = (Vector3){
        x + r.x * l * LEAN_OFFSET,
        y,
        z + r.z * l * LEAN_OFFSET
    };
    cam.target = (Vector3){
        cam.position.x + f.x,
        cam.position.y + f.y,
        cam.position.z + f.z
    };
    cam.up = (Vector3){
        u.x * cosf(roll) + r.x * sinf(roll),
        u.y * cosf(roll) + r.y * sinf(roll),
        u.z * cosf(roll) + r.z * sinf(roll)
    };
}

void render_camera_fov(float degrees) {
    cam.fovy = degrees;
}

// Raylib's clip planes are global, and a huge map needs a far plane to match.
// Keep near_plane as large as you can get away with, since depth precision
// gets worse as far/near grows.
void render_camera_clip(float near_plane, float far_plane) {
    rlSetClipPlanes((double)near_plane, (double)far_plane);
}

// ---------------- frame ----------------

void render_begin(void) {
    BeginDrawing();
    ClearBackground(SKY_COLOR);
}

void render_end(void) {
    EndDrawing();
}

// ---------------- 3D pass ----------------

void render_world_begin(void) { BeginMode3D(cam); }
void render_world_end(void)   { EndMode3D(); }

void render_ground(float size) {
    // Slightly below 0 so the grid lines don't z-fight with the plane.
    DrawPlane((Vector3){0.0f, -0.01f, 0.0f}, (Vector2){size, size}, GROUND_COLOR);
    DrawGrid((int)(size / 2.0f), 2.0f);
}

// Centered at (x, y, z). Size is width, height, depth.
void render_box(float x, float y, float z, float w, float h, float d) {
    Vector3 pos = {x, y, z};
    DrawCube(pos, w, h, d, BOX_FILL);
    DrawCubeWires(pos, w, h, d, BOX_WIRE);
}

// ---------------- 2D pass ----------------

void render_crosshair(void) {
    int cx = GetScreenWidth() / 2;
    int cy = GetScreenHeight() / 2;

    DrawLine(cx - 8, cy, cx + 8, cy, RAYWHITE);
    DrawLine(cx, cy - 8, cx, cy + 8, RAYWHITE);
}

void render_fps(void) {
    DrawFPS(10, 10);
}

void render_text(int x, int y, const char *text) {
    DrawText(text, x, y, 20, LIGHTGRAY);
}