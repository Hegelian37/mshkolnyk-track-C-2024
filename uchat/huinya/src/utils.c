#include "uchat.h"

// Функция для отображения всплывающего окна с сообщением
void show_message_dialog(const char *message) {
    GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_DESTROY_WITH_PARENT, 
                                               GTK_MESSAGE_INFO, GTK_BUTTONS_OK, 
                                               "%s", message);
    gtk_window_set_title(GTK_WINDOW(dialog), "Інформація");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}
