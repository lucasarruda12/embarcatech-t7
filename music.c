#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define BUZZER 21

uint slice_num;

void setup_buzzer() {
    gpio_set_function(BUZZER, GPIO_FUNC_PWM);
    pwm_set_gpio_level(BUZZER, 0);

    slice_num = pwm_gpio_to_slice_num(BUZZER);
}

void reset_buzzer() {
    pwm_set_gpio_level(BUZZER, 0);
}

void play_sound(int freq, int ms) {
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, clock_get_hz(clk_sys) / (freq * 4096));
    pwm_init(slice_num, &config, true);

    pwm_set_gpio_level(BUZZER, 4096);

    sleep_ms(ms);

    reset_buzzer();
}

void play_victory_sound() {
    play_sound(20000, 100);
}

void play_defeat_sound() {
    play_sound(1000, 300);
}
