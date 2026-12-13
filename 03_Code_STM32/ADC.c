#include "Adc.h"
#include "main.h"
//Prototypes fonctions
static void MX_ADC1_Init(void);
//Variables
ADC_HandleTypeDef hadc1;
uint16_t ADC_Value_A0 = 0;
uint16_t ADC_Value_A1 = 0;
ADC_ChannelConfTypeDef sConfig;
/*Fonction d'initialisation*/
void ADC_Calc_Init(ENTREES_ADC *p)
{  
	//Configuration des périphérique DMA et ADC
  MX_ADC1_Init();
	//Initialisation des variables de conversion A/N
	p->VDC=0;
	p->iL=0;
}
/*Fonction de calcul*/
void ADC_Calc(ENTREES_ADC *p)
{  
  ADC_ChannelConfTypeDef sConfig = {0};
	//--------------------------------------------------
  //Conversion A/N de l'entrée analogique A0 (Canal 5)
	//--------------------------------------------------
	sConfig.Channel = ADC_CHANNEL_5;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_247CYCLES_5;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);
  // Activation du processus de conversion A/N de l'ADC
  HAL_ADC_Start(&hadc1);
  // Attente fin de conversion A/N
  HAL_ADC_PollForConversion(&hadc1, 100);
	// Lecture du résultat de conversion A/N
  ADC_Value_A0 = HAL_ADC_GetValue(&hadc1);
  // Arrêt de l'ADC
  HAL_ADC_Stop(&hadc1);
	//--------------------------------------------------
  //Conversion A/N de l'entrée analogique A1 (Canal 6)
	//--------------------------------------------------	
	sConfig.Channel = ADC_CHANNEL_6;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_247CYCLES_5;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);
  // Démarrage ADC
  HAL_ADC_Start(&hadc1);
  // Attente fin de conversion
  HAL_ADC_PollForConversion(&hadc1, 100);
	// Lecture du résultat de conversion A/N
  ADC_Value_A1 = HAL_ADC_GetValue(&hadc1);
  // Arrêt ADC
  HAL_ADC_Stop(&hadc1);
	//Enregistrement des résultats de conversion A/N 
	p->VDC=ADC_Value_A0;
	p->iL=ADC_Value_A1;
	//Compensation les gains de mesure de VDC et de iL 
	//Gain du circuit de mesure de tension 0.07 (47V-->3.3V(Circuit mesure)-->4096(ADC)-->Gain de compensation=47/4096
	//Gain du circuit de mesure de courant 0.56 (5.9A-->3.3V(Circuit mesure)-->4096(ADC)-->Gain de compensation=5.9/4096
	p->VDC=p->VDC*0.0115;//0.0115=47/4096
  p->iL=p->iL*0.0014;//0.0014=5/4096;	
	}
 
	static void MX_ADC1_Init(void)
{
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK){Error_Handler();}
	if (HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED) != HAL_OK){Error_Handler();}
}

