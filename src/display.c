#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "inc/ssd1306.h"
#include "hardware/i2c.h"

#include "display.h"

// especificacoes tamanho do display //////////
// e dos pinos utilizados para i2c ////////////
const uint I2C_SDA = 14;
const uint I2C_SCL = 15;

struct render_area frame_area = {
    start_column : 0,
    end_column : ssd1306_width - 1,
    start_page : 0,
    end_page : ssd1306_n_pages - 1
};

uint8_t ssd[ssd1306_buffer_length];
///////////////////////////////////////////////

void reset_display() {
    // Limpa completamente o display
    memset(ssd, 0, ssd1306_buffer_length);
    render_on_display(ssd, &frame_area);
}

int setup_display() {
    i2c_init(i2c1, ssd1306_i2c_clock * 1000); // Inicializa a interface i2c
    
    // Prepara as interfaces gpio para ////////
    // funcionar com i2c //////////////////////
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    ///////////////////////////////////////////

    ssd1306_init();
    calculate_render_area_buffer_length(&frame_area);
    reset_display();

    return 0;
}

int display_question(Question q, int a, int b) {
    // Desenha a questao no display
    // linha por linha
    reset_display();

    // Algumas letras foram modificadas na fonte
    // para poder significar operacoes matematicas
    // ou parenteses
    // (ver mais no include/inc/ssd1306_font.h)
    char text[6][20];
    sprintf(text[0], " ");
    sprintf(text[1], "w%d z %dy x %d", q.a, q.b, q.m);
    sprintf(text[2], " ");
    sprintf(text[3], " ");
    sprintf(text[4], "ay %d", a);
    sprintf(text[5], "by %d", b);

    int y = 0;
    for (uint i = 0; i < 6; i++)
    {
        ssd1306_draw_string(ssd, 2, y, text[i]);
        y += 8;
    }

    render_on_display(ssd, &frame_area);

    return 0;
}

int display_defeat_screen(int points) {
    // Desenha a tela final de derrota
    // com o numero de pontos que o jogador fez
    reset_display();

    char text[6][20];
    sprintf(text[0], "  FIM DE JOGO  ");
    sprintf(text[1], "               ");
    sprintf(text[2], " voce conseguiu");
    sprintf(text[3], "    %d pontos  ", points);
    sprintf(text[4], "               ");
    sprintf(text[5], " ENVIANDO DADOS");

    int y = 8;
    for (uint i = 0; i < 6; i++)
    {
        ssd1306_draw_string(ssd, 2, y, text[i]);
        y += 8;
    }

    render_on_display(ssd, &frame_area);
}

int display_message(char* s1, char* s2) {
    // Desenha uma mensagem qualquer de duas linhas
    // na tela do display
    char t1[20];
    char t2[20];
    sprintf(t1, "%s", s1);
    sprintf(t2, "%s", s2);
    ssd1306_draw_string(ssd, 2, 24, t1);
    ssd1306_draw_string(ssd, 2, 32, t2);

    render_on_display(ssd, &frame_area);
}
