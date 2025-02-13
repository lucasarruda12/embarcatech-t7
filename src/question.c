#include "pico/rand.h"

#include "question.h"

Question generate_random_question() {
    Question q;

    q.a = get_rand_32() % 20 + 1;      
    q.b = get_rand_32() % 20 + 1;      
    q.m = get_rand_32() % 9 + 2;

    return q;
}

int generate_answer(Question q) {
    return (q.a + q.b) % q.m;
}

int generate_bait(Question q) {
    int bait = get_rand_32() % q.m;

    while (bait == generate_answer(q)) {
        bait = get_rand_32() % q.m;
    }

    return bait;
}
