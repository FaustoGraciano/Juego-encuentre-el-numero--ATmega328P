#include <avr/io.h>
#include <stdlib.h>
#include "lcd.h"
#include <stdint.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "teclado.h"

#define F_CPU 16000000UL

// Definiciones de estados de la máquina de estados
typedef enum {
	ESTADO_INICIAL,
	ESTADO_JUGANDO,
	ESTADO_VERIFICACION,
	ESTADO_GANADOR
} Estado;

// Variables globales
volatile Estado estadoActual = ESTADO_INICIAL;
volatile uint8_t numeroAleatorio;
volatile uint8_t numeroIngresado = 0;
volatile uint8_t tiempoSegundos = 0;
volatile uint8_t tiempoMinutos = 0;
volatile uint16_t tiempoMilisegundos = 0;
volatile uint8_t Flag_MEF = 0;
volatile uint8_t countMEF = 0;

//variables Keypad
uint8_t presiono=0;
uint8_t pos=0;


// funciones
void configurarTimer0();
void inicializarLCD();
void generarNumeroAleatorio();
void iniciarTemporizador();
void mostrarTiempo();
void PantallaJugando(int *);
void PantallaGanador();
void PantallaInicial();

int main(void)
{  inicializarLCD();	//se inicializa lcd
	configurarTimer0();		//se configura el TIMER0
	sei();	// Habilitar interrupciones globales
	uint8_t lim;	//variable limitante de los digitos ingresados
	int i,Aux;
	uint8_t num[2];		//vector para almacenar digito temporalmente
	while (1){
		if(Flag_MEF == 1) {			//si se activa flag mediante interrupcion actualizo MEF
			Flag_MEF = 0;
			LCDclr();				// Máquina de estados
			switch (estadoActual) {
				
				case ESTADO_INICIAL:		//estado de comienzo del juego
				Aux = 0;
				PantallaInicial();			//se imprime pantalla inicial
				while(1) {
					presiono=KEYPAD_Scan (&pos);		//retorna 1 o 0, dependiendo si fue presionado o no.
					if (presiono){
						if (botonPresionado(pos) == 'A'){			//si el caracter es A comienza juego.
							estadoActual = ESTADO_JUGANDO;			//cambio de estado
							generarNumeroAleatorio();				//se genera numero aleatorio a encontrar
						iniciarTemporizador();}						//se inicializa temporizador del TIMER0
						break;
					}
				}
				break;
				
				case ESTADO_JUGANDO:					
				lim = 0;
				PantallaJugando(&Aux);							//imprime interfaz de jugando dependiendo aux.
				while(botonPresionado(pos) != 'D') {			//mientras el caracter sea diferente a D
					presiono=KEYPAD_Scan (&pos);
					if (presiono){									
						if((botonPresionado(pos) != '#') && (botonPresionado(pos) != '*') && (botonPresionado(pos) != 'A') && (botonPresionado(pos) != 'C')){ //filtro caracteres invalidos
							if( (botonPresionado(pos) == 'B') && (lim==0) )			//enter sin ningun digito
							continue;
							
							if( (botonPresionado(pos) == 'B') && (lim != 0) ){		//enter con digitos ingresados
								estadoActual= ESTADO_VERIFICACION;
								break;
							}
							else {
								if (lim == 2) {						//si se intenta ingresar mas de dos digitos resetea
									break;
								}
								num[lim]=botonPresionado(pos);		//se guarda digito ingresado.
								lim++;
								LCDsendChar(botonPresionado(pos));	//se imprime digito en pantalla.
							}
							
							
						}
					}
				}
				if(botonPresionado(pos) == 'D')					//si caracter es D se vuelve a estado inicial de juego.
				estadoActual= ESTADO_INICIAL;
				break;
				
				case ESTADO_VERIFICACION:
				numeroIngresado=0;								//se inicializa num ingresado
				for(i = 0;i<lim;i++){
					numeroIngresado = numeroIngresado*10 + (num[i] - '0');		//se construye numero con digitos ingresados en el vector
				}
				
				if (numeroIngresado == numeroAleatorio){			//se gana el juego
					estadoActual = ESTADO_GANADOR;
					break;
				}

				if( numeroIngresado > numeroAleatorio){				//numero es mayor
					Aux = 1;
					estadoActual = ESTADO_JUGANDO;
				}
				if(numeroIngresado < numeroAleatorio){				//numero es menor
					Aux = 2;
					estadoActual = ESTADO_JUGANDO;
				}
				lim=0;
				break;
				
				case ESTADO_GANADOR:
				PantallaGanador();			//se imprime pantalla con tiempo ganador
				iniciarTemporizador();		//se inicializa nuevamente el timer
				while(tiempoSegundos != 3){		//se esperan 3seg y se retorna a pantalla inicial
				}
				estadoActual = ESTADO_INICIAL;
				break;
				
				default:
				
				break;
			}
		}
	}
	return 0;
}


void configurarTimer0()
{	TCNT0=0;	//valor inicial de conteo
	TCCR0A=0x02;	//modo de conteo
	TCCR0B=0x03;				//registro de configuracion, prescaler
	OCR0A=249;//124								//valor maximo de conteo con modo de ctc
	TIMSK0|=(1<<OCIE0A);				//habilitar las interrupciones del timer.

}


void inicializarLCD()
{
	LCDinit();
	LCDclr();
}

void generarNumeroAleatorio()
{
	numeroAleatorio = rand() % 100;
}


void iniciarTemporizador()
{
	tiempoMilisegundos=0;
	tiempoSegundos=0;
	tiempoMinutos=0;
}

void PantallaInicial()
{
	LCDGotoXY(0,0);
	LCDstring("Bienvenido!", 11);
	LCDGotoXY(0,1);
	LCDstring("P/JUGAR PULSE A", 15);
}

void PantallaJugando(int * Aux)
{
	LCDGotoXY(0,0);
	LCDstring("JUGANDO",7);
	LCDGotoXY(0,1);
	LCDstring("INGRESE NUM ",12);
	if ((*Aux) == 1){		//si aux es igual a 1, numero ingresado es mayor al buscado, imprime menor.
		LCDGotoXY(12,0);
		LCDsendChar('<');
	}
	if ((*Aux) == 2){		//si aux es igual a 2, numero ingresado es mayor al buscado, imprime menor.
		LCDGotoXY(12,0);
		LCDsendChar('>');
	}
	LCDGotoXY(12,1);
}

void PantallaGanador()
{
	LCDGotoXY(0,0);
	LCDstring("GANADOR",7);
	LCDGotoXY(0,1);
	LCDstring("TIME: ",6);
	LCDescribeDato(tiempoMinutos,2);
	LCDsendChar(':');
	LCDescribeDato(tiempoSegundos,2);
	LCDsendChar(':');
	LCDescribeDato(tiempoMilisegundos,3);
}

ISR(TIMER0_COMPA_vect){
	countMEF++;    //Incremento del contador para la Flag

	if(countMEF == 10){		//cada 10 interrupciones se activa el FLAG de chequeo de MEF
		Flag_MEF = 1;
		countMEF = 0;
	}
	tiempoMilisegundos++;
	if(tiempoMilisegundos==1000){
		tiempoMilisegundos=0;
		tiempoSegundos++;
	}
	if (tiempoSegundos==60){
		tiempoSegundos=0;
		tiempoMinutos++;
	}
}

