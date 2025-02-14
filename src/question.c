#include "pico/rand.h"

#include "question.h"

Question generate_random_question() {
    // As questoes vao ser compostas por 3 numeros
    // (ver include/question.h) gerados aleatoriamente
    // entre curtos intervalos
    Question q;

    q.a = get_rand_32() % 20 + 1; // de 1 a 20
    q.b = get_rand_32() % 20 + 1; // de 1 a 20
    q.m = get_rand_32() % 9 + 2;  // de 2 a 10

    return q;
}

int generate_answer(Question q) {
    // Apenas resolve o problema
    return (q.a + q.b) % q.m;
}

int generate_bait(Question q) {
    // A isca de resposta vai ser um numero aleatorio
    // naquele intervalo
    int bait = get_rand_32() % q.m;

    // Se, por acaso, o bait for igual a resposta, 
    // tenta de novo para evitar confusoes
    while (bait == generate_answer(q)) {
        bait = get_rand_32() % q.m;
    }

    return bait;
}
