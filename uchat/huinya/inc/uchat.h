#ifndef UCHAT_H
#define UCHAT_H

#include <gtk/gtk.h>
#include <sqlite3.h>

// Function declarations
void create_main_window();
void create_auth_window();
void create_registration_window();
void show_message_dialog(const char *message);

void on_send_button_clicked(GtkButton *button, gpointer user_data);
void on_login_button_clicked(GtkButton *button, gpointer user_data);
void on_finish_button_clicked(GtkButton *button, gpointer user_data);

// Handlers for emoji functionality
gboolean on_emoji_button_hover(GtkWidget *widget, GdkEventCrossing *event, gpointer user_data);
gboolean on_emoji_selected(GtkWidget *widget, gpointer emoji);

int validate_user(const char *username, const char *password);
void add_user(const char *username, const char *password);
void init_database();
void close_database();

#endif
