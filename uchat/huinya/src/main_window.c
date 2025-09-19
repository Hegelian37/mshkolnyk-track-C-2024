#include "uchat.h"

// Глобальные переменные для главного окна и элементов
GtkWidget *main_window;
GtkWidget *chat_display;
GtkWidget *message_entry;
GtkWidget *profile_button;
GtkWidget *search_entry;
GtkWidget *search_button;
GtkWidget *emoji_button;
GtkWidget *emoji_popover;

// Функция для создания главного окна
void create_main_window() {
    main_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(main_window), "Головна сторінка");
    gtk_window_set_default_size(GTK_WINDOW(main_window), 800, 600);

    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(main_window), main_box);

    // Верхняя панель с кнопками
    GtkWidget *top_panel = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(main_box), top_panel, FALSE, FALSE, 5);

    // Кнопка профиля
    profile_button = gtk_button_new_with_label("Профіль");
    gtk_box_pack_start(GTK_BOX(top_panel), profile_button, FALSE, FALSE, 5);

    // Поле для ввода поиска
    search_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(search_entry), "Пошук...");
    gtk_box_pack_start(GTK_BOX(top_panel), search_entry, TRUE, TRUE, 5);

    // Кнопка поиска
    search_button = gtk_button_new_with_label("Пошук");
    gtk_box_pack_start(GTK_BOX(top_panel), search_button, FALSE, FALSE, 5);

    // Поле для отображения сообщений
    chat_display = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(chat_display), FALSE);
    gtk_box_pack_start(GTK_BOX(main_box), chat_display, TRUE, TRUE, 5);

    // Нижняя панель с полем ввода и кнопками
    GtkWidget *bottom_panel = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(main_box), bottom_panel, FALSE, FALSE, 5);

    // Кнопка смайлика
    emoji_button = gtk_button_new_with_label("😊");
    gtk_box_pack_start(GTK_BOX(bottom_panel), emoji_button, FALSE, FALSE, 5);

    // Создание всплывающей панели смайликов
    emoji_popover = gtk_popover_new(emoji_button);
    GtkWidget *emoji_grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(emoji_popover), emoji_grid);

    // Обновленный список смайликов
    const char *emojis[] = {
        "😊", "😂", "😍", "😢", "😡", 
        "😜", "👍", "👎", "🥰", "🤯", 
        "🥲", "😇", "🤔", "😬", "🙌", 
        "👀", "😱", "😤", "🖕", "😭"
    };

    int columns = 4; // Устанавливаем 4 столбца для прямоугольного вида (4x5)
    for (int i = 0; i < 20; i++) {
        GtkWidget *emoji_button = gtk_button_new();
        gtk_widget_set_size_request(emoji_button, 28, 28); // Размер кнопок
        gtk_button_set_relief(GTK_BUTTON(emoji_button), GTK_RELIEF_NONE); // Убираем рамку кнопки

        // Создаем метку со смайликом
        GtkWidget *emoji_label = gtk_label_new(emojis[i]);
        gtk_container_add(GTK_CONTAINER(emoji_button), emoji_label);

        // Устанавливаем округлую форму кнопки через CSS
        GtkCssProvider *css_provider = gtk_css_provider_new();
        gtk_css_provider_load_from_data(css_provider,
                                        "button { border-radius: 50%; background-color: transparent; padding: 0; } "
                                        "label { font-size: 16px; }", -1, NULL);
        GtkStyleContext *context = gtk_widget_get_style_context(emoji_button);
        gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

        gtk_widget_set_margin_start(emoji_button, 2); // Уменьшаем расстояния между кнопками
        gtk_widget_set_margin_end(emoji_button, 2);
        gtk_widget_set_margin_top(emoji_button, 2);
        gtk_widget_set_margin_bottom(emoji_button, 2);

        // Используем переменную columns для задания сетки
        gtk_grid_attach(GTK_GRID(emoji_grid), emoji_button, i % columns, i / columns, 1, 1);

        g_signal_connect(emoji_button, "clicked", G_CALLBACK(on_emoji_selected), (gpointer)emojis[i]);
    }

    gtk_widget_show_all(emoji_grid);

    // Поле ввода сообщения
    message_entry = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(bottom_panel), message_entry, TRUE, TRUE, 5);

    // Кнопка отправки сообщения
    GtkWidget *send_button = gtk_button_new_with_label("Відправити");
    gtk_box_pack_start(GTK_BOX(bottom_panel), send_button, FALSE, FALSE, 5);

    // Подключение сигналов
    g_signal_connect(send_button, "clicked", G_CALLBACK(on_send_button_clicked), NULL);
    g_signal_connect(main_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(emoji_button, "enter-notify-event", G_CALLBACK(on_emoji_button_hover), NULL);

    gtk_widget_show_all(main_window);
}

// Обработчик при наведении на кнопку смайлика
gboolean on_emoji_button_hover(GtkWidget *widget, GdkEventCrossing *event, gpointer user_data) {
    gtk_popover_popup(GTK_POPOVER(emoji_popover));
    return TRUE;
}

// Обработчик выбора смайлика
gboolean on_emoji_selected(GtkWidget *widget, gpointer emoji) {
    const char *emoji_text = (const char *)emoji;
    const char *current_text = gtk_entry_get_text(GTK_ENTRY(message_entry));

    // Создаем новое сообщение с добавленным смайликом
    char new_text[256];
    snprintf(new_text, sizeof(new_text), "%s%s", current_text, emoji_text);

    // Устанавливаем новый текст в поле ввода
    gtk_entry_set_text(GTK_ENTRY(message_entry), new_text);

    return TRUE;
}

// Обработчик для кнопки "Відправити"
void on_send_button_clicked(GtkButton *button, gpointer user_data) {
    const char *message = gtk_entry_get_text(GTK_ENTRY(message_entry));
    if (strlen(message) > 0) {
        // Получение буфера текста и добавление нового сообщения
        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(chat_display));
        GtkTextIter end;
        gtk_text_buffer_get_end_iter(buffer, &end);
        gtk_text_buffer_insert(buffer, &end, "Ви: ", -1);
        gtk_text_buffer_insert(buffer, &end, message, -1);
        gtk_text_buffer_insert(buffer, &end, "\n", -1);

        // Очистка поля ввода
        gtk_entry_set_text(GTK_ENTRY(message_entry), "");
    }
}
