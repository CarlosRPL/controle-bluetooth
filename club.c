#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <linux/input.h>
#include <bluetooth/bluetooth.h>
#include <bluetooth/rfcomm.h>
#include "lexico.h"

#define GAMEPAD  "/dev/input/event13"
#define ESP32_MAC "XX:XX:XX:XX:XX:XX"

int conectar_bt() {
    int bt_fd = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);

    struct sockaddr_rc addr = {
        .rc_family  = AF_BLUETOOTH,
        .rc_channel = 1,
    };
    str2ba(ESP32_MAC, &addr.rc_bdaddr);

    printf("Conectando ao ESP32 (%s)...\n", ESP32_MAC);
    if (connect(bt_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return -1;
    }
    printf("Conectado!\n");
    return bt_fd;
}

int main() {
    int ctrl_fd = open(GAMEPAD, O_RDONLY);
    if (ctrl_fd < 0) { perror("controle"); return 1; }

    int bt_fd = conectar_bt();
    if (bt_fd < 0) return 1;

    struct input_event ev;
    char msg[64];

    while (read(ctrl_fd, &ev, sizeof(ev)) == sizeof(ev)) {
        const char *evento = NULL;

        if (ev.type == EV_KEY)
            evento = nome_botao(ev.code, ev.value);
        else if (ev.type == EV_ABS)
            evento = nome_eixo(ev.code, ev.value);

        if (evento) {
            int n = snprintf(msg, sizeof(msg), "%s\n", evento);
            printf("▶ %s", msg);
            if (write(bt_fd, msg, n) < 0) {
                perror("conexão perdida");
                break;
            }
        }
    }

    close(bt_fd);
    close(ctrl_fd);
    return 0;
}
