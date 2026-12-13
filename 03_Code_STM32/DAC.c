#include "DAC.h"
#include "main.h"
//Prototypes de fonctions
static void MX_DAC1_Init(void);
static void MX_DAC1_Init(void);
//Variables
DAC_HandleTypeDef hdac1;
/*Fonction d'initialisation*/
void DAC_Calc_Init(void)
{
  MX_DAC1_Init();
	//Activation du Canal 1 et du Canal 2 du DAC
	HAL_DAC_Start(&hdac1,DAC_CHANNEL_1);
	HAL_DAC_Start(&hdac1,DAC_CHANNEL_2);
}
/*Fonction de calcul*/
void DAC_Calc(SORTIES_DAC *p)	 
{
  //Conversion N/A
	HAL_DAC_SetValue(&hdac1,DAC_CHANNEL_1,DAC_ALIGN_12B_R,p->DAC_1);
	HAL_DAC_SetValue(&hdac1,DAC_CHANNEL_2,DAC_ALIGN_12B_R,p->DAC_2);
}
static void MX_DAC1_Init(void)
{
  DAC_ChannelConfTypeDef sConfig = {0};
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK){Error_Handler();}
  sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_DISABLE;
  sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK){Error_Handler();}
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_2) != HAL_OK){Error_Handler();}
}