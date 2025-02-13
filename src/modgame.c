#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "pico/cyw43_arch.h"
#include "lwip/apps/http_client.h"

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

int calculate_points() {
    // O total de pontos e igual ao numero de acertos * 5
    // dividido pelo tempo decorrido
    return correct_answers * 3; // / timer
}

void end_game() {
    // Nas respostas incorretas,
    // o jogador tem uma resposta sonora
    play_defeat_sound();

    int points = calculate_points();

    // Uma resposta visual
    display_defeat_screen(points);

    // A execucao e parada por 5 segundos, para
    // dar tempo de ler os pontos :P
    sleep_ms(5000);

    // Os dados sao enviados para o thingspeak nesse momento
    send_information_to_thingspeak(points);

    correct_answers = 0;
    // timer = 0;
}

void correct_answer() {
    // Nas respostas corretas,
    // o jogador tem uma resposta sonora
    play_victory_sound();

    correct_answers += 1; // e incrementado o numero de respostas corretas
}

int main(void) {
    // Preparando perifericos //////////
    // Mensagem de carregamento no display
    // display_loading_peripherals();
    stdio_init_all();
    setup_display();
    setup_buzzer();
    setup_button(BUTTON_A);
    setup_button(BUTTON_B);
    ////////////////////////////////////

    // Conectando com o wifi ///////////
    // (credenciais em include/wifi.h) /
    // display_loading_wifi();
    connect_to_wifi();
    play_victory_sound();
    ////////////////////////////////////

    while(1){
        // Gera uma questao aleatoria //////
        // e mostra no display /////////////
        Question q = generate_random_question();
        display_question(q, generate_answer(q), generate_bait(q));
        ////////////////////////////////////

        // Espera pelo usuario /////////////
        waiting_for_button = 1;
        // sleep para diminuir carga na CPU
        while(waiting_for_button) sleep_ms(10);
        ////////////////////////////////////

        // Trata qual botao foi pressionado
        if (button_pressed == BUTTON_A) correct_answer();
        if (button_pressed == BUTTON_B) end_game();
        ////////////////////////////////////
    }

    return 0; // :D
}
