#include "pico/stdlib.h"
#include <string.h>
#include <stdio.h>

#include "pico/cyw43_arch.h"
#include "lwip/apps/http_client.h"

#include "wifi.h"
#include "music.h"

// Parte desse codigo foi tirado do livro Programming
// the Raspberry Pi Pico/W in C (Second Edition), do Harry
// Fairhead. O codigo original esta disponivel em: 
// https://www.i-programmer.info/programming/hardware/15838-the-picow-in-c-simple-web-client.html

bool connect_to_wifi() {
    // Inicializa a arquitetura CYW43,
    // para poder utilizar funcoes do lwip e do
    // cyw43_arch
    if (cyw43_arch_init()) return false; 

    // Habilita conexoes ao Wifi em modo de station,
    // para poder conectar a pontos de acesso
    cyw43_arch_enable_sta_mode(); 

    // Tenta conectar a rede sem fio especificada
    // (cujas credenciais estao no include/wifi.h)
    // tenta por 10 segundos antes de desistir.
    if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 10000)) return false;
    
    return true;
}

////////////////////////////////////////////////////////////////
// Funcoes de callback, foram usadas somente para debugging ////
void result(void *arg, httpc_result_t httpc_result,
        u32_t rx_content_len, u32_t srv_res, err_t err)

{
    printf("transfer complete\n");
    printf("local result=%d\n", httpc_result);
    printf("http result=%d\n", srv_res);
}

err_t headers(httpc_state_t *connection, void *arg, 
    struct pbuf *hdr, u16_t hdr_len, u32_t content_len)
{
    printf("headers recieved\n");
    printf("content length=%d\n", content_len);
    printf("header length %d\n", hdr_len);
    printf("headers \n");
    return ERR_OK;
}

err_t body(void *arg, struct altcp_pcb *conn, 
                            struct pbuf *p, err_t err)
{
    printf("body\n");
    return ERR_OK;
}
////////////////////////////////////////////////////////////////
