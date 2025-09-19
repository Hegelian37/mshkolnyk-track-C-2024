#include "uchat.h"

// Глобальные переменные для окна входа
GtkWidget *login_window;
GtkWidget *username_entry;
GtkWidget *password_entry;

// Функция для создания окна входа
void create_auth_window() {
    login_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(login_window), "Вхід у систему");
    gtk_window_set_default_size(GTK_WINDOW(login_window), 600, 400);

    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(login_window), grid);

    username_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(username_entry), "Логін");
    gtk_grid_attach(GTK_GRID(grid), username_entry, 0, 0, 2, 1);

    password_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(password_entry), "Пароль");
    gtk_entry_set_visibility(GTK_ENTRY(password_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), password_entry, 0, 1, 2, 1);

    GtkWidget *login_button = gtk_button_new_with_label("Увійти");
    gtk_grid_attach(GTK_GRID(grid), login_button, 0, 2, 1, 1);

    GtkWidget *register_button = gtk_button_new_with_label("Реєстрація");
    gtk_grid_attach(GTK_GRID(grid), register_button, 1, 2, 1, 1);

    g_signal_connect(login_button, "clicked", G_CALLBACK(on_login_button_clicked), NULL);
    g_signal_connect(register_button, "clicked", G_CALLBACK(create_registration_window), NULL);
    g_signal_connect(login_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(login_window);
}

// Обработчик для кнопки "Увійти"
void on_login_button_clicked(GtkButton *button, gpointer user_data) {
    const char *username = gtk_entry_get_text(GTK_ENTRY(username_entry));
    const char *password = gtk_entry_get_text(GTK_ENTRY(password_entry));

    if (validate_user(username, password)) {
        show_message_dialog("Успішний вхід!");
        gtk_widget_hide(login_window);
        create_main_window(); // Открыть главное окно
    } else {
        show_message_dialog("Невірний логін або пароль");
    }
}
