#ifndef REG_PI_IL_H_
#define REG_PI_IL_H_

#include "main.h"

typedef struct
{
    float iLREF;        // Courant inductance de référence
    float iL;           // Courant inductance mesuré
    float eik;          // Erreur entre iLREF et iL
    float Sik1;         // Variable Si[k-1]
    float VREFk;        // VREF[k]
    float SatH_VREF;    // Valeur max de VREF
    float SatL_VREF;    // Valeur min de VREF
    uint8_t BP;         // Etat du bouton poussoir
    float Kpi;          // Gain proportionnel du régulateur PI du courant iL
    float Kii;          // Gain intégral du régulateur PI du courant iL
} REG_PI_iL_Struct;

void REG_PI_iL_Init(REG_PI_iL_Struct *p);
float REG_PI_iL_Calc(REG_PI_iL_Struct *p, float iLREF, float iL, uint8_t BP);

#endif /* REG_PI_IL_H_ */