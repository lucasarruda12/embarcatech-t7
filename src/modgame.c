#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/rand.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"
#include "lwip/apps/http_client.h"
#include "hardware/timer.h"

#include "question.h"
#include "display.h"
#include "music.h"
#include "wifi.h"

#define BUTTON_A 5
#define BUTTON_B 6

// Para a interrupcao para esperar o usuario apertar algum botao
volatile int waiting_for_button = 0;

// Marca qual dos dois botoes foi pressionado
volatile int button_pressed;

// Guarda o numero de respostas corretas durante o jogo
volatile int correct_answers = 0;

// Guarda o tempo que se passou desde o comeco da partida
volatile int match_timer = 0;

// Para guardar informacoes de baixo nivel sobre
// o estado de execucao do timer
struct repeating_timer timer;


// A funcao que realmente faz a requisicao http para a api do thingspeak
void send_information_to_thingspeak(int points) {
    // As informacoes de configuracao, credenciais e 
    // funcoes de callback estao definidas na include/wifi.h
    char url[100];
    sprintf(url, "%s&field1=%d", WIFI_URL, points); // Adiciono a quantidade de pontos na url como parametro

    // Adiciono aqui funcoes de callback,
    // mas essas sao apenas para debug.
    httpc_connection_t wifi_settings;
    wifi_settings.result_fn = result; 
    wifi_settings.headers_done_fn = headers;
    // Nao sao usadas na aplicacao final
    // (sao definidas tambem no wifi.h)

    err_t err = httpc_get_file_dns(WIFI_HOSTNAME, WIFI_SERVERPORT, url, &wifi_settings, body, NULL, NULL);
}

void button_isr_handler(uint gpio, uint32_t events){
    // Os dois botoes tem a mesma interrupcao,
    // cujo trabalho e so avisar ao loop
    // principal qual deles foi pressionado
 
    // A funcao so roda quando o jogo ja esta preparado
    // e a operacao ja foi mostrada no display
    if (!waiting_for_button) return;

    button_pressed = gpio;

    // Permite que o loop principal volte a rodar
    waiting_for_button = 0; 

    return;
}

void setup_button(int button) {
    // Funcao de preparo dos botoes
    gpio_init(button);
    gpio_set_dir(button, GPIO_IN);
    gpio_pull_up(button);

    // Os dois botoes tem a mesma interrupcao,
    gpio_set_irq_enabled_with_callback(button, GPIO_IRQ_EDGE_FALL, true, button_isr_handler);
}

bool timer_callback(struct repeating_timer* t) {
    // O unico trabalho do callback
    // e incrementar o tempo que passou durante
    // a partida
    //
    // (o que pode trazer pequenas imprecisoes,
    // mas sao toleraveis, ja que o proprio calculo
    // dos pontos tambem vai ser impreciso)
    match_timer += 1;
    return true;
}

void start_new_game() {
    // Funcao que roda antes do jogo comecar,
    // para preparar as variaveis de pontos
    // e os callbacks de timer
    correct_answers = 0;
    match_timer = 0;

    // Cancelo o timer anterior e adiciono um novo,
    // para evitar que o match_timer fique fora
    // de sincronia
    cancel_repeating_timer(&timer);
    add_repeating_timer_ms(1000, timer_callback, NULL, &timer);

    // Aviso que o tempo comecou a contar!
    play_victory_sound();
}

void end_game() {
    // Nas respostas incorretas,
    // o jogador tem uma resposta sonora
    play_defeat_sound();

    // Uma resposta visual
    int points = correct_answers * 30 / match_timer;
    display_defeat_screen(points);

    // A execucao e parada por 5 segundos, para
    // dar tempo de ler os pontos :P
    sleep_ms(5000);

    // Os dados sao enviados para o thingspeak nesse momento
    send_information_to_thingspeak(points);

    // O jogo nao pode parar!
    start_new_game();
}

void correct_answer() {
    // Nas respostas corretas,
    // o jogador tem uma resposta sonora
    play_victory_sound();

    correct_answers += 1; // e incrementado o numero de respostas corretas
}

int main(void) {
    // Preparando perifericos //////////
    stdio_init_all();
    setup_display();
    setup_buzzer();
    setup_button(BUTTON_A);
    setup_button(BUTTON_B);
    ////////////////////////////////////

    // Conectando com o wifi ///////////
    // (credenciais em include/wifi.h) /
    display_message("   conectando     ", "     a rede       ");
    connect_to_wifi();
    ////////////////////////////////////

    // reseto inicialmente as variaveis
    // de pontos e o timer
    start_new_game();
    ////////////////////////////////////

    while(1){
        // Gera uma questao aleatoria //////
        // e mostra no display /////////////
        Question q = generate_random_question();
        int correct_option = (get_rand_32() % 2) + 5;
        int answer = generate_answer(q);
        int bait = generate_bait(q);

        if (correct_option == BUTTON_A) {
            display_question(q, answer, bait);
        } else {
            display_question(q, bait, answer);
        }
        ////////////////////////////////////

        // Espera pelo usuario /////////////
        waiting_for_button = 1;
        // sleep para diminuir carga na CPU
        while(waiting_for_button) sleep_ms(10);
        ////////////////////////////////////

        // Trata qual botao foi pressionado
        if (button_pressed == correct_option) correct_answer();
        if (button_pressed != correct_option) end_game();
        ////////////////////////////////////
    }

    return 0; // :D
}
