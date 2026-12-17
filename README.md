# MINF_TP1_TimerPwm
**Module :** MINF  
**Microcontrôleur :** PIC32MX795F512L  
**Environnement :** MPLAB X IDE 6.15 / MPLAB Harmony  
**Auteurs :** BZI - MBY
**Classe :** SLO2
**Année :** 2026–2027

## 1. But du travail

Ce travail pratique consiste à réaliser trois signaux PWM à l'aide des timers du PIC32MX. Le premier commande la vitesse et le sens de rotation d'un moteur DC via un pont en H. Le deuxième commande la position d'un servomoteur et le troisième est généré par logiciel sur LED2.

Les consignes sont acquises par le convertisseur A/D à partir de deux potentiomètres, puis traitées et affichées sur le LCD. Une étude des interruptions permet également d'observer l'influence de leur priorité.

## 2. Configuration des périphériques

**Donnée**

| Périphérique | Fonction | Période | Fréquence | Interruption |
|---|---|---:|---:|---|
| Timer 1 | Acquisition, affichage et calcul des consignes | 20 ms | 50 Hz | Oui |
| Timer 2 / OC2 | PWM du moteur DC | 25 µs | 40 kHz | Non |
| Timer 3 / OC3 | Génération des impulsions du servomoteur | 7 ms | 142,86 Hz | Non |
| Timer 4 | Base de temps du PWM logiciel | 35 µs | 28,57 kHz | Oui |

### 2.1 Calcul des valeurs des timers

La fréquence d'horloge des périphériques est notée F_PB et le prescaler est noté P.

```text
F_timer = F_PB / P
T_timer = (PRx + 1) × P / F_PB
PRx     = (T_timer × F_PB / P) - 1
```

<img width="458" height="744" alt="image" src="https://github.com/user-attachments/assets/fcecd410-e8ab-438c-873c-0caaf21ce759" />
