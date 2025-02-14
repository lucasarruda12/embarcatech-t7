#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define BUZZER 21
uint slice_num;

void setup_buzzer() {
   
    gpio_set_function(BUZZER, GPIO_FUNC_PWM); // Prepara o pino gpio como pwm
                                              
    // Reseta o buzzer, para ter certeza
    // de que nada vai tocar antes da hora
    pwm_set_gpio_level(BUZZER, 0);

    // Guarda o slice correto do pino
    slice_num = pwm_gpio_to_slice_num(BUZZER);
}

void reset_buzzer() {
    // seta o level do pwm para 0,
    // parando o buzzer
    pwm_set_gpio_level(BUZZER, 0);
}

void play_sound(int freq, int ms) {
    // Configuracoes do pwm ///////////////////
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, clock_get_hz(clk_sys) / (freq * 4096));
    pwm_init(slice_num, &config, true);
    ///////////////////////////////////////////

    // coloca o nivel no maximo
    pwm_set_gpio_level(BUZZER, 4096);

    // dorme pelo tempo especificado,
    // enquanto o buzzer toca
    sleep_ms(ms);

    // e desliga o buzzer no final
    reset_buzzer();
}

void play_victory_sound() {
    // Toca um som agudo, para sinalizar algo bom!
    play_sound(20000, 100);
}

void play_defeat_sound() {
    // Toca um som grave e mais longo
    play_sound(1000, 300);
}
