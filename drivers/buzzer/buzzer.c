#include <avr/io.h>
#include "buzzer.h"

/*
    Arduino Uno / ATmega328P

    Timer2 används i CTC-läge.
    Utgång: OC2A = PB3 = Arduino digital pin 11

    Frekvens:
        f = F_CPU / (2 * prescaler * (1 + OCR2A))

    Med:
        F_CPU = 16 MHz
        prescaler = 128
        OCR2A = 141

        f ≈ 16000000 / (2 * 128 * 142)
        f ≈ 440 Hz
*/

void buzzer_init(void)
{
    // Sätt PD3 / OC2A / Arduino pin 11 som output
    DDRD |= (1 << DDD3);

    // Stoppa Timer2 under konfiguration
    TCCR2A = 0;
    TCCR2B = 0;

    // CTC-läge: WGM21 = 1
    TCCR2A |= (1 << WGM21);

    // Jämförelsevärde för cirka 440 Hz
    OCR2A = 141;

    // Starta tyst
    buzzer_quiet();
}

void buzzer_scream(void)
{
    // Toggle OC2A vid Compare Match
    TCCR2A |= (1 << COM2A0);

    // Starta Timer2 med prescaler 128
    // CS22 = 1 och CS20 = 1 ger prescaler 128
    TCCR2B &= ~((1 << CS22) | (1 << CS21) | (1 << CS20));
    TCCR2B |= (1 << CS22) | (1 << CS20);
}

void buzzer_quiet(void)
{
    // Koppla bort OC2A från pinnen
    TCCR2A &= ~(1 << COM2A0);

    // Stoppa Timer2
    TCCR2B &= ~((1 << CS22) | (1 << CS21) | (1 << CS20));

    // Sätt pinnen låg
    PORTD &= ~(1 << PORTD3);
}