#ifndef WIFI_H
#define WIFI_H

#include "pico/cyw43_arch.h"
#include "lwip/apps/http_client.h"

#define WIFI_SSID "brisa-2859800"  // Substitua pelo nome da sua rede Wi-Fi
#define WIFI_PASS "iyzgjra0" // Substitua pela senha da sua rede Wi-Fi

#define WIFI_HOSTNAME "api.thingspeak.com"
#define WIFI_URL "/update?api_key=9VMYBYO024GGHCIE"
#define WIFI_SERVERPORT 80

bool connect_to_wifi();

void result(void *arg, httpc_result_t httpc_result, u32_t rx_content_len, u32_t srv_res, err_t err);
err_t headers(httpc_state_t *connection, void *arg, struct pbuf *hdr, u16_t hdr_len, u32_t content_len);
err_t body(void *arg, struct altcp_pcb *conn, struct pbuf *p, err_t err);

#endif
