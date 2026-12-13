#include "Generateur.h"
#include "math.h"
#define	PI	3.14159
/*Fonction d'initialisation*/
void Generateur_Calc_Init(Generateur_Struct *p)
{
  p->Freq=12.5;
	p->Alpha=0.5;
	p->Amp_max=20;				          
	p->Amp_min=10;
  p->Te=200e-6;						
	p->tetak=0.0;						
	p->tetak1=0.0;
	p->TSlope=10e-3;
	p->Ninc=p->TSlope/p->Te;
	p->VDCREFt=p->Amp_max;
  p->dVDCREF=(p->Amp_max-p->Amp_min)/p->Ninc;	
	p->VDCREF=p->Amp_max;						
	return;
}
/*Fonction de calcul*/
void Generateur_Calc(Generateur_Struct *p)
{
	//Calcul de teta[k]
	p->tetak=p->tetak1+p->Te*p->Freq*6.2832;
	//Modulo 2PI
	if ((p->tetak)>6.2832)	p->tetak=p->tetak-6.2832;
	if ((p->tetak)<0)	p->tetak=p->tetak+6.2832;
	//Generation du signal d'impulsion (VDCREFt)
	if (p->tetak<(p->Alpha*6.2832))	p->VDCREFt=p->Amp_max; else p->VDCREFt=p->Amp_min;
	//Generation de la référence avec rampe (VDCREF)
	if (p->VDCREFt==p->Amp_max){if (p->VDCREF<p->VDCREFt) p->VDCREF=p->VDCREF+p->dVDCREF; else p->VDCREF=p->VDCREF;};
	if (p->VDCREFt==p->Amp_min){if (p->VDCREF>p->VDCREFt) p->VDCREF=p->VDCREF-p->dVDCREF; else p->VDCREF=p->VDCREF;};
	p->tetak1=p->tetak;
	return;
}

