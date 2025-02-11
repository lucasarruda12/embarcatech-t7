#ifndef QUESTION_H
#define QUESTION_H

typedef struct Question {
    int a;
    int b;
    int m;
} Question;

Question generate_random_question();
int generate_answer(Question);
int generate_bait(Question);

#endif
