#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

#define DEVICE "/dev/input/event13"

// baseado no mapeamento padrão do meu controle -Xbox 360 :)
const char* nome_botao(int code) {
    switch (code) {
        case BTN_A:      return "A";
        case BTN_B:      return "B";
        case BTN_X:      return "X";
        case BTN_Y:      return "Y";
        case BTN_TL:     return "LB";
        case BTN_TR:     return "RB";
        case BTN_TL2:    return "LT (digital)";
        case BTN_TR2:    return "RT (digital)";
        case BTN_SELECT: return "Select/Back";
        case BTN_START:  return "Start";
        case BTN_THUMBL: return "L3";
        case BTN_THUMBR: return "R3";
        case BTN_DPAD_UP:    return "DPAD Cima";
        case BTN_DPAD_DOWN:  return "DPAD Baixo";
        case BTN_DPAD_LEFT:  return "DPAD Esquerda";
        case BTN_DPAD_RIGHT: return "DPAD Direita";
        default: return NULL;
    }
}

const char* nome_eixo(int code) {
    switch (code) {
        case ABS_X:  return "Esq X";
        case ABS_Y:  return "Esq Y";
        case ABS_RX: return "Dir X";
        case ABS_RY: return "Dir Y";
        case ABS_Z:  return "Gatilho L2";
        case ABS_RZ: return "Gatilho R2";
        case ABS_HAT0X: return "DPAD X";
        case ABS_HAT0Y: return "DPAD Y";
        default: return NULL;
    }
}

int main() {
    int fd = open(DEVICE, O_RDONLY);

    printf("Lendo controle em %s...\n\n", DEVICE);

    struct input_event ev;

    while (read(fd, &ev, sizeof(ev)) == sizeof(ev)) {

        if (ev.type == EV_KEY) {
            const char* nome = nome_botao(ev.code);
            if (nome) {
                if (ev.value == 1)
                    printf("▶ %s pressionado\n", nome);
                else if (ev.value == 0)
                    printf("◀ %s solto\n", nome);
            } else {
                // printa o código pra você mapear
                printf("Botão desconhecido code=%d value=%d\n", ev.code, ev.value);
            }

        } else if (ev.type == EV_ABS) {
            // eixos analógicos
            const char* nome = nome_eixo(ev.code);
            if (nome) {
                // ignora zona morta dos analógicos
                if (ev.code == ABS_X || ev.code == ABS_Y ||
                    ev.code == ABS_RX || ev.code == ABS_RY) {
                    if (ev.value > 5000 || ev.value < -5000)
                        printf("  %s: %d\n", nome, ev.value);
                } else {
                    // gatilhos e dpad sempre mostra
                    printf("  %s: %d\n", nome, ev.value);
                }
            }
        }
    }

    close(fd);
    return 0;
}
