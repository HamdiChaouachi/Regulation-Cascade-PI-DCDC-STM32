#include "REG_PI_VDC.h"

#define TE 200e-6f  // Période d'échantillonnage Te = 200 us

void REG_PI_VDC_Init(REG_PI_VDC_Struct *p)
{
    p->VDCREF     = 0.0f;
    p->VDC        = 0.0f;
    p->evk        = 0.0f;
    p->Svk1       = 0.0f;
    p->iLrefk     = 0.0f;
    p->SatH_ILREF = 5.0f;     // Valeur max de iLREF (5 A)
    p->SatL_ILREF = 0.0f;     // Valeur min de iLREF (0 A)
    p->BP         = 1;        // Bouton poussoir relâché par défaut
    p->Kpv        = 0.16f;    // Gain proportionnel tension
    p->Kiv        = 60.0f;    // Gain intégral tension
}

float REG_PI_VDC_Calc(REG_PI_VDC_Struct *p, float VDCREF, float VDC, uint8_t BP)
{
    float Svk;

    // Sauvegarde des entrées dans la structure
    p->VDCREF = VDCREF;
    p->VDC    = VDC;
    p->BP     = BP;

    // 1. Calcul de l'erreur : ev[k] = VDCREF[k] - VDC[k]
    p->evk = p->VDCREF - p->VDC;

    // 2. Calcul du terme intégral Sv[k] (annulé si BP est relâché : BP != 0)
    if (p->BP == 0)
    {
        Svk = p->Svk1 + (p->Kiv * TE * p->evk);
    }
    else
    {
        Svk = 0.0f;
    }

    // 3. Calcul de la sortie : iLREF[k] = Kpv * ev[k] + Sv[k]
    p->iLrefk = (p->Kpv * p->evk) + Svk;

    // 4. Saturation haute et basse de iLREF[k] avec anti-windup (gel de l'intégrateur)
    if (p->iLrefk > p->SatH_ILREF)
    {
        p->iLrefk = p->SatH_ILREF;
        Svk = p->Svk1;
    }
    else if (p->iLrefk < p->SatL_ILREF)
    {
        p->iLrefk = p->SatL_ILREF;
        Svk = p->Svk1;
    }

    // 5. Mémorisation de Sv[k-1] et retour de la commande
    p->Svk1 = Svk;
    return p->iLrefk;
}