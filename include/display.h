#ifndef DISPLAY_H
#define DISPLAY_H

#include "question.h"

int setup_display();
int display_question(Question, int, int);
int display_defeat_screen(int);
int display_message(char*, char*);

#endif
