/*
 * Prelab5_pwm.c
 * Description: Control de 1 servo con 1 potenciometro
 *              usando ADC y PWM. Libreria propia pwm.h
 */
/****************************************/
#include <avr/io.h>
#include <avr/interrupt.h>
#include "pwm.h"
/****************************************/
void setup();
void initADC();
uint16_t leerADC(uint8_t canal);
/****************************************/
int main(void)
{
    cli();
    setup();
    initADC();
    initPWM();
    sei();

    while(1)
    {
        // Pot en A0 -> Servo en D9 (PB1)
        uint16_t adc_val = leerADC(0);
        setServo1(adc_val);
    }
}
/****************************************/
void setup()
{
    // D9 (PB1) como salida para servo
    DDRB |=  (1<<DDB1);
    PORTB &= ~(1<<PB1);
}

void initADC()
{
    ADMUX  = 0;
    ADMUX  |= (1<<REFS0);  // AVcc como referencia
    ADCSRA  = 0;
    ADCSRA |= (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0); // prescaler /128
}

uint16_t leerADC(uint8_t canal)
{
    // Correccion: garantizar que REFS0 siempre este activo
    ADMUX = (1<<REFS0) | (canal & 0x0F);
    ADCSRA |= (1<<ADSC);
    while(ADCSRA & (1<<ADSC));
    return ADC;
}
