#include <inttypes.h>
#include <avr/io.h>

// ================== DEFINES ==================

// BOTONES (activos en 0)
#define SWITCH      PB0
#define DERECHA     PB1
#define IZQUIERDA   PB2
#define EMERGENCIA  PB3

// LEDS
#define AZUL        PB5
#define VERDE       PC0
#define AMARILLO    PC1
#define BLANCO      PC2
#define ROJO        PC3

// MOTOR
#define IN2         PC4
#define IN1         PC5
#define ENA         PD7

// ================== FSM ==================
typedef enum {
    STATE_OFF,
    STATE_IDLE,
    STATE_RIGHT,
    STATE_LEFT,
    STATE_EMERGENCY
} system_state_t;

// ================== FUNCIONES ==================

void init(void)
{
    // Botones como entrada + pull-up
    DDRB &= ~((1<<SWITCH)|(1<<DERECHA)|(1<<IZQUIERDA)|(1<<EMERGENCIA));
    PORTB |=  (1<<SWITCH)|(1<<DERECHA)|(1<<IZQUIERDA)|(1<<EMERGENCIA);

    // LEDs como salida
    DDRB |= (1<<AZUL);
    DDRC |= (1<<VERDE)|(1<<AMARILLO)|(1<<BLANCO)|(1<<ROJO);

    // Motor
    DDRC |= (1<<IN1)|(1<<IN2);
    DDRD |= (1<<ENA);

    // Display PD0–PD6
    DDRD |= 0b01111111;
}

void display(uint8_t val)
{
    PORTD = (PORTD & (1<<ENA)) | (val & 0b01111111);
}

void motor_stop(void)
{
    PORTD &= ~(1<<ENA);
    PORTC &= ~((1<<IN1)|(1<<IN2));
}

void motor_right(void)
{
    PORTC |=  (1<<IN1);
    PORTC &= ~(1<<IN2);
    PORTD |=  (1<<ENA);
}

void motor_left(void)
{
    PORTC |=  (1<<IN2);
    PORTC &= ~(1<<IN1);
    PORTD |=  (1<<ENA);
}

// ================== MAIN ==================

int main(void)
{
    init();

    system_state_t state = STATE_OFF;
    uint8_t emergencia_prev = 1;

    while (1)
    {
        // -------- LECTURA BOTONES --------
        uint8_t sw   = !(PINB & (1<<SWITCH));
        uint8_t der  = !(PINB & (1<<DERECHA));
        uint8_t izq  = !(PINB & (1<<IZQUIERDA));
        uint8_t eme  = !(PINB & (1<<EMERGENCIA));

        // -------- EMERGENCIA (toggle) --------
        if (eme && emergencia_prev)
        {
            state = (state == STATE_EMERGENCY) ? STATE_OFF : STATE_EMERGENCY;
        }
        emergencia_prev = !eme;

        // -------- FSM --------
        switch (state)
        {
            case STATE_OFF:
                PORTB |= (1<<AZUL);
                PORTC &= ~((1<<VERDE)|(1<<AMARILLO)|(1<<BLANCO)|(1<<ROJO));
                motor_stop();
                display(0b00110001); // 1

                if (sw)
                    state = STATE_IDLE;
                break;

            case STATE_IDLE:
                PORTB &= ~(1<<AZUL);
                PORTC |= (1<<VERDE);
                PORTC &= ~((1<<AMARILLO)|(1<<BLANCO)|(1<<ROJO));
                motor_stop();
                display(0b11110011); // -

                if (!sw)
                    state = STATE_OFF;
                else if (der)
                    state = STATE_RIGHT;
                else if (izq)
                    state = STATE_LEFT;
                break;

            case STATE_RIGHT:
                PORTC |= (1<<AMARILLO);
                PORTC &= ~((1<<BLANCO)|(1<<ROJO));
                motor_right();
                display(0b01011110); // C

                if (!sw)
                    state = STATE_OFF;
                else if (izq)
                    state = STATE_LEFT;
                break;

            case STATE_LEFT:
                PORTC |= (1<<BLANCO);
                PORTC &= ~((1<<AMARILLO)|(1<<ROJO));
                motor_left();
                display(0b00000110); // 3

                if (!sw)
                    state = STATE_OFF;
                else if (der)
                    state = STATE_RIGHT;
                break;

            case STATE_EMERGENCY:
                motor_stop();
                PORTB &= ~(1<<AZUL);
                PORTC &= ~((1<<VERDE)|(1<<AMARILLO)|(1<<BLANCO));
                PORTC |= (1<<ROJO);
                display(0b01111001); // E
                break;
        }
    }
}
