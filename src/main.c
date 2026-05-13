#include <stddef.h>
#include "app.h"

int main(int argc, char **argv) {
    const char *module_path = (argc > 1) ? argv[1] : NULL;
    const char *params_path = (argc > 2) ? argv[2] : "config/params.toml";

    AppState app;
    app_init(&app, params_path);
    app_run(&app, module_path);
    app_shutdown(&app);
    return 0;
}
