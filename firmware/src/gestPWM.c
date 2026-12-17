/*--------------------------------------------------------*/
// GestPWM.c
/*--------------------------------------------------------*/
//	Description :	Gestion des PWM pour TP1 MINF
//	Auteur 		: 	C. HUBER
//	Compilateur	:	XC32 V1.42 + Harmony 1.08
//
//  Modification :
//   17.11.2026 SCA : M‡J et test avec MPLAB X 6.15,
//    xc32 2.50 et Harmony 2.06
//
/*--------------------------------------------------------*/

#include "GestPWM.h"

S_pwmSettings PWMData;      // pour les settings

void GPWM_Initialize(S_pwmSettings *pData)
{
   // Init les data

   // Init Ètat du pont en H

   // lance les timers et OC
    
    
   // appel de la fonction BSP_EnableHbrige
    BSP_EnableHbrige();
}

// Obtention vitesse et angle (mise a jour des 4 champs de la structure)
void GPWM_GetSettings(S_pwmSettings *pData)
{
    // Lecture du convertisseur AD et moyennes glissantes
    uint16_t moyADC1 = 0;
    uint16_t moyADC2 = 0;
    for(uint8_t i = 0; i =< MOYENNEADC ; i++)
    {
        appData.adcRes = BSP_ReadAllADC();
        moyADC1 += appData.adcRes.Chan0;
        moyADC2 += appData.adcRes.Chan1;
    }
    moyADC1 = moyADC1/MOYENNEADC; //valeur de la moyenne du premierADC
    moyADC2 = moyADC2/MOYENNEADC; //valeur de la moyenne du deuxiËme ADC
    
    //conversion de la moyenne des adc en une vitesse variant de -99 ‡ +99
    pData->absSpeed = moyADC1*VALMAXSPEED/VALMAXADC; //calcul d'une valeur allant de 0 ‡ 198
    pData->SpeedSetting = pData.absSpeed-SPEEDMAX; //si nous sommes ‡ 0 alors la vitesse = -99
    
    pData->absAngle = moyADC2*VALMAXANGLE/VALMAXADC; // calcul d'une valeur allant de 0 ‡ 180
    pData->AngleSetting = pData.absSpeed-ANGLEDROIT;
}


// Affichage des informations en exploitant la structure
void GPWM_DispSettings(S_pwmSettings *pData)
{

}

// Execution PWM et gestion moteur ‡ partir des info. dans structure
void GPWM_ExecPWM(S_pwmSettings *pData)
{

}

// Execution PWM software
void GPWM_ExecPWMSoft(S_pwmSettings *pData)
{
    static uint8_t counterTempsON = 0;
    
    if (counterTempsON< pData->absSpeed)
    {
        PWM_OUT = 1;
    }
    else 
    {
        PWM_OUT = 0;
    }
    counterTempsON++;
    if (counterTempsON>= VALMAXCOUNTER)
    {
        counterTempsON=0;
    }
}
