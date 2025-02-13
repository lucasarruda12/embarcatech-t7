#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
#include <string.h>
#include <stdio.h>

#include "lwip/apps/http_client.h"
#include "lwip/dns.h"
#include "lwip/init.h"
#include "lwip/netdb.h"
#include "lwip/tcp.h"
#include "lwip/udp.h"
#include "lwip/sockets.h"

#include "wifi.h"
#include "music.h"
GET 

#define HTTP_SERVER "thingspeak.mathworks.com"
#define HTTP_PORT 80
#define HTTP_REQUEST "GET / HTTP/1.1\r\nHost: https://api.thingspeak.com/update?api_key=9VMYBYO024GGHCIE&field1=0\r\nConnection: close\r\n\r\n"

bool connect_to_wifi() {
    if (cyw43_arch_init()) return false;

    cyw43_arch_enable_sta_mode();

    if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 10000)) return false;
    
    return true;
}

void http_request() {
    int socket_fd;
    struct sockaddr_in server_addr;
    char request[] = "GET / HTTP/1.1\r\nHost: " SERVER "\r\nConnection: close\r\n\r\n";
    char response[1024];

    // Create socket
    socket_fd = lwip_socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        printf("Failed to create socket\n");
        return;
    }

    // Resolve host
    struct hostent *server = lwip_gethostbyname(SERVER);
    if (server == NULL) {
        printf("DNS lookup failed\n");
        return;
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = *(in_addr_t *)server->h_addr;

    // Connect to server
    if (lwip_connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection failed\n");
        return;
    }

    // Send request
    lwip_write(socket_fd, request, sizeof(request) - 1);

    // Read response
    int received = lwip_read(socket_fd, response, sizeof(response) - 1);
    if (received > 0) {
        response[received] = '\0';
        printf("Response:\n%s\n", response);
    } else {
        printf("No response received\n");
    }

    // Close socket
    lwip_close(socket_fd);
}
