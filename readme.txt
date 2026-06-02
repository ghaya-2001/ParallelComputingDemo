# Projet Traitement Parallèle en C

## Description
Ce projet utilise :
- fork() → multiprocessus
- pthread → multithreading
- pipe → communication IPC
- sémaphore → synchronisation

## Objectif
Analyser les performances du traitement parallèle sur un fichier volumineux.

## Compilation
gcc main.c -o prog -pthread

## Exécution
./prog file.txt nb_process nb_threads

## Exemple
./prog file.txt 2 2

## Résultats
Comparaison du temps et de l'utilisation CPU

## Auteur
DERBALI Ghaya
Jerbi Ines 