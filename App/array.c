#include <ncurses.h>

// fonctions pour manipuler des tableaux/matrices.

void print_arrayw(int length, char array[length]){
    // affiche un tableau de caractères
    for (int i = 0; i < length; i++) {
        printw("%c ", array[i]);
    }
    printw("\n");
}

void print_matrixw(int xlength, int ylength, char matrix[xlength][ylength]){
    // affiche une matrice de caractères
    for (int i = 0; i < xlength; i++) {
        print_arrayw(ylength, matrix[i]);
    }

    mvprintw(0, 100, "Commandes du jeu :");
    mvprintw(1, 100, "z : aller en haut");
    mvprintw(2, 100, "s : aller en bas");
    mvprintw(3, 100, "q : aller à gauche");
    mvprintw(4, 100, "d : aller à droite");
    mvprintw(5, 100, "x : quitter");

    mvprintw(0, 50, "Correspondance type de sol:");
    mvprintw(1, 50, "| : arbre");
    mvprintw(2, 50, "o : rocher");
    mvprintw(3, 50, "- : route");
    mvprintw(4, 50, "v : voiture");
    mvprintw(5, 50, "= : voie ferrée");
    mvprintw(6, 50, "t : train");
    mvprintw(7, 50, "~ : eau");
    mvprintw(8, 50, "b : bûche");
    mvprintw(9, 50, "n : nénuphar (je crois)");
    mvprintw(10, 50, "X : joueur");

}


void print_array(int length, char array[length]){
    // affiche un tableau de caractères
    for (int i = 0; i < length; i++) {
        printf("%c ", array[i]);
    }
    printf("\n");
}

void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]){
    // affiche une matrice de caractères
    for (int i = 0; i < xlength; i++) {
        print_array(ylength, matrix[i]);
    }
}

void print_array_digits(int length, char array[length]){
    // affiche un tableau de nombres
    for (int i = 0; i < length; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void copy_array(int length, char array1[length], char array2[length]){
    // copie l'array1 dans l'array2
    for (int i = 0; i < length; i++) {
        array2[i] = array1[i];
    }
}

int is_equal(char array1[], char array2[], int length){
    // compare deux tableaux de caractères
    for (int i = 0; i < length; i++) {
        if (array1[i] != array2[i]) {
            return 0;
        }
    }
    return 1;
}
