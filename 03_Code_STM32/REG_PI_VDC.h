#ifndef REG_PI_VDC_H_
#define REG_PI_VDC_H_

#include "main.h"

typedef struct
{
    float VDCREF;       // Tension DC de référence
    float VDC;          // Tension DC mesurée
    float evk;          // Erreur entre VDCREF[k] et VDC[k]
    float Svk1;         // Variable Sv[k-1]
    float iLrefk;       // iLREF[k]
    float SatH_ILREF;   // Valeur max de iLREF
    float SatL_ILREF;   // Valeur min de iLREF
    uint8_t BP;         // Etat du bouton poussoir
    float Kpv;          // Gain proportionnel du régulateur PI de tension VDC
    float Kiv;          // Gain intégral du régulateur PI de tension VDC
} REG_PI_VDC_Struct;

void REG_PI_VDC_Init(REG_PI_VDC_Struct *p);
float REG_PI_VDC_Calc(REG_PI_VDC_Struct *p, float VDCREF, float VDC, uint8_t BP);

#endif /* REG_PI_VDC_H_ */