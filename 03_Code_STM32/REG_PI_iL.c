#include "REG_PI_iL.h"

#define TE 200e-6f  // Période d'échantillonnage Te = 200 us

void REG_PI_iL_Init(REG_PI_iL_Struct *p)
{
    p->iLREF     = 0.0f;
    p->iL        = 0.0f;
    p->eik       = 0.0f;
    p->Sik1      = 0.0f;
    p->VREFk     = 0.0f;
    p->SatH_VREF = 30.0f;     // Valeur max de VREF (Valim = 30 V)
    p->SatL_VREF = 0.0f;      // Valeur min de VREF (0 V)
    p->BP        = 1;         // Bouton poussoir relâché par défaut
    p->Kpi       = 25.0f;     // Gain proportionnel courant
    p->Kii       = 200.0f;    // Gain intégral courant
}

float REG_PI_iL_Calc(REG_PI_iL_Struct *p, float iLREF, float iL, uint8_t BP)
{
    float Sik;

    // Sauvegarde des entrées dans la structure
    p->iLREF = iLREF;
    p->iL    = iL;
    p->BP    = BP;

    // 1. Calcul de l'erreur : ei[k] = iLREF[k] - iL[k]
    p->eik = p->iLREF - p->iL;

    // 2. Calcul du terme intégral Si[k] (annulé si BP est relâché : BP != 0)
    if (p->BP == 0)
    {
        Sik = p->Sik1 + (p->Kii * TE * p->eik);
    }
    else
    {
        Sik = 0.0f;
    }

    // 3. Calcul de la sortie : VREF[k] = Kpi * ei[k] + Si[k]
    p->VREFk = (p->Kpi * p->eik) + Sik;

    // 4. Saturation haute et basse de VREF[k] avec anti-windup
    if (p->VREFk > p->SatH_VREF)
    {
        p->VREFk = p->SatH_VREF;
        Sik = p->Sik1;
    }
    else if (p->VREFk < p->SatL_VREF)
    {
        p->VREFk = p->SatL_VREF;
        Sik = p->Sik1;
    }

    // 5. Mémorisation de Si[k-1] et retour de la commande
    p->Sik1 = Sik;
    return p->VREFk;
}