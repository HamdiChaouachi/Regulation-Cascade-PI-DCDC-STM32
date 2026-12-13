#ifndef ADC_H_
#define ADC_H_
#include "main.h"
//Structure
typedef struct 
	{
	float VDC;
	float	iL;
	}ENTREES_ADC;
/*Protoype de la fonction d'initialisation*/
void ADC_Calc_Init(ENTREES_ADC *p);
/*Protoype de la fonction de calcul*/
void ADC_Calc(ENTREES_ADC *p);
#endif /* ADC_H_ */
