# Projet PPII - Semestre S6

## Table des matières
1. [Introduction](#introduction)
2. [Membres du groupe](#membres-du-groupe)
3. [Description du projet](#description-du-projet)
4. [Prérequis](#prérequis)
5. [Installation](#installation)
6. [Exécution](#exécution)
7. [Autre](#autre---pour-un-usage-avancé)
8. [Documents](#documents-disponibles)

---

## Introduction

Bienvenue dans le projet **PPII - Semestre S6**. Ce projet est réalisé dans le cadre du semestre 6 pour l'unité PPII. Vous trouverez ici toutes les informations nécessaires pour comprendre, installer, et exécuter le projet.


## Membres du groupe

- **Nathan Blanpain** - [nathan.blanpain@telecomnancy.eu](mailto:nathan.blanpain@telecomnancy.eu)
- **Thomas Capelo do novo** - [thomas.capelodonovo@telecomnancy.eu](mailto:thomas.capelodonovo@telecomnancy.eu)
- **Alexis Godard** - [alexis.godard@telecomnancy.eu](mailto:alexis.godard@telecomnancy.eu)
- **Nathael Panel-Roques** - [nathael.panel-roques@telecomnancy.eu](mailto:nathael.panel-roques@telecomnancy.eum)



## Description du projet

- **Sujet :** Réaliser le jeu Crossy Road sous forme d'application grâce au langage C.
- **Objectifs :** Implémentation de structures de base et d'algorithmes avancés et application pratique des connaissances en programmation C.
- **Technologies utilisées :** C, LibSDL, Ncurses


                                                                 ############//*%                         
                                          #(///######////..  ##########((((((((#//.                       
                                       %//###(((((((((((#############((((((///(((#/(/                     
                                      /(##(((((((((/////(((##########(((((((///(((#//                     
                                     *###(((((((((((((////(((#########((((((((((((#//                     
                                     /###(((((((((((((((///((##########(((((((((((#//                     
                                     ############((((((((/*,,,/##########(((((((###/(                     
                                 (##############,,,,,,..................##########,                       
                              #############(,,,,,............................### ..                       
                            .((#########,,,,......................................                         
                            ((((((####,,,,...........................................                
                           (((((((((,,,.................................................               
                           (((((((,,,....................................................             
                            (((((,,,.....................................................                
                             (((,,,.......................................................               
                               ,,,........................................................              
                        ,,,,,,,,,,...........%%%%........................................                
                     ,....,,,,,,,...........%&%%%%........................................              
                  ,,.......,,,,,.............#&&&.........................................               
                 ,.......,,,,,,............................................................              
                ,,.....,,,,,,,,............................................................              
               ,,,.,,,,,,,,,,,..............................................................             
               ***************,..............................................................           
                  ************,..............................................................           
                       *******,...............................................................            ,
                       (######................................................................           
                     ((##(####,................................................................          
                    %(##(#####,................................................................         
                    (#########,.................................................................         
                    ###(######...................................................................        
                    ######### ,,,................................................................        
                              ,,,,,..............................................................         
                               ,,,,,.......,,,,,,,,,,...,.,,,,,,,,,,,............................        
                                ,,,,,,,,,,,,,,  ,,,,,,,,,,,,,,,  ,,,,,,,,,,,,,,   ,.............          
                                                                                                          

## Prérequis

- **Langage(s) :** C
- **Frameworks :** LibSDL 2
- **Dépendances :**  
  - Librairies : (voir partie installation)

## Installation


### Étapes générales :

1. Clonez ce dépôt :
   ```bash
   git clone https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-9
   ```

2. Installer les dépendances suivantes :
    ```bash
    sudo apt-get install libncurses5-dev
    sudo apt install -y libsdl2-dev clang libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev xdotool
    ```

3. Configurer la langue du terminal
    ```bash
    export LANG=en_US.UTF-8
    ```


4. Allez dans le dossier `App` du projet
    ```bash
    cd ppii-s6-grp-9
    cd App
    ```
    
5. Compiler le programme
    ```bash
    make all

    ```


## Exécution

1. Pour lancer l'application :
    Depuis le dossier App
    ```bash
    make run
    ```

2. Si la fenêtre du terminal n'est pas en plein écran, merci de la mettre en plein écran.

3. Profitez !
   N'hésitez pas à consulter la documentation.


## Autre - pour un usage avancé

1.  Exécuter les tests sur les structures de données et sur les fonctions de base :

    ```bash
    make test
    ```

2. Exécuter valgrind pour un débuggage avancé

    ```bash
    make valgrind
    ```

3. Effacer les données du jeu

    ```bash
    make clean
    ```

## Documents disponibles
Vous retrouverez tous les documents de gestion de projet et la documentation technique dans le dossier Documents
![Documents](arborescence_documents.png)
