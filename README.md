# Régulation Numérique en Cascade (PI) d'un Convertisseur Buck sur STM32

Ce dépôt présente la conception complète — du schéma électronique KiCad et de la réalisation du PCB (*Made in ENIT*) jusqu'à l'implémentation embarquée temps réel sur **STM32 Nucleo-L432KC** — d'un **convertisseur statique DC-DC dévolteur (Buck)** régulé par deux boucles PI en cascade (tension $V_{DC}$ et courant $i_L$).

---

## 1. Architecture Matérielle et Conception Électronique (KiCad)

La carte d'interface et de puissance intègre l'ensemble de la chaîne de conversion et d'instrumentation isolée :

![Schéma Électronique KiCad](01_Conception_Materielle/schema_kicad.png)

### Étage de Puissance (Hacheur Dévolteur / Buck)
* **Interrupteur commandé & Diode de roue libre :** MOSFET de puissance **IRFP250N** (`Q1`) associé à une diode rapide `D1` (200 V) et aux réseaux d'aide à la commutation (`Rs1/Cs1`, `Rs2/Cs2`).
* **Driver isolé :** Optocoupleur driver de grille **HCPL-3120** alimenté en $+12\ \text{V} / -12\ \text{V}$ via un convertisseur DC-DC isolé **TMR 6-2422WI** (à partir du bus $+24\ \text{V}$), garantissant l'isolation galvanique entre la Nucleo-L432KC et la puissance.
* **Filtrage LC de sortie :** Inductance externe (`J4`), condensateurs de filtrage `Coutp1` ($220\ \mu\text{F}$) et `Cout1` ($1\ \mu\text{F}$), et résistance de saignée `RDC1` ($47\ \text{k}\Omega\text{ - 5 W}$).

### Étage de Mesure et Conditionnement Analogique
* **Capteur de tension isolé :** Capteur à effet Hall **LEM LV25-P** (`U2`) précédé de cinq résistances série de $22\ \text{k}\Omega\text{ - 5 W}$ (`RVP1` à `RVP5`, configurables par cavaliers `J9`/`J10`), avec résistance de mesure `RmV1` ($320\ \Omega$).
* **Capteur de courant isolé :** Capteur à effet Hall **LEM LA55-P** (`U1`) avec résistance de mesure `Rmi1` ($195\ \Omega$).
* **Conditionnement & Filtrage actif :** Double étage à amplificateurs opérationnels **TL082V** (`U3`, `U4` : suiveur d'adaptation d'impédance + filtre passe-bas actif inverseur/ajustable par potentiomètre `RVi1`/`RVi2`) fournissant les signaux normalisés vers l'ADC du microcontrôleur (`J6` : `Vµc_V`, `Vµc_i`) et vers l'oscilloscope (`J11` : `Vosc_V`, `Vosc_i`).

![Carte PCB Réalisée](01_Conception_Materielle/carte_pcb.jpg)

---

## 2. Banc d'Essai Expérimental et Brochage STM32

![Banc d'essai complet](01_Conception_Materielle/banc_essai_complet.jpeg)

Le microcontrôleur **STM32L432KC** fonctionne à **80 MHz** avec une fréquence d'échantillonnage et de découpage de **$f_e = 5\ \text{kHz}$ ($T_e = 200\ \mu\text{s}$)** :

| Fonction | Broche STM32 | Connecteur Nucleo | Connexion Carte PCB / Maquette |
| :--- | :---: | :---: | :--- |
| **Sortie MLI (`TIM1_CH1`)** | `PA8` | `D9` | Connecteur `J3` (`µCPWM` $\rightarrow$ Driver HCPL-3120) |
| **Bouton Poussoir (`BP`)** | `PB4` | `D12` | Validation de la régulation (`0` = actif, `1` = arrêt sécurisé) |
| **Mesure Temps Exécution (`Tex`)** | `PB5` / `PB3` | `D11` / `D13` | Sonde oscilloscope (impulsion haute pendant l'interruption `TIM1`) |
| **Mesures Analogiques (`ADC1`)** | `PA0` / `PA1` | `A0` / `A1` | Connecteur `J6` (`Vµc_V` et `Vµc_i`) |
| **Sorties Analogiques (`DAC1`)** | `PA4` / `PA5` | `A3` / `A4` | Visualisation temps réel de $V_{DC}$ et $V_{DC,\text{ref}}$ ($0\text{–}47\ \text{V}$) |

---

## 3. Stratégie de Commande en Cascade (PI Numériques)

Discrétisation par méthode d'Euler arrière ($T_e = 200\ \mu\text{s}$) avec gel de l'intégrateur (**anti-windup**) en saturation et remise à zéro forcée lors du relâchement du bouton poussoir (`BP = 1`) :

| Boucle | Fichier Source | $K_p$ | $K_i$ | Saturation Basse | Saturation Haute |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Externe (Tension $V_{DC}$)** | `REG_PI_VDC.c` | $0,16$ | $60,0$ | $0,0\ \text{A}$ | $5,0\ \text{A}$ |
| **Interne (Courant $i_L$)** | `REG_PI_iL.c` | $25,0$ | $200,0$ | $0,0\ \text{V}$ | $30,0\ \text{V}$ |

---

## 4. Résultats Expérimentaux à l'Oscilloscope

* **Validation temps réel (`D11` / `D13`) :** L'impulsion générée au début et à la fin de `TIM1_UP_TIM16_IRQHandler` confirme que le temps d'exécution complet $t_{\text{exec}}$ reste largement inférieur à la période $T_e = 200\ \mu\text{s}$.
* **Suivi de consigne dynamique :** Les relevés sur les sorties DAC démontrent le suivi précis de $V_{DC}$ vis-à-vis de différents profils générés en interne (signal triangulaire et signal trapézoïdal) :

| Suivi de consigne triangulaire | Suivi de consigne trapézoïdale / rampe |
| :---: | :---: |
| ![Suivi triangulaire](04_Resultats_Oscilloscope/suivi_consigne_triangulaire.jpeg) | ![Suivi trapézoïdal](04_Resultats_Oscilloscope/reponse_trapezoidale_rampe.jpeg) |

### Validation de l'arrêt d'urgence logiciel (`BP` sur `PB4`)
Lors du relâchement du bouton poussoir (`CH2`, trace bleue), la routine d'interruption `TIM1` ($T_e = 200\ \mu\text{s}$, visible par les impulsions espacées de $4 \times 50\ \mu\text{s}$) détecte instantanément le changement d'état, remet à zéro les intégrateurs des deux régulateurs PI (`Sik = 0`) et force la sortie à $0\ \text{V}$ (`CH1`, trace jaune) en moins d'une période de découpage :

![Arrêt sécurisé au relâchement du bouton poussoir](04_Resultats_Oscilloscope/arret_securise_bouton_poussoir.jpeg)
