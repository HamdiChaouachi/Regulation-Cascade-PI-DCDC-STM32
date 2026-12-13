#ifndef _GENERATEUR_H_
#define _GENERATEUR_H_
#include "math.h"
/*Structure du generateur*/
typedef struct	{
				float Freq;
        float Alpha; 	
				float Amp_max;
				float Amp_min;
				float Te;     
				float tetak; 
				float tetak1;
	      float TSlope;
	      float Ninc;
				float VDCREFt;
	      float dVDCREF;
				float VDCREF;
				}Generateur_Struct;
/*Protoype de la fonction d'initialisation*/
void Generateur_Calc_Init(Generateur_Struct *p);
/*Protoype de la fonction de calcul*/
void Generateur_Calc(Generateur_Struct *p);
#endif	/*GENERATEUR_H_*/

