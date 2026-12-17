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
#include "system_definitions.h"

S_pwmSettings PWMData;      // pour les settings

void GPWM_Initialize(S_pwmSettings *pData)
{
{
    // Activation des modules Output Compare
    DRV_OC0_Start();     // OC2 : moteur DC
    DRV_OC1_Start();     // OC3 : servomoteur

    // DÈmarrage des timers
    DRV_TMR0_Start();    // Timer 1
    DRV_TMR1_Start();    // Timer 2
    DRV_TMR2_Start();    // Timer 3
    DRV_TMR3_Start();    // Timer 4

    // Activation du pont en H
    BSP_EnableHbrige();
}
   // Init les data

   // Init Ètat du pont en H

   // lance les timers et OC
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
    printf_lcd(0,0, "TP1 PWM <2026>");
    printf_lcd(0,1,"SpeedSetting %3d", pData->SpeedSetting);
    printf_lcd(0,2, "absSpeed    %3d", pData->absSpeed);
    printf_lcd(0,3, "Angle       %3d", pData->AngleSetting);   
}

// Execution PWM et gestion moteur ‡ partir des info. dans structure
void GPWM_ExecPWM(S_pwmSettings *pData)
{
    //variable
    uint16_t pulseOC2;
    uint16_t pulseOC3;
    
    //conversion du timer par rapport ‡ la vitesse et ‡ l'angle
    
    //rËgle de 3
    pulseOC2 = (pData->absSpeed *1999) /99;
    pulseOC3 = 3000 + (pData->absAngle *9000) /180;
    
    //Mise ‡ jour OC2
     PLIB_OC_Buffer16BitSet(OC_ID_2, 0);
    
    //Mise ‡ jour OC3
    PLIB_OC_Buffer16BitSet(OC_ID_3, 0);
}

// Execution PWM software
void GPWM_ExecPWMSoft(S_pwmSettings *pData)
{
    //compteur pour les 100cycle avec le timer 4
    static uint8_t pwmCnt = 0;
    
    pwmCnt++;
    
    if(pwmCnt >=100){
        pwmCnt=0;
    }
    
    if(pwmCnt<pData->absSpeed){
        //Ètat haut
        PWMA_HBRIDGE_W = 1;
    }
    else {
     //Ètat bas 
        PWMA_HBRIDGE_W = 0;
    }
}
