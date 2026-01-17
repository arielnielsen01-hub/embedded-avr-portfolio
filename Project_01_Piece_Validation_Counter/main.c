#include <inttypes.h>
#include <avr/io.h>

/* ===== ENTRADAS ===== */
#define SENSOR   PB0
#define PIEZA    PB1
#define RESET    PB2

/* ===== SALIDAS ===== */
#define LED_VERDE PD0
#define LED_ROJO  PD1

/* ===== DISPLAY BCD (PC0–PC3) ===== */
#define DISP_MASK 0x0F

void init_hw(void)
{
    DDRB &= ~((1<<SENSOR)|(1<<PIEZA)|(1<<RESET));
    PORTB |=  (1<<SENSOR)|(1<<PIEZA)|(1<<RESET);

    DDRD |= (1<<LED_VERDE)|(1<<LED_ROJO);
    DDRC |= DISP_MASK;
}

int main(void)
{
    uint8_t contador = 0;
    uint8_t pieza_valida_prev = 0;

    init_hw();

    while (1)
    {
        uint8_t pieza  = !(PINB & (1<<PIEZA));
        uint8_t sensor = !(PINB & (1<<SENSOR));

        /* LEDs */
        if (pieza && sensor)
            PORTD |=  (1<<LED_VERDE);
        else
            PORTD &= ~(1<<LED_VERDE);

        if (pieza && !sensor)
            PORTD |=  (1<<LED_ROJO);
        else
            PORTD &= ~(1<<LED_ROJO);

        /* Conteo por flanco */
        if (pieza && sensor && !pieza_valida_prev)
        {
            contador++;
            if (contador > 9) contador = 0;
        }

        pieza_valida_prev = (pieza && sensor);

        /* Display */
        PORTC = (PORTC & ~DISP_MASK) | (contador & DISP_MASK);

        /* Reset */
        if (!(PINB & (1<<RESET)))
            contador = 0;
    }
}
