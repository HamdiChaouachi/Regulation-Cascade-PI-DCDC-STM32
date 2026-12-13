#ifndef DAC_H_
#define DAC_H_
#include <stdint.h>
#include "main.h"
typedef struct 
	{
	float DAC_1; 
	float DAC_2;
	} SORTIES_DAC;
/*Protoype de la fonction d'initialisation*/
void DAC_Calc_Init(void);
/*Protoype de la fonction de calcul*/
void DAC_Calc(SORTIES_DAC *p);
#endif /* DAC_H_ */