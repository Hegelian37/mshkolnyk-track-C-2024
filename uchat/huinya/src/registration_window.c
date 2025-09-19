#include "uchat.h"

// Объявляем переменную login_window как внешнюю, чтобы она была доступна
extern GtkWidget *login_window;

// Глобальные переменные для окна регистрации
GtkWidget *registration_window;
GtkWidget *registration_username_entry;
GtkWidget *registration_password_entry;

// Функция для создания окна регистрации
void create_registration_window() {
    registration_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(registration_window), "Реєстрація");
    gtk_window_set_default_size(GTK_WINDOW(registration_window), 600, 400);

    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(registration_window), grid);

    registration_username_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(registration_username_entry), "Новий логін");
    gtk_grid_attach(GTK_GRID(grid), registration_username_entry, 0, 0, 2, 1);

    registration_password_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(registration_password_entry), "Новий пароль");
    gtk_entry_set_visibility(GTK_ENTRY(registration_password_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), registration_password_entry, 0, 1, 2, 1);

    GtkWidget *finish_button = gtk_button_new_with_label("Завершити");
    gtk_grid_attach(GTK_GRID(grid), finish_button, 0, 2, 2, 1);

    g_signal_connect(finish_button, "clicked", G_CALLBACK(on_finish_button_clicked), NULL);
    g_signal_connect(registration_window, "destroy", G_CALLBACK(gtk_widget_destroy), NULL);

    gtk_widget_show_all(registration_window);
}

// Обработчик для кнопки "Завершити"
void on_finish_button_clicked(GtkButton *button, gpointer user_data) {
    const char *username = gtk_entry_get_text(GTK_ENTRY(registration_username_entry));
    const char *password = gtk_entry_get_text(GTK_ENTRY(registration_password_entry));
    add_user(username, password);

    show_message_dialog("Дякуємо за реєстрацію!");

    gtk_widget_destroy(registration_window);
    gtk_widget_show_all(login_window);
}
