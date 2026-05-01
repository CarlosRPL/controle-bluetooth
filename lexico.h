#ifndef BOTOES_H
#define BOTOES_H

#include <linux/input.h>

#define DEAD_ZONE  5000
#define MUITO      20000

const char* nome_botao(int code, int value) {
    if (value == 0) return NULL;
    switch (code) {
        case BTN_A:          return "A";
        case BTN_B:          return "B";
        case BTN_X:          return "X";
        case BTN_Y:          return "Y";
        case BTN_TL:         return "LB";
        case BTN_TR:         return "RB";
        case BTN_TL2:        return "LT";
        case BTN_TR2:        return "RT";
        case BTN_SELECT:     return "SELECT";
        case BTN_START:      return "START";
        case BTN_THUMBL:     return "L3";
        case BTN_THUMBR:     return "R3";
        case BTN_DPAD_UP:    return "DPAD_CIMA";
        case BTN_DPAD_DOWN:  return "DPAD_BAIXO";
        case BTN_DPAD_LEFT:  return "DPAD_ESQ";
        case BTN_DPAD_RIGHT: return "DPAD_DIR";
        default:             return NULL;
    }
}

const char* nome_eixo(int code, int value) {
    static char buf[32];

    switch (code) {
        case ABS_X:
            if (value > -DEAD_ZONE && value < DEAD_ZONE) return NULL;
            snprintf(buf, sizeof(buf), "ESQ_X:%d", value);
            return buf;
        case ABS_Y:
            if (value > -DEAD_ZONE && value < DEAD_ZONE) return NULL;
            snprintf(buf, sizeof(buf), "ESQ_Y:%d", value);
            return buf;
        case ABS_RX:
            if (value > -DEAD_ZONE && value < DEAD_ZONE) return NULL;
            snprintf(buf, sizeof(buf), "DIR_X:%d", value);
            return buf;
        case ABS_RY:
            if (value > -DEAD_ZONE && value < DEAD_ZONE) return NULL;
            snprintf(buf, sizeof(buf), "DIR_Y:%d", value);
            return buf;
        case ABS_Z:
            if (value < 10) return NULL;
            snprintf(buf, sizeof(buf), "L2:%d", value);
            return buf;
        case ABS_RZ:
            if (value < 10) return NULL;
            snprintf(buf, sizeof(buf), "R2:%d", value);
            return buf;
        case ABS_HAT0X:
            if (value == -1) return "DPAD_ESQ";
            if (value ==  1) return "DPAD_DIR";
            return NULL;
        case ABS_HAT0Y:
            if (value == -1) return "DPAD_CIMA";
            if (value ==  1) return "DPAD_BAIXO";
            return NULL;
        default:
            return NULL;
    }
}    // zona morta
    if (value > -DEAD_ZONE && value < DEAD_ZONE)
        return NULL;

    // monta a string estaticamente (um buffer por eixo)
    static char buf_x[32], buf_rx[32], buf_y[32], buf_ry[32];
    char *buf = (code == ABS_X)  ? buf_x  :
                (code == ABS_RX) ? buf_rx :
                (code == ABS_Y)  ? buf_y  : buf_ry;

    const char *intensidade = (value > MUITO || value < -MUITO) ? "MUITO" : "POUCO";
    const char *direcao     = (value < 0) ? neg : pos;

    snprintf(buf, 32, "%s_%s_%s", eixo, intensidade, direcao);
    return buf;
}

#endif
