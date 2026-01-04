//BEGIN teclado.h
#include <stdint.h>
#include <avr/io.h>
uint8_t pad[16]={'1','2','3','A','4','5','6','B','7','8','9','C','*','0','#','D'};

uint8_t botonPresionado(uint8_t pos){
	
	return pad[pos];
}

static uint8_t KepadUpdate(void){
	uint8_t r,c;
	PORTB |= 0x19;  //0b00011001
	PORTD |= 0xBC; //0b10111100

	for (c=0; c<4 ; c++){

		switch(c) {
			case 0:
			DDRB&=~((1<<0)|(1<<3)|(1<<4));
			DDRD|=(1<<3); //0b00001000
			PORTD&=~(1<<3);
			break;
			case 1:
			DDRD&=~(1<<3);
			PORTD|=(1<<3);
			DDRB&=~((1<<0)|(1<<3)|(1<<4));
			DDRD|=(1<<5); //0b00100000;
			PORTD&=~(1<<5);
			break;
			case 2:
			DDRD&=~(1<<5); //0b00100000;
			PORTD|=(1<<5);
			DDRB&=~((1<<0)|(1<<3)|(1<<4));
			DDRD|=(1<<4); //0b00010000
			PORTD&=~(1<<4);
			break;
			case 3:
			DDRD&=~(1<<4); //0b00010000
			PORTD|=(1<<4);
			DDRB&=~((1<<0)|(1<<3)|(1<<4));
			DDRD|=(1<<2); //0b00000100
			PORTD&=~(1<<2);
			break;
		}
		//_delay_ms(20);
		for (r=0; r<4; r++){
			switch(r){
				case 0:
				//PORTB = 0b11101111; PINB&=
				if (!(PINB & (1<<4))){
					return(r*4+c);
				}
				
				break;
				case 1:
				//PORTB = 0b11110111;
				if (!(PINB & (1<<3))){
					return(r*4+c);
				}

				break;
				case 2:
				//PORTB = 0b11111110;
				if (!(PINB & (1<<0))){
					return(r*4+c);
				}

				break;
				case 3:
				//PORTD = 0b01111111;
				if (!(PIND & (1<<7))){
					return(r*4+c);
				}

				break;
			}

		}
		//PORTB |= 0x19;
		//PORTD |= 0xBC;
	}
	return 0xFF;
}

uint8_t KEYPAD_Scan (uint8_t *pkey)
{
	static uint8_t Old_key, Last_valid_key=0xFF; // no hay tecla presionada;
	uint8_t Key;
	Key= KepadUpdate();
	if(Key==0xFF){
		Old_key=0xFF; // no hay tecla presionada
		Last_valid_key=0xFF;
		return 0;
	}
	if(Key==Old_key) { //2da verificación
		if(Key!=Last_valid_key){ //evita múltiple detección
			*pkey=Key;
			Last_valid_key = Key;
			return 1;
		}
	}
	Old_key=Key; //1era verificación
	return 0;
}

// END teclado.c