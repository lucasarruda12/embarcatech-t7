#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "question.h"
#include "display.h"
#include "music.h"
#include "wifi.h"

#define BUTTON_A 5
#define BUTTON_B 6

volatile int waiting_for_button = 0;
int button_pressed;
int points = 0;

void button_isr_handler(uint gpio, uint32_t events){
    if (!waiting_for_button) return;

    button_pressed = gpio;
    waiting_for_button = 0;

    return;
}

void setup_button(int button) {
    gpio_init(button);
    gpio_set_dir(button, GPIO_IN);
    gpio_pull_up(button);

    gpio_set_irq_enabled_with_callback(button, GPIO_IRQ_EDGE_FALL, true, button_isr_handler);
}

void end_game() {
    play_defeat_sound();
    show_defeat_screen(points);
    points = 0;
}

void correct_answer() {
    play_victory_sound();
    points += 1;
}

int main(void) {
    setup_display();
    setup_buzzer();

    setup_button(BUTTON_A);
    setup_button(BUTTON_B);

    connect_to_wifi();

    while(1){
        Question q = generate_random_question();
        display_question(q, generate_answer(q), generate_bait(q));

        waiting_for_button = 1;
        while(waiting_for_button) sleep_ms(10);

        if (button_pressed == BUTTON_A) correct_answer();
        if (button_pressed == BUTTON_B) end_game();
    }

    return 0;
}
