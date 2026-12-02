#include <skim/config.h>
#include <skim/skim.h>
#include <string.h>

extern void gameentry(gameconfig *config);
extern const char* gamename;

int main(int argc, char *argv[]) {
    gameconfig config = {0};
    if (argc > 1) {
        bool debug = false;

        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--debug") == 0) {
                debug = true;
            }
        }

        if (debug) {
            config.isdebug = true;
        }
    }
    render_init(1920, 1080, gamename);
    gameentry(&config);
    render_shutdown();

    return 0;
}