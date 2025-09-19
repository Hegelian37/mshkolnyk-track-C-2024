#include "uchat.h"

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    init_database();

    create_auth_window();

    gtk_main();
    close_database();
    return 0;
}
