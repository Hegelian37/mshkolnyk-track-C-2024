#ifndef UCHAT_H
#define UCHAT_H

#include "libmx.h"
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/stat.h>
#include <syslog.h>
#include <stdio.h>
#include "sqlite3.h"

#define MAX_CLIENTS 100
#define MAX_USERNAME_LENGTH 30

// Server functions
void daemonize_server(void);
void create_db(void);

// Client functions
void *receive_messages(void *arg);
char *ask_username(void);
char *ask_password(void);
void insert_user_data(sqlite3 *uchat_database, const char *name, const char *password);
void display_chat_history(sqlite3 *uchat_database);
void save_message(sqlite3 *uchat_database, const char *username, const char *message);

#endif
